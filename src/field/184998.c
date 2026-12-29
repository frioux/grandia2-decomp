#include "common.h"
#include "field_debug.h"

extern s32 ScriptVarRead(s32, s32);
extern void ScriptVarWrite(s32, s32, s32);
extern s32 gDebugScenarioPage;
extern s32 gDebugCursorRow;
extern u16 gMsgState;
extern u16 gMsgActorBank;
extern u8 *gMsgCursor;
extern u8 *gSaveMenuSetPtr;
extern u8 gMenuLoadedSet;
typedef struct {
    u8 pad0[0x669];
    s8 unk669;
} SaveData;

extern SaveData *gSaveData;
extern char gDebugScenarioCursorMark[]; /* the cursor mark */

void DebugMessageStatePage(void) {
    njPrint(0x10003, STR_0023DC88);
    if (gFieldPad->held & PAD_Y) {
        if (gFieldPad->pressed & PAD_UP) {
            gDebugCursorRow -= 1;
        }
        if (gFieldPad->pressed & PAD_DOWN) {
            gDebugCursorRow += 1;
        }
        if (gDebugCursorRow >= 5) {
            gDebugCursorRow = 0;
        }
        if (gDebugCursorRow < 0) {
            gDebugCursorRow = 3;
        }
        if (gDebugCursorRow == 3) {
            u16 value = ScriptVarRead(1, 0x102) & 0xF;

            if (gFieldPad->pressed & PAD_LEFT) {
                value -= 1;
            }
            if (gFieldPad->pressed & PAD_RIGHT) {
                value += 1;
            }
            ScriptVarWrite(1, 0x102, value);
        }
        if (gFieldPad->pressed & PAD_TRIGGER_L) {
            gDebugScenarioPage = 0;
        }
    }
    njPrint(0x20005, STR_0023DC98, gMsgState);
    njPrint(0x20006, STR_0023DCB8, (u16)*gMsgCursor);
    njPrint(0x20007, STR_0023DCD8, (u16)*gSaveMenuSetPtr);
    njPrint(0x20008, STR_0023DCF0, (u16)gMenuLoadedSet);
    njPrint(0x20009, STR_0023DD08, ScriptVarRead(1, 0x102) & 0xF);
    njPrint(0x2000A, STR_0023DD20, gSaveData->unk669);
    njPrint(0x2000B, STR_0023DD38, (u16)(gMsgActorBank >> 13));
    njPrint(0x2000C, STR_0023DD50, (u16)((gMsgActorBank & 0x1F00) >> 8));
    njPrintColor(0xFFC0C000);
    njPrint((gDebugCursorRow + 5) | 0x10000, gDebugScenarioCursorMark);
    njPrintColor(0xFFC0C0C0);
}
