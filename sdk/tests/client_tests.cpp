#include "rhythia/Client.hpp"
#include <algorithm>
#include <cstring>
#include <functional>
#include <iostream>
#include <limits>
#include <map>
#include <vector>

using rhythia::Address;
using rhythia::ErrorCode;
namespace {
constexpr Address base = 0x140000000, root = 0x200000000, app = root + 0x1000,
    scene = root + 0x2000, pause = root + 0x3000, cursor = root + 0x4000,
    map = root + 0x5000, manager = root + 0x6000, audio = root + 0x7000,
    clock_object = root + 0x8000, list = root + 0x9000, title = root + 0xA000,
    owner = root + 0xB000, settings = root + 0xC000, global = root + 0xD000,
    notes = root + 0x100000, positions = root + 0x200000;

struct Fixture : rhythia::Memory {
    std::map<Address, std::vector<std::uint8_t>> blocks;
    std::string hash{rhythia::exe_sha256};
    mutable std::function<void(Address)> on_read;
    Address base() const noexcept override { return ::base; }
    std::string_view sha256() const noexcept override { return hash; }
    void read(Address address, void* target, std::size_t bytes) const override {
        auto it = blocks.upper_bound(address);
        if (it == blocks.begin()) throw rhythia::Error(ErrorCode::read_failed, "Unmapped address");
        --it;
        const auto offset = address - it->first;
        if (offset > it->second.size() || bytes > it->second.size() - offset)
            throw rhythia::Error(ErrorCode::read_failed, "Short read");
        std::memcpy(target, it->second.data() + offset, bytes);
        if (on_read) on_read(address);
    }
    template<class T> void put(Address address, T value) {
        auto it = blocks.upper_bound(address); --it;
        if (address - it->first + sizeof(T) > it->second.size()) throw std::runtime_error("Broken fixture");
        std::memcpy(it->second.data() + address - it->first, &value, sizeof(value));
    }
    void ptr(Address slot, Address value) { put(slot, value); }
    void chart(std::int32_t count) {
        blocks[notes].assign(16 + std::size_t(count) * 12, 0);
        blocks[positions].assign(16 + std::size_t(count) * 8, 0);
        ptr(notes, ::base + 0xF3EDE88); ptr(positions, ::base + 0xF3FE038);
        put(notes + 8, count); put(positions + 8, count); put(list + 16, count);
        for (std::int32_t i = 0; i < count; ++i) {
            put(notes + 16 + Address(i) * 12, i * 100);
            put(notes + 20 + Address(i) * 12, float(i % 3));
            put(notes + 24 + Address(i) * 12, float((i / 3) % 3));
            put(positions + 16 + Address(i) * 8, float(i % 3) - 1);
            put(positions + 20 + Address(i) * 8, float((i / 3) % 3) - 1);
        }
    }
    Fixture() {
        blocks[::base].resize(4096);
        blocks[::base + 0xFB3AC50].resize(8);
        blocks[::base + 0x4EBD70] = {0x56,0x53,0x48,0x83,0xEC,0x28,0x48,0x8B,0xD9,0x4C,0x8B,0x83,8,1,0,0};
        blocks[::base + 0x4EB130] = {0x55,0x41,0x56,0x57,0x56,0x53,0x48,0x81,0xEC,0x10,1,0,0,0x0F,0x29,0xB4};
        blocks[::base + 0xF45FDE0].resize(32);
        put<std::uint16_t>(::base, 0x5A4D); put<std::uint32_t>(::base + 0x3C, 0x80);
        put<std::uint32_t>(::base + 0x80, 0x4550); put<std::uint16_t>(::base + 0x84, 0x8664);
        put<std::uint16_t>(::base + 0x98, 0x20B); put<std::uint32_t>(::base + 0xD0, 0xFF78000);
        for (Address address = root; address <= global; address += 4096) blocks[address].resize(4096);
        ptr(::base + 0xFB3AC50, root); ptr(root + 8, app); ptr(app, ::base + 0xEC56128);
        ptr(app + 24, scene); ptr(scene, ::base + 0xEC69550);
        ptr(scene + 0x78, pause); ptr(pause, ::base + 0xEC69500); put<std::uint8_t>(pause + 0x60, 1);
        ptr(scene + 0xE0, cursor); ptr(cursor, ::base + 0xEC692B0);
        ptr(scene + 0x28, map); ptr(map, ::base + 0xEC73CB8);
        ptr(scene + 0x80, manager); ptr(manager, ::base + 0xEC698C0);
        ptr(scene + 0xB0, audio); ptr(audio, ::base + 0xEC7DCE0);
        ptr(audio + 16, clock_object); ptr(clock_object, ::base + 0xEC7D720);
        ptr(map + 0x40, list); ptr(list + 8, notes); put<std::int32_t>(list + 20, 9);
        ptr(manager + 0xF0, positions); chart(4);
        ptr(map + 0x28, title); ptr(title, ::base + 0xECB4710); put<std::int32_t>(title + 8, 3);
        put<char16_t>(title + 12, u'A'); put<char16_t>(title + 14, u'\u2606'); put<char16_t>(title + 16, u'B');
        ptr(scene + 0x108, owner); ptr(owner + 16, settings); ptr(settings + 0x598, global);
        put<std::int32_t>(global + 16, -10); put<std::int32_t>(map + 0xA0, 20);
        put<std::int32_t>(map + 0xB8, 30); put<std::int32_t>(map + 0xAC, 2);
        put<float>(cursor + 0x44, 0.15f); put<float>(cursor + 0x38, 1.f); put<std::int32_t>(cursor + 0x28, 1);
        put<float>(cursor + 0x98, 0.25f); put<float>(cursor + 0x9C, -0.5f);
        put<double>(clock_object + 0x58, 210000); put<double>(clock_object + 0x88, 1234.5);
        put<std::int64_t>(clock_object + 0x70, 123456789);
        put<float>(scene + 0x178, 1.f); put<float>(scene + 0x188, 1.f); put<float>(manager + 0x16C, 1.f);
        put<float>(::base + 0xF45FDE0, 28); put<float>(::base + 0xF45FDE4, 1);
        put<float>(::base + 0xF45FDE8, 1.5f); put<float>(::base + 0xF45FDEC, -30); put<float>(::base + 0xF45FDF8, 1);
    }
};

void check(bool condition, const char* text) { if (!condition) throw std::runtime_error(text); }
int passed = 0, failed = 0;
void test(const char* name, const std::function<void()>& body) {
    try { body(); ++passed; std::cout << "PASS " << name << '\n'; }
    catch (const std::exception& e) { ++failed; std::cerr << "FAIL " << name << ": " << e.what() << '\n'; }
}
void rejects(const char* name, ErrorCode expected, const std::function<void(Fixture&)>& alter) {
    test(name, [&] {
        Fixture f; alter(f);
        try { rhythia::Client(f).snapshot(); }
        catch (const rhythia::Error& e) { check(e.code() == expected, e.what()); return; }
        throw std::runtime_error("Expected rejection");
    });
}
}

