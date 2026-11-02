#define NOMINMAX
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <tlhelp32.h>
#include <algorithm>
#include <array>
#include <cmath>
#include <cstdint>
#include <cstring>
#include <iomanip>
#include <iostream>
#include <limits>
#include <optional>
#include <span>
#include <sstream>
#include <string>
#include <string_view>
#include <type_traits>
#include <vector>
#pragma comment(lib, "user32.lib")
struct RHCNote { int32_t timeMs; float x, y; };
static_assert(sizeof(RHCNote) == 12);
static_assert(sizeof(void*) == 8, "Build for x64");


namespace RhythiaOffsets {
namespace Root {
inline constexpr uintptr_t App = 0x08;
}
namespace App {
inline constexpr uintptr_t Scene = 0x18;
}
namespace Scene {
inline constexpr uintptr_t Cursor = 0xE0, Map = 0x28, PauseOverlay = 0x78, Audio = 0xB0;
inline constexpr uintptr_t SettingsOwner = 0x108, Manager = 0x80, Speed = 0x178;
inline constexpr uintptr_t SpeedScale = 0x188, ScaleSpeed = 0x1B1, Replay = 0x1AF;
}
namespace Pause {
inline constexpr uintptr_t Active = 0x60;
}
namespace Audio {
inline constexpr uintptr_t Clock = 0x10, DirectDuration = 0x0C, DirectPosition = 0x14;
}
namespace Clock {
inline constexpr size_t SnapshotSize = 0xD8;
inline constexpr size_t Duration = 0x58, Origin = 0x90, Position = 0x88, Rate = 0x68;
inline constexpr size_t RunningRate = 0x60, Cap = 0xA8, Anchor = 0x70;
inline constexpr size_t InterpolationBlocked = 0xCC, InterpolationEnabled = 0xCF;
}
namespace Settings {
inline constexpr uintptr_t Settings = 0x10, GlobalOffset = 0x598, Value = 0x10;
}
namespace Map {
inline constexpr uintptr_t Title = 0x28, Notes = 0x40, SongOffset = 0xA0, TimingMode = 0xAC, Offset = 0xB8;
}
namespace Manager {
inline constexpr uintptr_t Positions = 0xF0, HitRadius = 0x16C, SpinModifier = 0x17D;
}
namespace List {
inline constexpr uintptr_t Array = 0x08, Count = 0x10, Version = 0x14;
}
namespace Array {
inline constexpr uintptr_t Length = 0x08, Data = 0x10;
}
namespace String {
inline constexpr uintptr_t Length = 0x08, Data = 0x0C;
}
namespace Cursor {
inline constexpr size_t SnapshotSize = 0xA0;
inline constexpr size_t Sensitivity = 0x44, BoundsScale = 0x38, Mode = 0x28, Inverted = 0x54, X = 0x98,
                        Y = 0x9C;
inline constexpr double BoundsMultiplier = 1.5, BoundsPadding = 0.13124999403953552;
inline constexpr double InputScale = 0.017999999225139618, HitRadiusScale = 0.5699999928474426;
}
namespace CorrectionRva {
inline constexpr uintptr_t Fallback = 0x0F45FDF8, Constant = 0x0F45FDE0, Origin = 0x0F45FDE4;
inline constexpr uintptr_t Factor = 0x0F45FDE8, Unit = 0x0F45FDEC;
}
}

namespace RhythiaProfile {
inline constexpr char Name[] = "Steam build 26184811 (x64)";
inline constexpr char ExecutableSha256[] = "6dff318cd3afd3ccfcaf659f1c142e3182fab5ad72d38ed152333a3a6621ac6a";
inline constexpr uint32_t TimeDateStamp = 0x6ADCDA47, ImageSize = 0x0FF78000;
inline constexpr uintptr_t Root = 0x0FB3AC50, AppType = 0x0EC56128, SceneType = 0x0EC69550;
inline constexpr uintptr_t MapType = 0x0EC73CB8, ManagerType = 0x0EC698C0, CursorType = 0x0EC692B0;
inline constexpr uintptr_t DirectAudioType = 0x0EC7D900;
inline constexpr uintptr_t AudioType = 0x0EC7DCE0, ClockType = 0x0EC7D720, PauseType = 0x0EC69500;
inline constexpr uintptr_t NotesType = 0x0F3EDE88, PositionsType = 0x0F3FE038, StringType = 0x0ECB4710;
inline constexpr uintptr_t SignatureRva = 0x004EBD70, Signature2Rva = 0x004EB130;
inline constexpr std::array<uint8_t, 16> Signature{0x56, 0x53, 0x48, 0x83, 0xEC, 0x28, 0x48, 0x8B,
                                                   0xD9, 0x4C, 0x8B, 0x83, 0x08, 0x01, 0x00, 0x00};
inline constexpr std::array<uint8_t, 16> Signature2{0x55, 0x41, 0x56, 0x57, 0x56, 0x53, 0x48, 0x81,
                                                    0xEC, 0x10, 0x01, 0x00, 0x00, 0x0F, 0x29, 0xB4};
}


