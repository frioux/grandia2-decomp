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

extern SaveStatus *gSaveData;
extern Cursor gDebugCursor;
extern char D_0023E0D8[]; /* cursor mark */
extern s32 PlayTimeSessionSeconds(void); /* seconds since the save was loaded */

/* prints the save data's counters and play time, with the edit cursor */
void DebugSaveTotalsDraw(void) {
    SaveStatus *status = gSaveData;
    u32 seconds;

    seconds = status->playFrames + PlayTimeSessionSeconds() * 30;
    if (seconds > 0x66FF2E2) {
        seconds = 0x66FF2E2;
    }
    seconds /= 30;
    njPrint(0x20013, STR_0023DFF8, status->unk4);
    njPrint(0x20014, STR_0023E010, status->unk8);
    njPrint(0x20015, STR_0023E028, status->unkC);
    njPrint(0x20016, STR_0023E040, status->unk23);
    njPrint(0x20017, STR_0023E058, status->unk10);
    njPrint(0x20018, STR_0023E070, status->unk14);
    njPrint(0x20019, STR_0023E088, status->unk18);
    njPrint(0x2001A, STR_0023E0A0, status->unk1C);
    njPrint(0x2001B, STR_0023E0B8, seconds / 3600, seconds / 60 % 60, seconds % 60);
    njPrintColor(0xFFC0C000);
    if (gDebugCursor.line != 8) {
        njPrintC((((gDebugCursor.column + 0x10) << 16) | (gDebugCursor.line + 0x13)) + 1, D_0023E0D8);
    } else if (gDebugCursor.column < 3) {
        njPrintC((((gDebugCursor.column + 0x10) << 16) | 0x1B) + 1, D_0023E0D8);
    } else if (gDebugCursor.column < 5) {
        njPrintC((((gDebugCursor.column + 0x11) << 16) | 0x1B) + 1, D_0023E0D8);
    } else if (gDebugCursor.column < 7) {
        njPrintC((((gDebugCursor.column + 0x12) << 16) | 0x1B) + 1, D_0023E0D8);
    }
    njPrintColor(0xFFC0C0C0);
}
