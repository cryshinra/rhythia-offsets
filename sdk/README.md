# Rhythia SDK

A C++17 library for inspecting a paused local Rhythia map on Windows x64. Powered by cryshinra.

Targets Steam build **26184811** only. EXE SHA-256:

```text
6dff318cd3afd3ccfcaf659f1c142e3182fab5ad72d38ed152333a3a6621ac6a
```

## Build and run

Install [Visual Studio 2022 Build Tools](https://visualstudio.microsoft.com/downloads/) with **Desktop development with C++**, a Windows SDK, and [CMake 3.20+](https://cmake.org/download/) available in PATH. The CMake component bundled with Visual Studio also works from its developer terminal.

Run `build.cmd` from a terminal. It builds the library, example and tests, then runs the tests. No package downloads or third-party C++ dependencies are needed.

Open a local map and pause it. In PowerShell, from this SDK folder:

```powershell
Get-Process rhythia | Select-Object Id
.\build\Release\rhythia_snapshot.exe <PID> --notes |
    Out-File -Encoding utf8 snapshot.json
```

Replace `<PID>` with the displayed process ID. Omit `--notes` for a compact summary. Standard output contains JSON only; errors go to standard error. Exit codes: `0` success, `2` usage error, `3` SDK error, `4` other failure. Do not consume the output if the exit code is nonzero.

## Integrate

```cmake
add_subdirectory(path/to/sdk rhythia_sdk_build)
target_link_libraries(your_tool PRIVATE rhythia::sdk)
```

```cpp
#include <rhythia/WindowsProcess.hpp>

rhythia::WindowsProcess process(pid);
rhythia::Client client(process);
try {
    const auto sample = client.snapshot();
    for (const auto& note : sample.notes) {
        // note.time_ms, note.x, note.y
    }
} catch (const rhythia::Error& error) {
    // Discard the sample. Log error.what() and error.code().
}
```

Construction can also throw: catch errors around the whole attachment lifecycle in an application. The example executable demonstrates this. Keep `WindowsProcess` alive for at least as long as `Client`.

## Data

| Member | Meaning and limits |
| --- | --- |
| `title` | UTF-16 map title, bounded to 2,048 code units |
| `notes` | Ordered note timestamps in milliseconds and map coordinates; simultaneous notes are allowed |
| `world_positions` | Manager positions aligned by index with `notes` |
| `cursor` | Position, sensitivity, bounds scale, numeric mode and inversion flag |
| `clock` | Raw recovered clock fields; no extrapolated chart time |
| `timing` | Global, map and song offsets plus numeric timing mode |
| `speed`, `speed_scale`, `scale_speed` | Raw scene speed-related fields |
| `hit_radius`, `spin_modifier`, `replay` | Recovered gameplay fields |
| `correction` | Raw constants from the supported image; no asserted conversion formula |

The layout is partial. Field names are analyst labels, not recovered original class names. In particular, clock rates, anchors, caps and correction constants have not been behaviorally validated across playback, seeking or rate changes. Do not derive a game clock or screen-space transform from their names alone. This release deliberately requires a paused map.

## Checks and consistency

The Windows backend checks the main module name, image size and complete on-disk executable SHA-256. The client also checks mapped PE headers and two routine signatures. It validates recovered type identities, bounded counts, sorted timestamps, finite coordinates, UTF-16 and Boolean fields. Object links, list version, counts and pause state are checked again before returning. Maximum chart capacity is 2,000,000 notes; reads are split into 16 KiB chunks.

Reads are not atomic. Pointer reuse and in-place changes that do not update a checked version can evade these consistency checks. They are data-integrity checks, not proof that all process memory is unchanged. Menu scenes, unsupported builds, resumed playback and failed reads produce exceptions rather than guessed data. A custom `Memory` provider must supply an honest executable identity and either fill each requested buffer completely or throw.

Only `PROCESS_VM_READ | PROCESS_QUERY_INFORMATION` is requested. There are no writes, hooks, injections, input events or network requests in the SDK. It does not provide authentication, score submission, server code or anti-cheat internals. It is independent of Capo Games; read-only access does not imply official approval or an exemption from game rules.

## Verification

Tested on 2026-10-30 with MSVC 19.44, Windows x64, Release configuration:

- 31 fixture cases passed, including malformed data, short reads, chunked reads, wrong builds and object changes during a read.
- The example read all 322 notes from one paused map in the exact supported game build, including all paired world positions and scalar fields.
- The bundled `Offsets.hpp` is byte-identical to the site's current header.

This is not a cross-map, online or running-game compatibility claim. Reproduce the fixture checks with `ctest --test-dir build -C Release --output-on-failure`. Runtime JSON is stored locally only and is not included in the source download.

See [the public rules report](docs/server-and-rules.md) for sourced enforcement information and the limits of what client analysis establishes.

## Source archive

Run `powershell -NoProfile -ExecutionPolicy Bypass -File package.ps1` to create `../public/downloads/RhythiaSDK.zip`. The archive includes source, tests and documentation only. Build outputs, snapshots and game files are excluded.