class MemoryReader {
  public:
    explicit MemoryReader(HANDLE process) : process_(process) {}
    bool ReadBytes(uintptr_t address, void* output, size_t size) const;
    template <class T> std::optional<T> Read(uintptr_t address) const {
        static_assert(std::is_trivially_copyable_v<T>);
        T value{};
        if (!ReadBytes(address, &value, sizeof(T)))
            return std::nullopt;
        return value;
    }
    template <class T> bool ReadArray(uintptr_t address, std::span<T> values) const {
        static_assert(std::is_trivially_copyable_v<T>);
        return ReadBytes(address, values.data(), values.size_bytes());
    }
    static std::optional<uintptr_t> Add(uintptr_t address, uintptr_t offset) {
        if (!address || address > std::numeric_limits<uintptr_t>::max() - offset)
            return std::nullopt;
        return address + offset;
    }

  private:
    HANDLE process_{};
};


class GameProcess {
  public:
    enum class AttachError { None, NotFound, Unavailable };
    ~GameProcess() {
        Detach();
    }
    explicit GameProcess(std::wstring executable = L"rhythia.exe") : executable_(std::move(executable)) {}
    GameProcess(const GameProcess&) = delete;
    GameProcess& operator=(const GameProcess&) = delete;
    bool Attach();
    void Detach();
    bool IsAttached() const;
    DWORD GetProcessId() const {
        return pid_;
    }
    uintptr_t GetModuleBase() const {
        return base_;
    }
    HANDLE Handle() const {
        return handle_;
    }
    const std::string& Error() const {
        return error_;
    }
    AttachError Failure() const {
        return failure_;
    }

  private:
    HANDLE handle_{};
    DWORD pid_{};
    uintptr_t base_{};
    std::string error_;
    AttachError failure_ = AttachError::None;
    std::wstring executable_;
};

enum class ReadStatus { Valid, NoMap, Error };
struct NotesSample {
    ReadStatus status = ReadStatus::Error;
    uintptr_t scene{}, mapObject{}, array{}, positions{}, list{};
    int32_t count{};
    int32_t version{};
    std::array<int32_t, 48> prefix{};
};
struct RhythiaCursorSample {
    double x{}, y{}, countsPerUnitX{}, countsPerUnitY{}, minCoordinate{}, maxCoordinate{}, hitRadius{};
    uintptr_t identity{};
};
class RhythiaReader {
  public:
    RhythiaReader(HANDLE handle, uintptr_t base) : memory_(handle), base_(base) {}
    void BeginSample() const {
        error_.clear();
    }
    std::optional<double> GetTimer() const;
    bool SupportedBuild() const;
    const std::string& DetectedBuild() const {
        SupportedBuild();
        return detectedBuild_;
    }
    std::optional<bool> GetPaused() const;
    NotesSample GetNotes() const;
    std::optional<std::vector<RHCNote>> GetLiveNotes(const NotesSample& expected) const;
    std::optional<RhythiaCursorSample> GetCursor() const;
    std::string GetTitle(uintptr_t map) const;
    const std::string& Error() const {
        return error_;
    }
    std::optional<int32_t> GetNoteCount() const;
    std::optional<std::vector<int32_t>> GetTimings(uintptr_t array, int32_t count) const;

  private:
    MemoryReader memory_;
    uintptr_t base_{};
    mutable std::optional<bool> supported_;
    mutable std::string error_;
    mutable std::string detectedBuild_;
    std::optional<uintptr_t> Scene() const;
    std::optional<uintptr_t> Pointer(uintptr_t parent, uintptr_t offset) const;
    bool Type(uintptr_t object, uintptr_t typeRva) const;
};

bool MemoryReader::ReadBytes(uintptr_t address, void* output, size_t size) const {
    if (!process_ || !address || !output || !size || address > UINTPTR_MAX - (size - 1))
        return false;
    SIZE_T read{};
    return ReadProcessMemory(process_, reinterpret_cast<const void*>(address), output, size, &read) &&
           read == size;
}


