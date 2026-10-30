#pragma once
/* ============================================================
   Rhythia offsets | powered by cryshinra
   Steam build    : 26184811 (x64)
   Game version   : 1.0.0+91680f837bcdbca7b19a82efb52c4cee46df49d2
   Dumped with    : pefile / Capstone; REA 6.7.0 audit (partial)
   Dumped at      : 2026-10-30 00:34:02 UTC
   Named entries  : 104
   SHA-256        : 6dff318cd3afd3ccfcaf659f1c142e3182fab5ad72d38ed152333a3a6621ac6a
   Coverage       : curated layout; not all game fields
   REA metadata   : partial; RTR 16.0 is detected but this parser supports only the .NET 8 RTR 9.1 method-table layout.
   Validation     : 71 entries observed on a paused map
   Address = module base + RVA. Field = object + offset.
   Sub_* labels are unnamed native routines.
   ============================================================ */
#include <cstdint>

namespace Rhythia {
namespace Rva {
    inline constexpr std::uintptr_t Root = 0xFB3AC50;
    inline constexpr std::uintptr_t AppType = 0xEC56128;
    inline constexpr std::uintptr_t SceneType = 0xEC69550;
    inline constexpr std::uintptr_t MapType = 0xEC73CB8;
    inline constexpr std::uintptr_t ManagerType = 0xEC698C0;
    inline constexpr std::uintptr_t CursorType = 0xEC692B0;
    inline constexpr std::uintptr_t AudioType = 0xEC7DCE0;
    inline constexpr std::uintptr_t ClockType = 0xEC7D720;
    inline constexpr std::uintptr_t PauseType = 0xEC69500;
    inline constexpr std::uintptr_t NotesType = 0xF3EDE88;
    inline constexpr std::uintptr_t PositionsType = 0xF3FE038;
    inline constexpr std::uintptr_t StringType = 0xECB4710;
    inline constexpr std::uintptr_t SignatureRva = 0x4EBD70;
    inline constexpr std::uintptr_t Signature2Rva = 0x4EB130;
}
namespace Root {
    inline constexpr std::uintptr_t App = 0x8;
}
namespace App {
    inline constexpr std::uintptr_t Scene = 0x18;
}
namespace Scene {
    inline constexpr std::uintptr_t Cursor = 0xE0;
    inline constexpr std::uintptr_t Map = 0x28;
    inline constexpr std::uintptr_t PauseOverlay = 0x78;
    inline constexpr std::uintptr_t Audio = 0xB0;
    inline constexpr std::uintptr_t SettingsOwner = 0x108;
    inline constexpr std::uintptr_t Manager = 0x80;
    inline constexpr std::uintptr_t Speed = 0x178;
    inline constexpr std::uintptr_t SpeedScale = 0x188;
    inline constexpr std::uintptr_t ScaleSpeed = 0x1B1;
    inline constexpr std::uintptr_t Replay = 0x1AF;
}
namespace Pause {
    inline constexpr std::uintptr_t Active = 0x60;
}
namespace Audio {
    inline constexpr std::uintptr_t Clock = 0x10;
}
namespace Clock {
    inline constexpr std::uintptr_t SnapshotSize = 0xD8;
    inline constexpr std::uintptr_t Duration = 0x58;
    inline constexpr std::uintptr_t Origin = 0x90;
    inline constexpr std::uintptr_t Position = 0x88;
    inline constexpr std::uintptr_t Rate = 0x68;
    inline constexpr std::uintptr_t RunningRate = 0x60;
    inline constexpr std::uintptr_t Cap = 0xA8;
    inline constexpr std::uintptr_t Anchor = 0x70;
    inline constexpr std::uintptr_t InterpolationBlocked = 0xCC;
    inline constexpr std::uintptr_t InterpolationEnabled = 0xCF;
}
namespace Settings {
    inline constexpr std::uintptr_t Settings = 0x10;
    inline constexpr std::uintptr_t GlobalOffset = 0x598;
    inline constexpr std::uintptr_t Value = 0x10;
}
namespace Map {
    inline constexpr std::uintptr_t Title = 0x28;
    inline constexpr std::uintptr_t Notes = 0x40;
    inline constexpr std::uintptr_t SongOffset = 0xA0;
    inline constexpr std::uintptr_t TimingMode = 0xAC;
    inline constexpr std::uintptr_t Offset = 0xB8;
}
namespace Manager {
    inline constexpr std::uintptr_t Positions = 0xF0;
    inline constexpr std::uintptr_t HitRadius = 0x16C;
    inline constexpr std::uintptr_t SpinModifier = 0x17D;
}
namespace List {
    inline constexpr std::uintptr_t Array = 0x8;
    inline constexpr std::uintptr_t Count = 0x10;
    inline constexpr std::uintptr_t Version = 0x14;
}
namespace Array {
    inline constexpr std::uintptr_t Length = 0x8;
    inline constexpr std::uintptr_t Data = 0x10;
}
namespace String {
    inline constexpr std::uintptr_t Length = 0x8;
    inline constexpr std::uintptr_t Data = 0xC;
}
namespace Cursor {
    inline constexpr std::uintptr_t SnapshotSize = 0xA0;
    inline constexpr std::uintptr_t Sensitivity = 0x44;
    inline constexpr std::uintptr_t BoundsScale = 0x38;
    inline constexpr std::uintptr_t Mode = 0x28;
    inline constexpr std::uintptr_t Inverted = 0x54;
    inline constexpr std::uintptr_t X = 0x98;
    inline constexpr std::uintptr_t Y = 0x9C;
}
namespace CorrectionRva {
    inline constexpr std::uintptr_t Fallback = 0xF45FDF8;
    inline constexpr std::uintptr_t Constant = 0xF45FDE0;
    inline constexpr std::uintptr_t Origin = 0xF45FDE4;
    inline constexpr std::uintptr_t Factor = 0xF45FDE8;
    inline constexpr std::uintptr_t Unit = 0xF45FDEC;
}
namespace Note {
    inline constexpr std::uintptr_t Time = 0x0;
    inline constexpr std::uintptr_t X = 0x4;
    inline constexpr std::uintptr_t Y = 0x8;
    inline constexpr std::uintptr_t Stride = 0xC;
}
namespace WorldPosition {
    inline constexpr std::uintptr_t X = 0x0;
    inline constexpr std::uintptr_t Y = 0x4;
    inline constexpr std::uintptr_t Stride = 0x8;
}
namespace FunctionRva {
    inline constexpr std::uintptr_t Sub_4DC060 = 0x4DC060;
    inline constexpr std::uintptr_t Sub_4DDCE0 = 0x4DDCE0;
    inline constexpr std::uintptr_t Sub_4DDD60 = 0x4DDD60;
    inline constexpr std::uintptr_t Sub_4DF440 = 0x4DF440;
    inline constexpr std::uintptr_t Sub_4DFD10 = 0x4DFD10;
    inline constexpr std::uintptr_t Sub_4E05A0 = 0x4E05A0;
    inline constexpr std::uintptr_t Sub_4E10C0 = 0x4E10C0;
    inline constexpr std::uintptr_t Sub_4E1A10 = 0x4E1A10;
    inline constexpr std::uintptr_t Sub_4E1DB0 = 0x4E1DB0;
    inline constexpr std::uintptr_t Sub_4E2270 = 0x4E2270;
    inline constexpr std::uintptr_t Sub_4E34E0 = 0x4E34E0;
    inline constexpr std::uintptr_t Sub_4E5320 = 0x4E5320;
    inline constexpr std::uintptr_t Sub_4E8440 = 0x4E8440;
    inline constexpr std::uintptr_t GameplayUpdate = 0x4EB130;
    inline constexpr std::uintptr_t Sub_4EBBE0 = 0x4EBBE0;
    inline constexpr std::uintptr_t ChartTime = 0x4EBD70;
    inline constexpr std::uintptr_t Sub_4EBE20 = 0x4EBE20;
    inline constexpr std::uintptr_t Sub_4ECA50 = 0x4ECA50;
    inline constexpr std::uintptr_t Sub_4ED290 = 0x4ED290;
    inline constexpr std::uintptr_t Sub_4F09C0 = 0x4F09C0;
    inline constexpr std::uintptr_t Sub_4F0EB0 = 0x4F0EB0;
    inline constexpr std::uintptr_t Sub_4F2500 = 0x4F2500;
    inline constexpr std::uintptr_t Sub_59DC00 = 0x59DC00;
    inline constexpr std::uintptr_t Sub_5B8CB0 = 0x5B8CB0;
    inline constexpr std::uintptr_t Sub_5EB200 = 0x5EB200;
    inline constexpr std::uintptr_t Sub_5EB3C0 = 0x5EB3C0;
    inline constexpr std::uintptr_t Sub_74BC70 = 0x74BC70;
    inline constexpr std::uintptr_t Sub_74C2E0 = 0x74C2E0;
    inline constexpr std::uintptr_t Sub_74C750 = 0x74C750;
}
}
