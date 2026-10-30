#include "rhythia/WindowsProcess.hpp"
#include <charconv>
#include <iomanip>
#include <iostream>
#include <locale>
#include <string_view>

namespace {
void json_string(std::ostream& out, const std::u16string& value) {
    out << '"';
    for (const auto c : value) {
        if (c == '"' || c == '\\') out << '\\' << static_cast<char>(c);
        else if (c >= 32 && c < 127) out << static_cast<char>(c);
        else out << "\\u" << std::hex << std::setfill('0') << std::setw(4) << static_cast<unsigned>(c) << std::dec;
    }
    out << '"';
}
void write_snapshot(const rhythia::Snapshot& s, bool all_notes) {
    std::cout.imbue(std::locale::classic());
    std::cout << std::setprecision(17) << std::boolalpha;
    std::cout << "{\n  \"steamBuild\":\"" << rhythia::steam_build << "\",\n  \"exeSha256\":\"" << rhythia::exe_sha256
        << "\",\n  \"scope\":\"paused-map sample; not an atomic snapshot or server telemetry\",\n  \"title\":";
    json_string(std::cout, s.title);
    std::cout << ",\n  \"paused\":" << s.paused << ",\n  \"noteCount\":" << s.notes.size()
        << ",\n  \"listVersion\":" << s.list_version
        << ",\n  \"cursor\":{\"x\":" << s.cursor.position.x << ",\"y\":" << s.cursor.position.y
        << ",\"sensitivity\":" << s.cursor.sensitivity << ",\"boundsScale\":" << s.cursor.bounds_scale
        << ",\"mode\":" << s.cursor.mode << ",\"inverted\":" << s.cursor.inverted << "},"
        << "\n  \"clockRaw\":{\"duration\":" << s.clock.duration << ",\"origin\":" << s.clock.origin
        << ",\"position\":" << s.clock.position << ",\"rate\":" << s.clock.rate << ",\"runningRate\":" << s.clock.running_rate
        << ",\"cap\":" << s.clock.cap << ",\"anchor\":" << s.clock.anchor << ",\"interpolationBlocked\":" << s.clock.interpolation_blocked
        << ",\"interpolationEnabled\":" << s.clock.interpolation_enabled << "},"
        << "\n  \"timingRaw\":{\"globalOffset\":" << s.timing.global_offset << ",\"mapOffset\":" << s.timing.map_offset
        << ",\"songOffset\":" << s.timing.song_offset << ",\"mode\":" << s.timing.mode << "},"
        << "\n  \"scene\":{\"speed\":" << s.speed << ",\"speedScale\":" << s.speed_scale << ",\"scaleSpeed\":" << s.scale_speed
        << ",\"replay\":" << s.replay << ",\"hitRadius\":" << s.hit_radius << ",\"spinModifier\":" << s.spin_modifier << "},"
        << "\n  \"correctionRaw\":{\"fallback\":" << s.correction.fallback << ",\"constant\":" << s.correction.constant
        << ",\"origin\":" << s.correction.origin << ",\"factor\":" << s.correction.factor << ",\"unit\":" << s.correction.unit << "}";
    if (all_notes) {
        std::cout << ",\n  \"notes\":[";
        for (std::size_t i = 0; i < s.notes.size(); ++i) {
            const auto& n = s.notes[i]; const auto& p = s.world_positions[i];
            if (i) std::cout << ',';
            std::cout << "\n    {\"timeMs\":" << n.time_ms << ",\"x\":" << n.x << ",\"y\":" << n.y
                << ",\"worldX\":" << p.x << ",\"worldY\":" << p.y << '}';
        }
        std::cout << "\n  ]";
    }
    std::cout << "\n}\n";
}
}

int main(int argc, char** argv) {
    if (argc < 2 || argc > 3 || (argc == 3 && std::string_view(argv[2]) != "--notes")) {
        std::cerr << "Usage: rhythia_snapshot <PID> [--notes]\nPause a local map before running.\n";
        return 2;
    }
    std::uint32_t pid{};
    const std::string_view argument(argv[1]);
    const auto parsed = std::from_chars(argument.data(), argument.data() + argument.size(), pid);
    if (parsed.ec != std::errc{} || parsed.ptr != argument.data() + argument.size() || !pid) {
        std::cerr << "PID must be a positive 32-bit integer.\n"; return 2;
    }
    try {
        rhythia::WindowsProcess process(pid);
        rhythia::Client client(process);
        const auto snapshot = client.snapshot();
        write_snapshot(snapshot, argc == 3);
        if (!std::cout) throw std::runtime_error("Could not write snapshot output");
        return 0;
    } catch (const rhythia::Error& e) {
        std::cerr << "SDK error " << static_cast<int>(e.code()) << ": " << e.what() << '\n';
        return 3;
    } catch (const std::exception& e) {
        std::cerr << e.what() << '\n'; return 4;
    }
}
