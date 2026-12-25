#include "common.h"
#include "field_debug.h"

typedef struct {
    u32 playFrames;
    u32 unk4;
    u32 unk8;
    u32 unkC;
    u32 unk10;
    u32 unk14;
    u32 unk18;
    u32 unk1C;
    u8 pad20[3];
    s8 unk23;
} SaveStatus;

typedef struct {
    s32 line;
    s32 column;
} Cursor;

extern SaveStatus *D_0023A358;
extern Cursor D_00246608;
extern char D_0023E0D8[]; /* cursor mark */
extern s32 func_001BEDE0(void); /* seconds since the save was loaded */

/* prints the save data's counters and play time, with the edit cursor */
void func_00186C88(void) {
    SaveStatus *status = D_0023A358;
    u32 seconds;

    seconds = status->playFrames + func_001BEDE0() * 30;
    if (seconds > 0x66FF2E2) {
        seconds = 0x66FF2E2;
    }
    seconds /= 30;
    DebugPrintf(0x20013, STR_0023DFF8, status->unk4);
    DebugPrintf(0x20014, STR_0023E010, status->unk8);
    DebugPrintf(0x20015, STR_0023E028, status->unkC);
    DebugPrintf(0x20016, STR_0023E040, status->unk23);
    DebugPrintf(0x20017, STR_0023E058, status->unk10);
    DebugPrintf(0x20018, STR_0023E070, status->unk14);
    DebugPrintf(0x20019, STR_0023E088, status->unk18);
    DebugPrintf(0x2001A, STR_0023E0A0, status->unk1C);
    DebugPrintf(0x2001B, STR_0023E0B8, seconds / 3600, seconds / 60 % 60, seconds % 60);
    DebugColor(0xFFC0C000);
    if (D_00246608.line != 8) {
        DebugPuts((((D_00246608.column + 0x10) << 16) | (D_00246608.line + 0x13)) + 1, D_0023E0D8);
    } else if (D_00246608.column < 3) {
        DebugPuts((((D_00246608.column + 0x10) << 16) | 0x1B) + 1, D_0023E0D8);
    } else if (D_00246608.column < 5) {
        DebugPuts((((D_00246608.column + 0x11) << 16) | 0x1B) + 1, D_0023E0D8);
    } else if (D_00246608.column < 7) {
        DebugPuts((((D_00246608.column + 0x12) << 16) | 0x1B) + 1, D_0023E0D8);
    }
    DebugColor(0xFFC0C0C0);
}
