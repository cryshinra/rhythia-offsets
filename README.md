# Rhythia offsets

A small static website for versioned Rhythia address catalogs. Powered by cryshinra.

## Run locally

Install Python 3.10+ and double-click `start.cmd`, then open http://127.0.0.1:4188. No dependencies or build step are required.

## Deploy

Import this private repository into Vercel. Use the **Other** framework preset and the repository root. `vercel.json` serves `public/` without a build or install step. No environment variables are needed.

## Files

- `public/index.html`, `style.css`, `app.js`: responsive interface and searchable file viewer.
- `public/assets/`: avatar, favicon and locally hosted Fredoka fonts.
- `public/downloads/`: C++, C#, JSON and plain-text exports.
- `public/manifest.json`: build identity, coverage and export hashes.
- `sdk/`: C++17 read-only SDK, Windows backend, JSON example and tests. See [build instructions](sdk/README.md) and the [server/rules evidence report](sdk/docs/server-and-rules.md).

Local research, runtime reports and analysis tools stay outside this site's Git history and deployment.

## Coverage

The snapshot targets **Rhythia Steam build 26184811**, Windows x64. It contains **104 named entries**, with **71 observed on one paused local map**. Match the complete EXE SHA-256 before using the data. An RVA is relative to the module base; a field offset is relative to its object pointer.

This is a partial recovered layout, not every game field. `Functions.json` lists all PE exception-directory ranges, including fragments and runtime code. It is not a list of all game methods. `FieldAccesses.json` contains disassembled memory operands, not resolved class fields. `Types.json` contains known analyst-labelled type identities.

Tools: Ghidra 12.1.3 for the native audit, Capstone 5.0.7 for disassembly, and pefile 2024.8.26 for PE tables. The Ghidra audit is incomplete; RTR 16.0 type recovery remains unresolved. Exported metadata records the scope of completed checks.

## Assets

Fredoka is distributed under the included SIL Open Font License. The avatar was supplied by the project owner and edited to remove its background. No game executable or game media is included.

Tool logos identify the tools used; they do not imply endorsement. The Ghidra logo is from the NSA Ghidra repository (Apache 2.0, license included). The Capstone logo is from the official Capstone website. The pefile file pictogram is a local SVG.

## Standalone autoplay example

`public/downloads/Autoplay.cpp` contains the reader, build profile and direct
relative-input loop in one C++20 source. Download `Autoplay-source.zip`, install
Visual Studio Build Tools with Desktop development with C++, then run
`build-autoplay.cmd`. F8 toggles input; F10 exits. Input starts disabled.

Compilation with MSVC x64 `/W4 /WX` and 11 interpolation checks pass. Both direct
and clock-backed audio layouts are handled. A 12-second local test recorded
5,105 samples, no timer reversals or input errors, and 241/241 nearest-to-note
cursor positions inside the hit radius. These are coordinate checks, not game
scoring or a promise of full-map accuracy. See `Autoplay-README.txt`.

English and Russian pages have canonical URLs, reciprocal hreflang links,
Open Graph metadata and a sitemap at `/sitemap.xml`. Submit that URL through
Google Search Console or Yandex Webmaster to request discovery; publication
does not guarantee indexing or ranking.
