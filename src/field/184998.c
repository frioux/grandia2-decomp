#include "common.h"
#include "field_debug.h"

extern s32 ScriptVarRead(s32, s32);
extern void ScriptVarWrite(s32, s32, s32);
extern s32 gDebugScenarioPage;
extern s32 D_00236B38;
extern u16 D_00236CC0;
extern u16 D_00236E12;
extern u8 *D_00236E24;
extern u8 *D_00236E48;
extern u8 D_0023729C;
typedef struct {
    u8 pad0[0x669];
    s8 unk669;
} SaveData;

extern SaveData *D_0023A358;
extern char D_0023DB30[]; /* the cursor mark */

void func_00184998(void) {
    DebugPrintf(0x10003, STR_0023DC88);
    if (gFieldPad->held & 0x200) {
        if (gFieldPad->pressed & 0x10) {
            D_00236B38 -= 1;
        }
        if (gFieldPad->pressed & 0x20) {
            D_00236B38 += 1;
        }
        if (D_00236B38 >= 5) {
            D_00236B38 = 0;
        }
        if (D_00236B38 < 0) {
            D_00236B38 = 3;
        }
        if (D_00236B38 == 3) {
            u16 value = ScriptVarRead(1, 0x102) & 0xF;

            if (gFieldPad->pressed & 0x40) {
                value -= 1;
            }
            if (gFieldPad->pressed & 0x80) {
                value += 1;
            }
            ScriptVarWrite(1, 0x102, value);
        }
        if (gFieldPad->pressed & 0x20000) {
            gDebugScenarioPage = 0;
        }
    }
    DebugPrintf(0x20005, STR_0023DC98, D_00236CC0);
    DebugPrintf(0x20006, STR_0023DCB8, (u16)*D_00236E24);
    DebugPrintf(0x20007, STR_0023DCD8, (u16)*D_00236E48);
    DebugPrintf(0x20008, STR_0023DCF0, (u16)D_0023729C);
    DebugPrintf(0x20009, STR_0023DD08, ScriptVarRead(1, 0x102) & 0xF);
    DebugPrintf(0x2000A, STR_0023DD20, D_0023A358->unk669);
    DebugPrintf(0x2000B, STR_0023DD38, (u16)(D_00236E12 >> 13));
    DebugPrintf(0x2000C, STR_0023DD50, (u16)((D_00236E12 & 0x1F00) >> 8));
    DebugColor(0xFFC0C000);
    DebugPrintf((D_00236B38 + 5) | 0x10000, D_0023DB30);
    DebugColor(0xFFC0C0C0);
}
