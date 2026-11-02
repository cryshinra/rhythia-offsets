Rhythia direct autoplay - source example

Windows x64 / Steam build 26184811 / C++20

Install Visual Studio 2022 Build Tools with "Desktop development with C++"
and Windows SDK. Extract all files, then run build-autoplay.cmd.
No CMake, package manager or external libraries are required.

Open a local map in Relative cursor mode. Run build\Autoplay.exe.
Focus the game and press F8 to enable. F8 disables; F10 exits.
Input starts disabled and stops during pause, focus loss or unavailable data.
Spin mode is unsupported. Do not move the mouse while playback is enabled.

build\Autoplay.exe --inspect reads the map, timer and cursor without input.
build\Autoplay.exe --self-test checks interpolation without accessing the game.

This file contains its own reader, build profile, offsets and entry point.
It reuses the memory layout and clock calculations from the existing client,
with direct linear movement and ordinary relative SendInput. No humanization.
It does not inject code or write game memory. A different build is rejected.

Validation (2026-11-02): MSVC x64 /W4 /WX build and 11 interpolation checks pass.
A 12-second local input test recorded 5,105 samples with no timer reversals or
input errors. All 241 nearest-to-note cursor samples were within the read hit
radius (maximum distance 0.061 game units). This measures captured coordinates,
not the game's score, and is not a full-map or every-map accuracy guarantee.

Two audio layouts are supported: a direct float position and a separate clock.
The reader matches the native getter at RVA 0x4E34E0 and applies the timing
offset used by the chart-time function at RVA 0x4E5C60. Movement uses a high-
resolution waitable timer and one measured clock step of input lead.

Spin mode and replay playback are unsupported. Simultaneous notes at different
positions cannot all be hit by a single center-following cursor. Build and type
checks remain enabled. There is no stealth, bypass or humanization feature.

License: MIT. Keep Autoplay-LICENSE.txt with copies of this source.
