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
namespace Rhythia {
public static class RvaOffsets {
    public const ulong Root = 0xFB3AC50;
    public const ulong AppType = 0xEC56128;
    public const ulong SceneType = 0xEC69550;
    public const ulong MapType = 0xEC73CB8;
    public const ulong ManagerType = 0xEC698C0;
    public const ulong CursorType = 0xEC692B0;
    public const ulong AudioType = 0xEC7DCE0;
    public const ulong ClockType = 0xEC7D720;
    public const ulong PauseType = 0xEC69500;
    public const ulong NotesType = 0xF3EDE88;
    public const ulong PositionsType = 0xF3FE038;
    public const ulong StringType = 0xECB4710;
    public const ulong SignatureRva = 0x4EBD70;
    public const ulong Signature2Rva = 0x4EB130;
}
public static class RootOffsets {
    public const ulong App = 0x8;
}
public static class AppOffsets {
    public const ulong Scene = 0x18;
}
public static class SceneOffsets {
    public const ulong Cursor = 0xE0;
    public const ulong Map = 0x28;
    public const ulong PauseOverlay = 0x78;
    public const ulong Audio = 0xB0;
    public const ulong SettingsOwner = 0x108;
    public const ulong Manager = 0x80;
    public const ulong Speed = 0x178;
    public const ulong SpeedScale = 0x188;
    public const ulong ScaleSpeed = 0x1B1;
    public const ulong Replay = 0x1AF;
}
public static class PauseOffsets {
    public const ulong Active = 0x60;
}
public static class AudioOffsets {
    public const ulong Clock = 0x10;
}
public static class ClockOffsets {
    public const ulong SnapshotSize = 0xD8;
    public const ulong Duration = 0x58;
    public const ulong Origin = 0x90;
    public const ulong Position = 0x88;
    public const ulong Rate = 0x68;
    public const ulong RunningRate = 0x60;
    public const ulong Cap = 0xA8;
    public const ulong Anchor = 0x70;
    public const ulong InterpolationBlocked = 0xCC;
    public const ulong InterpolationEnabled = 0xCF;
}
public static class SettingsOffsets {
    public const ulong Settings = 0x10;
    public const ulong GlobalOffset = 0x598;
    public const ulong Value = 0x10;
}
public static class MapOffsets {
    public const ulong Title = 0x28;
    public const ulong Notes = 0x40;
    public const ulong SongOffset = 0xA0;
    public const ulong TimingMode = 0xAC;
    public const ulong Offset = 0xB8;
}
public static class ManagerOffsets {
    public const ulong Positions = 0xF0;
    public const ulong HitRadius = 0x16C;
    public const ulong SpinModifier = 0x17D;
}
public static class ListOffsets {
    public const ulong Array = 0x8;
    public const ulong Count = 0x10;
    public const ulong Version = 0x14;
}
public static class ArrayOffsets {
    public const ulong Length = 0x8;
    public const ulong Data = 0x10;
}
public static class StringOffsets {
    public const ulong Length = 0x8;
    public const ulong Data = 0xC;
}
public static class CursorOffsets {
    public const ulong SnapshotSize = 0xA0;
    public const ulong Sensitivity = 0x44;
    public const ulong BoundsScale = 0x38;
    public const ulong Mode = 0x28;
    public const ulong Inverted = 0x54;
    public const ulong X = 0x98;
    public const ulong Y = 0x9C;
}
public static class CorrectionRvaOffsets {
    public const ulong Fallback = 0xF45FDF8;
    public const ulong Constant = 0xF45FDE0;
    public const ulong Origin = 0xF45FDE4;
    public const ulong Factor = 0xF45FDE8;
    public const ulong Unit = 0xF45FDEC;
}
public static class NoteOffsets {
    public const ulong Time = 0x0;
    public const ulong X = 0x4;
    public const ulong Y = 0x8;
    public const ulong Stride = 0xC;
}
public static class WorldPositionOffsets {
    public const ulong X = 0x0;
    public const ulong Y = 0x4;
    public const ulong Stride = 0x8;
}
public static class FunctionRvaOffsets {
    public const ulong Sub_4DC060 = 0x4DC060;
    public const ulong Sub_4DDCE0 = 0x4DDCE0;
    public const ulong Sub_4DDD60 = 0x4DDD60;
    public const ulong Sub_4DF440 = 0x4DF440;
    public const ulong Sub_4DFD10 = 0x4DFD10;
    public const ulong Sub_4E05A0 = 0x4E05A0;
    public const ulong Sub_4E10C0 = 0x4E10C0;
    public const ulong Sub_4E1A10 = 0x4E1A10;
    public const ulong Sub_4E1DB0 = 0x4E1DB0;
    public const ulong Sub_4E2270 = 0x4E2270;
    public const ulong Sub_4E34E0 = 0x4E34E0;
    public const ulong Sub_4E5320 = 0x4E5320;
    public const ulong Sub_4E8440 = 0x4E8440;
    public const ulong GameplayUpdate = 0x4EB130;
    public const ulong Sub_4EBBE0 = 0x4EBBE0;
    public const ulong ChartTime = 0x4EBD70;
    public const ulong Sub_4EBE20 = 0x4EBE20;
    public const ulong Sub_4ECA50 = 0x4ECA50;
    public const ulong Sub_4ED290 = 0x4ED290;
    public const ulong Sub_4F09C0 = 0x4F09C0;
    public const ulong Sub_4F0EB0 = 0x4F0EB0;
    public const ulong Sub_4F2500 = 0x4F2500;
    public const ulong Sub_59DC00 = 0x59DC00;
    public const ulong Sub_5B8CB0 = 0x5B8CB0;
    public const ulong Sub_5EB200 = 0x5EB200;
    public const ulong Sub_5EB3C0 = 0x5EB3C0;
    public const ulong Sub_74BC70 = 0x74BC70;
    public const ulong Sub_74C2E0 = 0x74C2E0;
    public const ulong Sub_74C750 = 0x74C750;
}
}