int main() {
    test("reads complete paused chart", [] {
        Fixture f; const auto s = rhythia::Client(f).snapshot();
        check(s.notes.size() == 4 && s.notes[3].time_ms == 300 && s.notes[3].y == 1, "Notes differ");
        check(s.world_positions[0].x == -1 && s.world_positions[3].y == 0, "Positions differ");
        check(s.title == u"A\u2606B" && s.list_version == 9 && s.paused, "Map metadata differs");
        check(s.timing.global_offset == -10 && s.timing.song_offset == 20 && s.timing.map_offset == 30, "Offsets differ");
        check(s.cursor.position.x == 0.25f && s.cursor.position.y == -0.5f && s.cursor.mode == 1, "Cursor differs");
        check(s.clock.position == 1234.5 && s.clock.anchor == 123456789 && s.correction.factor == 1.5f, "Raw fields differ");
    });
    test("reads chart across bounded chunks", [] {
        Fixture f; f.chart(10000); const auto s = rhythia::Client(f).snapshot();
        check(s.notes.size() == 10000 && s.notes.back().time_ms == 999900, "Chunked read incomplete");
    });
    test("empty chart is valid", [] { Fixture f; f.chart(0); check(rhythia::Client(f).snapshot().notes.empty(), "Expected empty"); });
    test("UTF-16 surrogate pair", [] {
        Fixture f; f.put<char16_t>(title + 12, 0xD83D); f.put<char16_t>(title + 14, 0xDE00);
        check(rhythia::Client(f).snapshot().title.size() == 3, "Pair lost");
    });
    rejects("wrong executable hash", ErrorCode::wrong_build, [](auto& f) { f.hash[0] = '0'; });
    rejects("wrong architecture", ErrorCode::wrong_build, [](auto& f) { f.template put<std::uint16_t>(base + 0x84, 0x14C); });
    rejects("PE header outside bounded range", ErrorCode::wrong_build, [](auto& f) { f.template put<std::uint32_t>(base + 0x3C, 0xFFFFFFF0); });
    rejects("wrong mapped signature", ErrorCode::wrong_build, [](auto& f) { f.template put<std::uint8_t>(base + 0x4EBD70, 0); });
    rejects("menu scene", ErrorCode::unavailable, [](auto& f) { f.ptr(scene, base + 0x1234); });
    rejects("null root", ErrorCode::unavailable, [](auto& f) { f.ptr(base + 0xFB3AC50, 0); });
    rejects("pointer outside user space", ErrorCode::invalid_pointer, [](auto& f) { f.ptr(scene + 0x28, 0xFFFFFFFFFFFFFFF8); });
    rejects("unaligned pointer", ErrorCode::invalid_pointer, [](auto& f) { f.ptr(scene + 0x28, map + 1); });
    rejects("unmapped pointer", ErrorCode::read_failed, [](auto& f) { f.ptr(scene + 0x28, 0x700000000); });
    rejects("not paused", ErrorCode::not_paused, [](auto& f) { f.template put<std::uint8_t>(pause + 0x60, 0); });
    rejects("negative count", ErrorCode::invalid_data, [](auto& f) { f.template put<std::int32_t>(list + 16, -1); });
    rejects("oversized capacity", ErrorCode::invalid_data, [](auto& f) { f.template put<std::int32_t>(notes + 8, 2000001); });
    rejects("count larger than capacity", ErrorCode::invalid_data, [](auto& f) { f.template put<std::int32_t>(notes + 8, 1); });
    rejects("position count mismatch", ErrorCode::invalid_data, [](auto& f) { f.template put<std::int32_t>(positions + 8, 3); });
    rejects("short array read", ErrorCode::read_failed, [](auto& f) { f.blocks[notes].resize(24); });
    rejects("unsorted notes", ErrorCode::invalid_data, [](auto& f) { f.template put<std::int32_t>(notes + 16 + 24, 50); });
    rejects("negative note time", ErrorCode::invalid_data, [](auto& f) { f.template put<std::int32_t>(notes + 16, -1); });
    rejects("NaN coordinate", ErrorCode::invalid_data, [](auto& f) { f.template put<float>(notes + 20, std::numeric_limits<float>::quiet_NaN()); });
    rejects("infinite clock", ErrorCode::invalid_data, [](auto& f) { f.template put<double>(clock_object + 0x88, std::numeric_limits<double>::infinity()); });
    rejects("invalid boolean", ErrorCode::invalid_data, [](auto& f) { f.template put<std::uint8_t>(cursor + 0x54, 2); });
    rejects("invalid cursor scale", ErrorCode::invalid_data, [](auto& f) { f.template put<float>(cursor + 0x38, -1); });
    rejects("oversized title", ErrorCode::invalid_data, [](auto& f) { f.template put<std::int32_t>(title + 8, 2049); });
    rejects("broken UTF-16", ErrorCode::invalid_data, [](auto& f) { f.template put<char16_t>(title + 16, 0xD800); });
    rejects("list version changes during read", ErrorCode::changed_during_read, [](auto& f) {
        f.on_read = [&](Address address) { if (address == notes + 16) f.template put<std::int32_t>(list + 20, 10); };
    });
    rejects("scene changes during read", ErrorCode::changed_during_read, [](auto& f) {
        f.on_read = [&](Address address) { if (address == notes + 16) f.ptr(app + 24, scene + 4096); };
    });
    rejects("unpause during read", ErrorCode::changed_during_read, [](auto& f) {
        f.on_read = [&](Address address) { if (address == notes + 16) f.template put<std::uint8_t>(pause + 0x60, 0); };
    });
    rejects("array replaced without version change", ErrorCode::changed_during_read, [](auto& f) {
        f.on_read = [&](Address address) { if (address == notes + 16) f.ptr(list + 8, notes + 4096); };
    });
    std::cout << passed << " passed, " << failed << " failed\n";
    return failed ? 1 : 0;
}
