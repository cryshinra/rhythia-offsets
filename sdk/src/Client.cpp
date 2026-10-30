#include "rhythia/Client.hpp"
#include "rhythia/Offsets.hpp"
#include <algorithm>
#include <array>
#include <cmath>
#include <cstring>

namespace rhythia {
namespace O = Rhythia;
namespace {
constexpr Address lower = 0x10000, upper = 0x0000800000000000;
constexpr std::size_t max_bytes = 64 * 1024 * 1024;
constexpr std::int32_t max_notes = 2000000, max_title = 2048;
static_assert(sizeof(Note) == 12 && sizeof(Vec2) == 8 && sizeof(char16_t) == 2);

void require(bool ok, ErrorCode code, const char* message) {
    if (!ok) throw Error(code, message);
}
template<class T> T field(const std::vector<std::uint8_t>& bytes, std::size_t offset) {
    require(offset <= bytes.size() && sizeof(T) <= bytes.size() - offset,
        ErrorCode::invalid_data, "Field exceeds snapshot bounds");
    T result{};
    std::memcpy(&result, bytes.data() + offset, sizeof(T));
    return result;
}
bool flag(std::uint8_t value) {
    require(value <= 1, ErrorCode::invalid_data, "Invalid boolean field");
    return value != 0;
}
void finite(double value) {
    require(std::isfinite(value), ErrorCode::invalid_data, "Non-finite numeric field");
}
void position(Vec2 value) {
    finite(value.x); finite(value.y);
    require(std::abs(value.x) < 10000 && std::abs(value.y) < 10000,
        ErrorCode::invalid_data, "Coordinate exceeds supported range");
}
}

Client::Client(const Memory& memory) : memory_(memory) { validate_build(); }

void Client::copy(Address address, void* destination, std::size_t bytes) const {
    require(address >= lower && address < upper && bytes <= max_bytes && bytes <= upper - address,
        ErrorCode::invalid_pointer, "Invalid read range");
    auto* target = static_cast<std::uint8_t*>(destination);
    while (bytes) {
        const auto chunk = std::min<std::size_t>(bytes, 16384);
        memory_.read(address, target, chunk);
        address += chunk; target += chunk; bytes -= chunk;
    }
}

Address Client::pointer(Address address) const {
    const auto value = scalar<Address>(address);
    require(value != 0, ErrorCode::unavailable, "Gameplay object is unavailable");
    require(value >= lower && value < upper - 4096 && value % 8 == 0,
        ErrorCode::invalid_pointer, "Invalid object pointer");
    return value;
}

Address Client::typed(Address address, Address type_rva) const {
    require(scalar<Address>(address) == memory_.base() + type_rva,
        ErrorCode::unavailable, "Object type does not match the gameplay layout");
    return address;
}

void Client::validate_build() const {
    require(memory_.sha256() == exe_sha256, ErrorCode::wrong_build, "Unsupported executable SHA-256");
    const auto base = memory_.base();
    require(base >= lower && base < upper - image_size, ErrorCode::wrong_build, "Invalid module range");
    require(scalar<std::uint16_t>(base) == 0x5A4D, ErrorCode::wrong_build, "Invalid DOS header");
    const auto nt = scalar<std::uint32_t>(base + 0x3C);
    require(nt >= 0x40 && nt <= 0x1000, ErrorCode::wrong_build, "Invalid PE header offset");
    require(scalar<std::uint32_t>(base + nt) == 0x4550 &&
        scalar<std::uint16_t>(base + nt + 4) == 0x8664 &&
        scalar<std::uint16_t>(base + nt + 24) == 0x20B &&
        scalar<std::uint32_t>(base + nt + 24 + 56) == image_size,
        ErrorCode::wrong_build, "Unexpected PE architecture or image size");
    const std::array<std::uint8_t, 16> first{0x56,0x53,0x48,0x83,0xEC,0x28,0x48,0x8B,0xD9,0x4C,0x8B,0x83,0x08,0x01,0x00,0x00};
    const std::array<std::uint8_t, 16> second{0x55,0x41,0x56,0x57,0x56,0x53,0x48,0x81,0xEC,0x10,0x01,0x00,0x00,0x0F,0x29,0xB4};
    std::array<std::uint8_t, 16> actual{};
    copy(base + O::Rva::SignatureRva, actual.data(), actual.size());
    require(actual == first, ErrorCode::wrong_build, "Chart routine signature mismatch");
    copy(base + O::Rva::Signature2Rva, actual.data(), actual.size());
    require(actual == second, ErrorCode::wrong_build, "Gameplay routine signature mismatch");
}

Snapshot Client::snapshot() const {
    struct Link { Address slot, value; };
    std::vector<Link> links;
    const auto link = [&](Address slot, Address type = 0) {
        const auto value = pointer(slot);
        if (type) typed(value, type);
        links.push_back({slot, value});
        return value;
    };
    const auto root = link(memory_.base() + O::Rva::Root);
    const auto app = link(root + O::Root::App, O::Rva::AppType);
    const auto scene = link(app + O::App::Scene, O::Rva::SceneType);
    const auto pause = link(scene + O::Scene::PauseOverlay, O::Rva::PauseType);
    require(flag(scalar<std::uint8_t>(pause + O::Pause::Active)), ErrorCode::not_paused, "Pause a local map before reading");
    const auto cursor = link(scene + O::Scene::Cursor, O::Rva::CursorType);
    const auto map = link(scene + O::Scene::Map, O::Rva::MapType);
    const auto manager = link(scene + O::Scene::Manager, O::Rva::ManagerType);
    const auto audio = link(scene + O::Scene::Audio, O::Rva::AudioType);
    const auto clock = link(audio + O::Audio::Clock, O::Rva::ClockType);
    const auto list = link(map + O::Map::Notes);
    const auto version = scalar<std::int32_t>(list + O::List::Version);
    const auto count = scalar<std::int32_t>(list + O::List::Count);
    const auto array = link(list + O::List::Array, O::Rva::NotesType);
    const auto capacity = scalar<std::int32_t>(array + O::Array::Length);
    const auto positions = link(manager + O::Manager::Positions, O::Rva::PositionsType);
    const auto position_count = scalar<std::int32_t>(positions + O::Array::Length);
    require(count >= 0 && count <= capacity && capacity <= max_notes && position_count == count,
        ErrorCode::invalid_data, "Invalid note count, capacity or position count");

    Snapshot out;
    out.paused = true; out.list_version = version;
    out.notes.resize(static_cast<std::size_t>(count));
    out.world_positions.resize(static_cast<std::size_t>(count));
    copy(array + O::Array::Data, out.notes.data(), out.notes.size() * sizeof(Note));
    copy(positions + O::Array::Data, out.world_positions.data(), out.world_positions.size() * sizeof(Vec2));
    std::int32_t previous = -1;
    for (std::size_t i = 0; i < out.notes.size(); ++i) {
        const auto& note = out.notes[i];
        require(note.time_ms >= 0 && note.time_ms >= previous, ErrorCode::invalid_data, "Notes are not ordered by nonnegative time");
        previous = note.time_ms;
        position({note.x, note.y}); position(out.world_positions[i]);
    }
    const auto title = link(map + O::Map::Title, O::Rva::StringType);
    const auto length = scalar<std::int32_t>(title + O::String::Length);
    require(length >= 0 && length <= max_title, ErrorCode::invalid_data, "Title exceeds supported length");
    out.title.resize(static_cast<std::size_t>(length));
    copy(title + O::String::Data, out.title.data(), out.title.size() * sizeof(char16_t));
    for (std::size_t i = 0; i < out.title.size(); ++i) {
        const auto c = out.title[i];
        if (c >= 0xD800 && c <= 0xDBFF) {
            require(i + 1 < out.title.size() && out.title[i+1] >= 0xDC00 && out.title[i+1] <= 0xDFFF,
                ErrorCode::invalid_data, "Invalid UTF-16 title");
            ++i;
        } else require(c < 0xDC00 || c > 0xDFFF, ErrorCode::invalid_data, "Invalid UTF-16 title");
    }
    const auto owner = link(scene + O::Scene::SettingsOwner);
    const auto settings = link(owner + O::Settings::Settings);
    const auto global = link(settings + O::Settings::GlobalOffset);
    out.timing = {scalar<std::int32_t>(global + O::Settings::Value),
        scalar<std::int32_t>(map + O::Map::Offset), scalar<std::int32_t>(map + O::Map::SongOffset),
        scalar<std::int32_t>(map + O::Map::TimingMode)};

    std::vector<std::uint8_t> cb(O::Cursor::SnapshotSize);
    copy(cursor, cb.data(), cb.size());
    out.cursor = {{field<float>(cb, O::Cursor::X), field<float>(cb, O::Cursor::Y)},
        field<float>(cb, O::Cursor::Sensitivity), field<float>(cb, O::Cursor::BoundsScale),
        field<std::int32_t>(cb, O::Cursor::Mode), flag(field<std::uint8_t>(cb, O::Cursor::Inverted))};
    std::vector<std::uint8_t> tb(O::Clock::SnapshotSize);
    copy(clock, tb.data(), tb.size());
    out.clock = {field<double>(tb, O::Clock::Duration), field<double>(tb, O::Clock::Origin),
        field<double>(tb, O::Clock::Position), field<double>(tb, O::Clock::Rate),
        field<double>(tb, O::Clock::RunningRate), field<double>(tb, O::Clock::Cap),
        field<std::int64_t>(tb, O::Clock::Anchor), flag(field<std::uint8_t>(tb, O::Clock::InterpolationBlocked)),
        flag(field<std::uint8_t>(tb, O::Clock::InterpolationEnabled))};
    out.speed = scalar<float>(scene + O::Scene::Speed);
    out.speed_scale = scalar<float>(scene + O::Scene::SpeedScale);
    out.scale_speed = flag(scalar<std::uint8_t>(scene + O::Scene::ScaleSpeed));
    out.replay = flag(scalar<std::uint8_t>(scene + O::Scene::Replay));
    out.hit_radius = scalar<float>(manager + O::Manager::HitRadius);
    out.spin_modifier = flag(scalar<std::uint8_t>(manager + O::Manager::SpinModifier));
    const auto base = memory_.base();
    out.correction = {scalar<float>(base + O::CorrectionRva::Fallback), scalar<float>(base + O::CorrectionRva::Constant),
        scalar<float>(base + O::CorrectionRva::Origin), scalar<float>(base + O::CorrectionRva::Factor),
        scalar<float>(base + O::CorrectionRva::Unit)};
    position(out.cursor.position);
    for (const double value : {double(out.cursor.sensitivity), double(out.cursor.bounds_scale),
        out.clock.duration, out.clock.origin, out.clock.position, out.clock.rate, out.clock.running_rate, out.clock.cap,
        double(out.speed), double(out.speed_scale), double(out.hit_radius), double(out.correction.fallback),
        double(out.correction.constant), double(out.correction.origin), double(out.correction.factor), double(out.correction.unit)}) finite(value);
    require(out.cursor.sensitivity > 0 && out.cursor.bounds_scale > 0 && out.hit_radius > 0,
        ErrorCode::invalid_data, "Invalid cursor scale or hit radius");

    for (const auto& saved : links)
        require(scalar<Address>(saved.slot) == saved.value, ErrorCode::changed_during_read, "Object graph changed during the read");
    require(scalar<std::int32_t>(list + O::List::Version) == version &&
        scalar<std::int32_t>(list + O::List::Count) == count &&
        scalar<std::int32_t>(array + O::Array::Length) == capacity &&
        scalar<std::int32_t>(positions + O::Array::Length) == position_count &&
        scalar<std::int32_t>(title + O::String::Length) == length &&
        scalar<std::uint8_t>(pause + O::Pause::Active) == 1,
        ErrorCode::changed_during_read, "Map or pause state changed during the read");
    return out;
}

}