bool GameProcess::Attach() {
    Detach();
    error_.clear();
    failure_ = AttachError::Unavailable;
    HANDLE snapshot = CreateToolhelp32Snapshot(TH32CS_SNAPPROCESS, 0);
    if (snapshot == INVALID_HANDLE_VALUE) {
        error_ = "Process enumeration failed: " + std::to_string(GetLastError());
        return false;
    }
    PROCESSENTRY32W entry{sizeof(entry)};
    if (Process32FirstW(snapshot, &entry))
        do {
            if (_wcsicmp(entry.szExeFile, executable_.c_str()) == 0) {
                pid_ = entry.th32ProcessID;
                break;
            }
        } while (Process32NextW(snapshot, &entry));
    CloseHandle(snapshot);
    if (!pid_) {
        failure_ = AttachError::NotFound;
        error_ = "Rhythia process not found";
        return false;
    }
    handle_ = OpenProcess(PROCESS_VM_READ | PROCESS_QUERY_INFORMATION, FALSE, pid_);
    if (!handle_) {
        error_ = "OpenProcess failed: " + std::to_string(GetLastError());
        Detach();
        return false;
    }
    HANDLE modules = INVALID_HANDLE_VALUE;
    for (int attempt = 0; attempt < 8; ++attempt) {
        modules = CreateToolhelp32Snapshot(TH32CS_SNAPMODULE | TH32CS_SNAPMODULE32, pid_);
        if (modules != INVALID_HANDLE_VALUE || GetLastError() != ERROR_BAD_LENGTH)
            break;
    }
    if (modules != INVALID_HANDLE_VALUE) {
        MODULEENTRY32W module{sizeof(module)};
        if (Module32FirstW(modules, &module))
            do {
                if (_wcsicmp(module.szModule, executable_.c_str()) == 0) {
                    base_ = reinterpret_cast<uintptr_t>(module.modBaseAddr);
                    break;
                }
            } while (Module32NextW(modules, &module));
        CloseHandle(modules);
    }
    if (!base_) {
        error_ = "Module base unavailable: " + std::to_string(GetLastError());
        Detach();
        return false;
    }
    failure_ = AttachError::None;
    return true;
}
void GameProcess::Detach() {
    if (handle_)
        CloseHandle(handle_);
    handle_ = nullptr;
    pid_ = 0;
    base_ = 0;
}
bool GameProcess::IsAttached() const {
    DWORD code{};
    return handle_ && GetExitCodeProcess(handle_, &code) && code == STILL_ACTIVE;
}

