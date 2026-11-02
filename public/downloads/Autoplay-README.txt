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

Validation: x64 compilation and interpolation fixtures. Live scoring, input
latency and full-map accuracy have not been validated for this standalone
example. Simultaneous notes at different positions cannot all be hit by a
single center-following cursor. Pauses and seeks restart from the read cursor.

License: MIT. Keep Autoplay-LICENSE.txt with copies of this source.

Current runtime check (2026-11-02): 867 notes and relative cursor read correctly,
but the audio object type differs from the profile. Timer resolution fails and
the example will not move the cursor in this state. It is not a verified
ready-to-play release. The audio chain needs further validation.