namespace offsets = RhythiaOffsets;
namespace {
template <class T, size_t N> T Field(const std::array<std::byte, N>& bytes, size_t offset) {
    T value{};
    std::memcpy(&value, bytes.data() + offset, sizeof(value));
    return value;
}
bool Same(const NotesSample& a, const NotesSample& b) {
    return a.status == ReadStatus::Valid && b.status == ReadStatus::Valid && a.scene == b.scene &&
           a.mapObject == b.mapObject && a.list == b.list && a.array == b.array &&
           a.positions == b.positions && a.count == b.count && a.version == b.version && a.prefix == b.prefix;
}
bool Finite(double value, double limit = 1e9) {
    return std::isfinite(value) && std::abs(value) < limit;
}
}
std::optional<uintptr_t> RhythiaReader::Pointer(uintptr_t parent, uintptr_t offset) const {
    const auto address = MemoryReader::Add(parent, offset);
    const auto value = address ? memory_.Read<uintptr_t>(*address) : std::nullopt;
    if (!value || (*value && (*value < 0x10000 || *value > 0x00007FFFFFFFFFFF)))
        return std::nullopt;
    return value;
}
bool RhythiaReader::Type(uintptr_t object, uintptr_t rva) const {
    const auto actual = object ? memory_.Read<uintptr_t>(object) : std::nullopt;
    const auto expected = MemoryReader::Add(base_, rva);
    return actual && expected && *actual == *expected;
}
bool RhythiaReader::SupportedBuild() const {
    if (supported_) {
        if (!*supported_)
            error_ = "Unsupported Rhythia build: verified memory layout does not match";
        return *supported_;
    }
    supported_ = false;
    const auto dos = memory_.Read<IMAGE_DOS_HEADER>(base_);
    if (dos && dos->e_magic == IMAGE_DOS_SIGNATURE && dos->e_lfanew >= 64 && dos->e_lfanew < 0x100000) {
        const auto address = MemoryReader::Add(base_, static_cast<uintptr_t>(dos->e_lfanew));
        const auto nt = address ? memory_.Read<IMAGE_NT_HEADERS64>(*address) : std::nullopt;
        if (nt && nt->Signature == IMAGE_NT_SIGNATURE) {
            std::ostringstream identity;
            identity << (nt->FileHeader.Machine == IMAGE_FILE_MACHINE_AMD64 ? "x64"
                                                                            : "Unsupported architecture")
                     << " / PE " << std::hex << std::uppercase << std::setfill('0') << std::setw(8)
                     << nt->FileHeader.TimeDateStamp << " / image " << std::setw(8)
                     << nt->OptionalHeader.SizeOfImage;
            detectedBuild_ = identity.str();
        }
        std::array<uint8_t, 16> first{}, second{};
        const auto firstAddress = MemoryReader::Add(base_, RhythiaProfile::SignatureRva);
        const auto secondAddress = MemoryReader::Add(base_, RhythiaProfile::Signature2Rva);
        if (nt && nt->Signature == IMAGE_NT_SIGNATURE && nt->FileHeader.Machine == IMAGE_FILE_MACHINE_AMD64 &&
            nt->OptionalHeader.Magic == IMAGE_NT_OPTIONAL_HDR64_MAGIC &&
            nt->FileHeader.TimeDateStamp == RhythiaProfile::TimeDateStamp &&
            nt->OptionalHeader.SizeOfImage == RhythiaProfile::ImageSize && firstAddress && secondAddress &&
            memory_.ReadBytes(*firstAddress, first.data(), first.size()) &&
            memory_.ReadBytes(*secondAddress, second.data(), second.size()) &&
            first == RhythiaProfile::Signature && second == RhythiaProfile::Signature2)
            supported_ = true;
    }
    if (!*supported_)
        error_ = "Unsupported Rhythia build: verified memory layout does not match";
    return *supported_;
}
std::optional<uintptr_t> RhythiaReader::Scene() const {
    if (!SupportedBuild())
        return std::nullopt;
    const auto root = Pointer(base_, RhythiaProfile::Root);
    if (!root)
        return std::nullopt;
    if (!*root)
        return uintptr_t{};
    const auto app = Pointer(*root, offsets::Root::App);
    if (!app || !*app || !Type(*app, RhythiaProfile::AppType))
        return std::nullopt;
    const auto scene = Pointer(*app, offsets::App::Scene);
    if (!scene)
        return std::nullopt;
    if (!*scene)
        return uintptr_t{};
    const auto type = memory_.Read<uintptr_t>(*scene);
    if (!type)
        return std::nullopt;
    return *type == base_ + RhythiaProfile::SceneType ? *scene : uintptr_t{};
}
std::optional<bool> RhythiaReader::GetPaused() const {
    const auto scene = Scene();
    if (!scene || !*scene)
        return std::nullopt;
    const auto overlay = Pointer(*scene, offsets::Scene::PauseOverlay);
    if (!overlay)
        return std::nullopt;
    if (!*overlay)
        return false;
    if (!Type(*overlay, RhythiaProfile::PauseType))
        return std::nullopt;
    const auto paused = memory_.Read<uint8_t>(*overlay + offsets::Pause::Active);
    return paused && *paused <= 1 ? std::optional<bool>(*paused != 0) : std::nullopt;
}
std::optional<double> RhythiaReader::GetTimer() const {
    const auto scene = Scene();
    if (!scene || !*scene)
        return std::nullopt;
    const auto replay = memory_.Read<uint8_t>(*scene + offsets::Scene::Replay);
    if (!replay || *replay)
        return std::nullopt;
    const auto audio = Pointer(*scene, offsets::Scene::Audio);
    if (!audio || !*audio) return std::nullopt;
    double value{}, duration{};
    int64_t anchor{};
    std::optional<uintptr_t> clock;
    if (Type(*audio, RhythiaProfile::DirectAudioType)) {
        const auto position = memory_.Read<float>(*audio + offsets::Audio::DirectPosition);
        const auto length = memory_.Read<float>(*audio + offsets::Audio::DirectDuration);
        if (!position || !length || !Finite(*position) || !Finite(*length) || *length < 0)
            return std::nullopt;
        value = *position;
        duration = *length;
    } else if (Type(*audio, RhythiaProfile::AudioType)) {
        clock = Pointer(*audio, offsets::Audio::Clock);
        if (!clock || !*clock || !Type(*clock, RhythiaProfile::ClockType))
            return std::nullopt;
        std::array<std::byte, offsets::Clock::SnapshotSize> data{};
        if (!memory_.ReadBytes(*clock, data.data(), data.size()))
            return std::nullopt;
        duration = Field<double>(data, offsets::Clock::Duration);
        value = Field<double>(data, offsets::Clock::Position);
        anchor = Field<int64_t>(data, offsets::Clock::Anchor);
        if (Field<uint8_t>(data, offsets::Clock::InterpolationEnabled) &&
            !Field<uint8_t>(data, offsets::Clock::InterpolationBlocked) && anchor &&
            Field<double>(data, offsets::Clock::RunningRate) > 0) {
            LARGE_INTEGER counter{};
            if (!QueryPerformanceCounter(&counter))
                return std::nullopt;
            const double origin = Field<double>(data, offsets::Clock::Origin),
                         rate = Field<double>(data, offsets::Clock::Rate),
                         cap = Field<double>(data, offsets::Clock::Cap);
            if (!Finite(origin) || !Finite(rate, 1e3) || rate <= 0 || !Finite(cap))
                return std::nullopt;
            value = std::min(origin + static_cast<double>(std::max<int64_t>(0, counter.QuadPart - anchor)) * rate,
                             cap);
        }
        if (!Finite(value) || !Finite(duration) || duration < 0)
            return std::nullopt;
        value = std::clamp(value, 0.0, duration);
    } else {
        error_ = "Unsupported audio object type";
        return std::nullopt;
    }
    const auto map = Pointer(*scene, offsets::Scene::Map),
               settingsOwner = Pointer(*scene, offsets::Scene::SettingsOwner);
    const auto settings =
        settingsOwner && *settingsOwner ? Pointer(*settingsOwner, offsets::Settings::Settings) : std::nullopt;
    const auto global =
        settings && *settings ? Pointer(*settings, offsets::Settings::GlobalOffset) : std::nullopt;
    if (!map || !*map || !Type(*map, RhythiaProfile::MapType) || !global || !*global)
        return std::nullopt;
    const auto globalOffset = memory_.Read<int32_t>(*global + offsets::Settings::Value),
               mapOffset = memory_.Read<int32_t>(*map + offsets::Map::Offset),
               songOffset = memory_.Read<int32_t>(*map + offsets::Map::SongOffset),
               mode = memory_.Read<int32_t>(*map + offsets::Map::TimingMode);
    if (!globalOffset || !mapOffset || !songOffset || !mode)
        return std::nullopt;
    const int64_t offset = static_cast<int64_t>(*globalOffset) + *mapOffset + *songOffset;
    float correction = 0;
    if (*mode == 1) {
        const auto constant = memory_.Read<float>(base_ + offsets::CorrectionRva::Constant);
        if (!constant)
            return std::nullopt;
        correction = *constant;
    } else if (*mode == 2) {
        const auto speed = memory_.Read<float>(*scene + offsets::Scene::Speed);
        const auto scaled = memory_.Read<uint8_t>(*scene + offsets::Scene::ScaleSpeed);
        const auto scale = memory_.Read<float>(*scene + offsets::Scene::SpeedScale);
        const auto origin = memory_.Read<float>(base_ + offsets::CorrectionRva::Origin),
                   factor = memory_.Read<float>(base_ + offsets::CorrectionRva::Factor),
                   unit = memory_.Read<float>(base_ + offsets::CorrectionRva::Unit),
                   fallback = memory_.Read<float>(base_ + offsets::CorrectionRva::Fallback);
        if (!speed || !scaled || !scale || !origin || !factor || !unit || !fallback)
            return std::nullopt;
        float effective = *speed * (*scaled ? *scale : 1.0f);
        if (!std::isfinite(effective) || effective <= 0)
            effective = *fallback;
        correction = ((effective - *origin) * (*factor) + *origin) * (*unit);
    }
    const float chart = static_cast<float>(value) -
                        (static_cast<float>(std::clamp<int64_t>(offset, INT32_MIN, INT32_MAX)) + correction);
    if (Scene() != scene || Pointer(*scene, offsets::Scene::Audio) != audio ||
        (clock && (Pointer(*audio, offsets::Audio::Clock) != clock ||
                   memory_.Read<int64_t>(*clock + offsets::Clock::Anchor) != anchor)) || !Finite(chart))
        return std::nullopt;
    return static_cast<double>(chart);
}
NotesSample RhythiaReader::GetNotes() const {
    NotesSample result;
    const auto scene = Scene();
    if (!scene)
        return result;
    if (!*scene) {
        result.status = ReadStatus::NoMap;
        return result;
    }
    result.scene = *scene;
    const auto map = Pointer(*scene, offsets::Scene::Map), manager = Pointer(*scene, offsets::Scene::Manager);
    if (!map || !manager)
        return result;
    if (!*map) {
        result.status = ReadStatus::NoMap;
        return result;
    }
    if (!Type(*map, RhythiaProfile::MapType) || !*manager || !Type(*manager, RhythiaProfile::ManagerType))
        return result;
    result.mapObject = *map;
    const auto list = Pointer(*map, offsets::Map::Notes),
               positions = Pointer(*manager, offsets::Manager::Positions);
    if (!list || !*list || !positions || !*positions || !Type(*positions, RhythiaProfile::PositionsType))
        return result;
    result.list = *list;
    result.positions = *positions;
    const auto array = Pointer(*list, offsets::List::Array);
    const auto count = memory_.Read<int32_t>(*list + offsets::List::Count),
               version = memory_.Read<int32_t>(*list + offsets::List::Version);
    if (!array || !*array || !count || !version || *count < 0 || *count > 2000000 ||
        !Type(*array, RhythiaProfile::NotesType))
        return result;
    const auto capacity = memory_.Read<int32_t>(*array + offsets::Array::Length),
               positionCount = memory_.Read<int32_t>(*positions + offsets::Array::Length);
    if (!capacity || !positionCount || *capacity < *count || *positionCount != *count)
        return result;
    result.array = *array;
    result.count = *count;
    result.version = *version;
    if (!*count) {
        result.status = ReadStatus::NoMap;
        return result;
    }
    size_t prefixIndex = 0;
    std::array<RHCNote, 16> sample{};
    for (const int32_t start : {0, std::max(0, *count / 2 - 8), std::max(0, *count - 16)}) {
        const auto length = static_cast<size_t>(std::min(16, *count - start));
        if (!memory_.ReadBytes(*array + offsets::Array::Data +
                                   static_cast<uintptr_t>(start) * sizeof(RHCNote),
                               sample.data(), length * sizeof(RHCNote)))
            return result;
        for (size_t i = 0; i < length; ++i) {
            if (sample[i].timeMs < 0)
                return result;
            result.prefix[prefixIndex++] = sample[i].timeMs;
        }
    }
    result.status = ReadStatus::Valid;
    return result;
}
std::optional<int32_t> RhythiaReader::GetNoteCount() const {
    const auto sample = GetNotes();
    return sample.status == ReadStatus::Error ? std::nullopt : std::optional<int32_t>(sample.count);
}
std::optional<std::vector<int32_t>> RhythiaReader::GetTimings(uintptr_t array, int32_t count) const {
    if (!SupportedBuild() || count < 1 || count > 2000000)
        return std::nullopt;
    const auto address = MemoryReader::Add(array, offsets::Array::Data);
    if (!address)
        return std::nullopt;
    std::vector<RHCNote> notes(static_cast<size_t>(count));
    if (!memory_.ReadArray<RHCNote>(*address, notes))
        return std::nullopt;
    std::vector<int32_t> timings;
    timings.reserve(notes.size());
    for (const auto& note : notes) {
        if (note.timeMs < 0)
            return std::nullopt;
        timings.push_back(note.timeMs);
    }
    return timings;
}
std::optional<std::vector<RHCNote>> RhythiaReader::GetLiveNotes(const NotesSample& expected) const {
    if (!Same(expected, GetNotes()))
        return std::nullopt;
    std::vector<RHCNote> notes(static_cast<size_t>(expected.count));
    struct WorldPosition {
        float x, y;
    };
    std::vector<WorldPosition> positions(notes.size());
    if (!memory_.ReadArray<RHCNote>(expected.array + offsets::Array::Data, notes) ||
        !memory_.ReadArray<WorldPosition>(expected.positions + offsets::Array::Data, positions))
        return std::nullopt;
    for (size_t i = 0; i < notes.size(); ++i) {
        if (notes[i].timeMs < 0 || !Finite(positions[i].x, 1e4) || !Finite(positions[i].y, 1e4))
            return std::nullopt;
        notes[i].x = positions[i].x + 1;
        notes[i].y = 1 - positions[i].y;
        if (i && notes[i].timeMs < notes[i - 1].timeMs)
            return std::nullopt;
    }
    return Same(expected, GetNotes()) ? std::optional(std::move(notes)) : std::nullopt;
}
std::optional<RhythiaCursorSample> RhythiaReader::GetCursor() const {
    const auto scene = Scene();
    if (!scene || !*scene)
        return std::nullopt;
    const auto cursor = Pointer(*scene, offsets::Scene::Cursor),
               manager = Pointer(*scene, offsets::Scene::Manager);
    if (!cursor || !*cursor || !manager || !*manager || !Type(*cursor, RhythiaProfile::CursorType) ||
        !Type(*manager, RhythiaProfile::ManagerType))
        return std::nullopt;
    std::array<std::byte, offsets::Cursor::SnapshotSize> data{};
    if (!memory_.ReadBytes(*cursor, data.data(), data.size()))
        return std::nullopt;
    if (Field<int32_t>(data, offsets::Cursor::Mode) != 1) {
        error_ = "AutoPlay needs Relative cursor mode in Rhythia";
        return std::nullopt;
    }
    const auto spin = memory_.Read<uint8_t>(*manager + offsets::Manager::SpinModifier);
    if (!spin || *spin) {
        error_ = "AutoPlay does not support the Spin modifier";
        return std::nullopt;
    }
    const double sensitivity = Field<float>(data, offsets::Cursor::Sensitivity),
                 x = Field<float>(data, offsets::Cursor::X), y = Field<float>(data, offsets::Cursor::Y),
                 bound =
                     Field<float>(data, offsets::Cursor::BoundsScale) * offsets::Cursor::BoundsMultiplier -
                     offsets::Cursor::BoundsPadding;
    const auto radius = memory_.Read<float>(*manager + offsets::Manager::HitRadius);
    if (!Finite(sensitivity, 1e4) || sensitivity <= 0 || !Finite(x, 1e4) || !Finite(y, 1e4) ||
        !Finite(bound, 1e4) || bound <= 0 || !radius || !Finite(*radius, 1e4) || *radius <= 0)
        return std::nullopt;
    const double gain = (Field<uint8_t>(data, offsets::Cursor::Inverted) ? -1.0 : 1.0) /
                        (offsets::Cursor::InputScale * sensitivity);
    if (Scene() != scene || Pointer(*scene, offsets::Scene::Cursor) != cursor)
        return std::nullopt;
    return RhythiaCursorSample{
        x + 1, 1 - y, gain, gain, 1 - bound, 1 + bound, offsets::Cursor::HitRadiusScale * (*radius), *cursor};
}
std::string RhythiaReader::GetTitle(uintptr_t map) const {
    if (!SupportedBuild() || !Type(map, RhythiaProfile::MapType))
        return {};
    const auto string = Pointer(map, offsets::Map::Title);
    if (!string || !*string || !Type(*string, RhythiaProfile::StringType))
        return {};
    const auto length = memory_.Read<int32_t>(*string + offsets::String::Length);
    if (!length || *length <= 0 || *length > 4096)
        return {};
    std::wstring wide(static_cast<size_t>(*length), L'\0');
    if (!memory_.ReadBytes(*string + offsets::String::Data, wide.data(), wide.size() * sizeof(wchar_t)))
        return {};
    const int count = WideCharToMultiByte(CP_UTF8, WC_ERR_INVALID_CHARS, wide.data(), *length, nullptr, 0,
                                          nullptr, nullptr);
    if (count <= 0)
        return {};
    std::string result(static_cast<size_t>(count), '\0');
    WideCharToMultiByte(CP_UTF8, WC_ERR_INVALID_CHARS, wide.data(), *length, result.data(), count, nullptr,
                        nullptr);
    return result;
}

class TickWait {
    HANDLE timer_ = CreateWaitableTimerExW(nullptr, nullptr, 0x2, TIMER_MODIFY_STATE | SYNCHRONIZE);
public:
    ~TickWait() { if (timer_) CloseHandle(timer_); }
    void wait() const {
        LARGE_INTEGER due{};
        due.QuadPart = -20000;
        if (timer_ && SetWaitableTimer(timer_, &due, 0, nullptr, nullptr, FALSE))
            WaitForSingleObject(timer_, INFINITE);
        else Sleep(2);
    }
};
struct Point { double x{}, y{}; };
Point Blend(Point a, Point b, double t) {
    t = std::clamp(t, 0.0, 1.0);
    return {a.x + (b.x - a.x) * t, a.y + (b.y - a.y) * t};
}
Point Aim(const std::vector<RHCNote>& notes, double time, double startTime, Point start) {
    const auto next = std::upper_bound(notes.begin(), notes.end(), time,
        [](double t, const RHCNote& note) { return t < note.timeMs; });
    if (next == notes.end()) return {notes.back().x, notes.back().y};
    Point from = start;
    double begin = startTime;
    if (next != notes.begin() && (next - 1)->timeMs >= startTime) {
        const auto& previous = *(next - 1);
        from = {previous.x, previous.y};
        begin = previous.timeMs;
    }
    const double span = next->timeMs - begin;
    return Blend(from, {next->x, next->y}, span > 0 ? (time - begin) / span : 1);
}
bool Move(Point target, Point& position, Point& residual, const RhythiaCursorSample& cursor, DWORD pid) {
    const double x = (target.x - position.x) * cursor.countsPerUnitX + residual.x;
    const double y = (target.y - position.y) * cursor.countsPerUnitY + residual.y;
    if (!std::isfinite(x) || !std::isfinite(y) || std::abs(x) > 100000 || std::abs(y) > 100000)
        return false;
    const LONG dx = static_cast<LONG>(std::lround(x)), dy = static_cast<LONG>(std::lround(y));
    DWORD foreground{};
    GetWindowThreadProcessId(GetForegroundWindow(), &foreground);
    if (foreground != pid) return false;
    if (dx || dy) {
        INPUT input{};
        input.type = INPUT_MOUSE;
        input.mi.dx = dx;
        input.mi.dy = dy;
        input.mi.dwFlags = MOUSEEVENTF_MOVE;
        if (SendInput(1, &input, sizeof(input)) != 1) return false;
    }
    residual = {x - dx, y - dy};
    position = target;
    return true;
}
int SelfTest() {
    int checks = 0;
    auto check = [&](bool ok) { ++checks; if (!ok) throw std::runtime_error("Test " + std::to_string(checks)); };
    const std::vector<RHCNote> notes{{100,0,0},{200,2,0},{300,2,2}};
    check(Aim(notes, 50, 0, {1,1}).x == .5);
    check(Aim(notes, 100, 0, {1,1}).x == 0);
    check(Aim(notes, 150, 0, {1,1}).x == 1);
    check(Aim(notes, 250, 0, {1,1}).y == 1);
    check(Aim(notes, 400, 0, {1,1}).y == 2);
    check(Aim(notes, 175, 150, {0,0}).x == 1);
    check(Aim(notes, -50, 0, {1,1}).x == 1);
    check(Blend({0,0},{1,1},2).x == 1);
    check(Blend({0,0},{1,1},-1).x == 0);
    const std::vector<RHCNote> duplicate{{100,0,0},{100,0,0},{200,2,0}};
    check(Aim(duplicate, 100, 0, {1,1}).x == 0);
    check(Aim(duplicate, 150, 0, {1,1}).x == 1);
    std::cout << checks << " checks passed. No game access or input.\n";
    return 0;
}
int main(int argc, char** argv) {
    if (argc == 2 && std::string_view(argv[1]) == "--self-test") return SelfTest();
    const bool inspect = argc == 2 && std::string_view(argv[1]) == "--inspect";
    if (argc > 1 && !inspect) {
        std::cerr << "Usage: Autoplay.exe [--inspect | --self-test]\n";
        return 2;
    }
    GameProcess process;
    if (!process.Attach()) { std::cerr << process.Error() << '\n'; return 1; }
    RhythiaReader reader(process.Handle(), process.GetModuleBase());
    if (!reader.SupportedBuild()) { std::cerr << reader.Error() << '\n'; return 1; }
    if (inspect) {
        const auto notes = reader.GetNotes();
        const auto time = reader.GetTimer();
        const auto cursor = reader.GetCursor();
        const auto paused = reader.GetPaused();
        const auto replay = notes.scene ? MemoryReader(process.Handle()).Read<uint8_t>(notes.scene + offsets::Scene::Replay) : std::nullopt;
        std::cout << "Paused: " << (paused ? (*paused ? "yes" : "no") : "unavailable")
                  << "\nReplay: " << (replay ? (*replay ? "yes (unsupported)" : "no") : "unavailable") << '\n';
        std::cout << RhythiaProfile::Name << "\nNotes: " << notes.count
                  << "\nClock: " << (time ? std::to_string(*time) : "unavailable")
                  << "\nRelative cursor: " << (cursor ? "ready" : "unavailable") << '\n';
        if (!reader.Error().empty()) std::cerr << reader.Error() << '\n';
        return notes.status == ReadStatus::Valid && time && cursor ? 0 : 1;
    }
    std::cout << RhythiaProfile::Name << "\nF8: toggle | F10: quit | initially disabled\n";
    bool enabled = false, held = false, synchronized = false;
    std::string lastError;
    NotesSample cached{};
    std::vector<RHCNote> notes;
    Point position{}, residual{}, start{};
    double startTime = 0, lastTime = 0, leadMs = 0;
    TickWait tick;
    uintptr_t cursorIdentity{};
    while (process.IsAttached() && !(GetAsyncKeyState(VK_F10) & 0x8000)) {
        const bool pressed = (GetAsyncKeyState(VK_F8) & 0x8000) != 0;
        if (pressed && !held) {
            enabled = !enabled;
            synchronized = false;
            std::cout << (enabled ? "Enabled\n" : "Disabled\n");
        }
        held = pressed;
        DWORD foreground{};
        GetWindowThreadProcessId(GetForegroundWindow(), &foreground);
        const auto paused = reader.GetPaused();
        if (!enabled || foreground != process.GetProcessId() || !paused || *paused) {
            synchronized = false;
            Sleep(8);
            continue;
        }
        reader.BeginSample();
        const auto sample = reader.GetNotes();
        const auto time = reader.GetTimer();
        const auto cursor = reader.GetCursor();
        if (sample.status != ReadStatus::Valid || !time || !cursor) {
            const std::string message = reader.Error().empty() ? "Waiting for valid gameplay data" : reader.Error();
            if (message != lastError) { std::cerr << message << '\n'; lastError = message; }
            synchronized = false;
            Sleep(8);
            continue;
        }
        lastError.clear();
        if (!Same(sample, cached)) {
            auto chart = reader.GetLiveNotes(sample);
            if (!chart || chart->empty()) { synchronized = false; Sleep(8); continue; }
            notes = std::move(*chart);
            cached = sample;
            synchronized = false;
        }
        if (notes.empty() || *time > notes.back().timeMs) { synchronized = false; Sleep(8); continue; }
        if (!synchronized || *time < lastTime || *time - lastTime > 100 || cursor->identity != cursorIdentity) {
            position = start = {cursor->x, cursor->y};
            residual = {};
            startTime = *time;
            leadMs = 0;
            synchronized = true;
            cursorIdentity = cursor->identity;
        }
        const double step = *time - lastTime;
        if (step > 0 && step < 100) leadMs = std::clamp(step, 0.0, 32.0);
        auto target = Aim(notes, *time + leadMs, startTime, start);
        target.x = std::clamp(target.x, cursor->minCoordinate, cursor->maxCoordinate);
        target.y = std::clamp(target.y, cursor->minCoordinate, cursor->maxCoordinate);
        if (!Move(target, position, residual, *cursor, process.GetProcessId())) {
            enabled = synchronized = false;
            std::cerr << "Input stopped. Refocus the game and press F8 to retry.\n";
        }
        lastTime = *time;
        tick.wait();
    }
    return 0;
}
