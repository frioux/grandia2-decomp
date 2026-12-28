#include "common.h"
#include "field_debug.h"

extern s32 gDebugScenarioCursor;
extern s32 gDebugScenarioPage;
extern s32 D_00236B38;
extern char D_0023DB30[]; /* the cursor mark */

void DebugScenarioSelect(void) {
    if (gFieldPad->held & 0x200) {
        if (gFieldPad->pressed & 0x10) {
            gDebugScenarioCursor -= 1;
        }
        if (gFieldPad->pressed & 0x20) {
            gDebugScenarioCursor += 1;
        }
        if (gDebugScenarioCursor >= 5) {
            gDebugScenarioCursor = 0;
        }
        if (gDebugScenarioCursor < 0) {
            gDebugScenarioCursor = 4;
        }
        if (gFieldPad->pressed & 0x10000) {
            D_00236B38 = 0;
            gDebugScenarioPage = gDebugScenarioCursor + 1;
        }
    }
    DebugPuts((gDebugScenarioCursor + 5) | 0x20000, D_0023DB30);
    DebugPuts(0x30005, STR_0023DB38);
    DebugPuts(0x30006, STR_0023DB48);
    DebugPuts(0x30007, STR_0023DB58);
    DebugPuts(0x30008, STR_0023DB68);
    DebugPuts(0x30009, STR_0023DB80);
}

typedef struct {
    u8 pad0[0x1C];
    s16 leftX;
    s16 leftY;
    s16 rightX;
    s16 rightY;
} Sticks;

extern u16 D_00236B24;
extern s8 D_00236B26;
extern s32 D_00236B38;
extern s8 D_00236B3C;
extern u16 D_00236CC0;
extern u16 D_0023728C;
extern u16 D_0023728E;
extern s32 gDebugScenarioPage;


s32 ScriptVarRead(s32 width, s32 var);
void ScriptVarWrite(s32 width, s32 var, s32 value);
void MsgClose(void);
s32 MsgRequest(u16 id, u8 box);
void func_0019EAD8(s32 a);

#define debugColour (*(void (**)(u32))0x10081C)

void func_00184320(void) {
    s32 value = ScriptVarRead(1, 8);
    s32 step;

    DebugPrintf(0x10003, STR_0023DB98);
    if (gFieldPad->held & 0x200) {
        if (gFieldPad->pressed & 0x80) {
            D_00236B26--;
        }
        if (gFieldPad->pressed & 0x40) {
            D_00236B26++;
        }
        if (D_00236B38 == 1) {
            if (D_00236B26 < 0) {
                D_00236B26 = 0;
            }
            if (D_00236B26 >= 5) {
                D_00236B26 = 4;
            }
        } else {
            if (D_00236B26 < 0) {
                D_00236B26 = 0;
            }
            if (D_00236B26 >= 4) {
                D_00236B26 = 3;
            }
        }
        if (gFieldPad->pressed & 2) {
            gFieldPad->pressed &= ~2;
            D_00236B38++;
        }
        if (D_00236B38 < 0) {
            D_00236B38 = 3;
        }
        if (D_00236B38 >= 4) {
            D_00236B38 = 0;
        }
        if (D_00236B38 == 0) {
            if (gFieldPad->pressed & 0x20) {
                D_00236B24 -= 1 << (D_00236B26 * 4);
            }
            if (gFieldPad->pressed & 0x10) {
                D_00236B24 += 1 << (D_00236B26 * 4);
            }
        } else if (D_00236B38 == 3) {
            if (gFieldPad->pressed & 0x20) {
                D_0023728C -= 1 << (D_00236B26 * 4);
            }
            if (gFieldPad->pressed & 0x10) {
                D_0023728C += 1 << (D_00236B26 * 4);
            }
        } else if (D_00236B38 == 2) {
            if (gFieldPad->pressed & 0x20) {
                D_0023728E -= 1 << (D_00236B26 * 4);
            }
            if (gFieldPad->pressed & 0x10) {
                D_0023728E += 1 << (D_00236B26 * 4);
            }
        } else if (D_00236B38 == 1) {
            switch (D_00236B26) {
            case 0:
                step = 1;
                break;
            case 1:
                step = 10;
                break;
            case 2:
                step = 100;
                break;
            case 3:
                step = 1000;
                break;
            case 4:
                step = 10000;
                break;
            }
            if (gFieldPad->pressed & 0x20) {
                value -= step;
            }
            if (gFieldPad->pressed & 0x10) {
                value += step;
            }
        }
        if (gFieldPad->pressed & 0x10000) {
            if (D_00236B24 == 0xFFFF) {
                MsgClose();
            } else if (MsgRequest(D_00236B24, 0) == 0) {
                D_00236B3C = 2;
                func_0019EAD8(1);
            } else {
                D_00236B3C = 1;
            }
        }
        if (gFieldPad->pressed & 0x20000) {
            gDebugScenarioPage = 0;
        }
    }
    ScriptVarWrite(1, 8, value);
    DebugPrintf(0x10005, STR_0023DBA8, ((Sticks *)gFieldPad)->leftX, ((Sticks *)gFieldPad)->leftY);
    DebugPrintf(0x10006, STR_0023DBC0, ((Sticks *)gFieldPad)->rightX, ((Sticks *)gFieldPad)->rightY);
    DebugPrintf(0x10007, STR_0023DBD8, gFieldPad->held);
    DebugPrintf(0x10008, STR_0023DBE8, gFieldPad->pressed);
    DebugPrintf(0x10009, STR_0023DBF8, D_0023728C);
    DebugPrintf(0x1000A, STR_0023DC08, D_0023728E);
    DebugPrintf(0x1000B, STR_0023DC18, value);
    DebugPrintf(0x1000C, STR_0023DC28, D_00236B24);
    debugColour(0xFFC0C000);
    DebugPrintf(((0xF - D_00236B26) << 16) | (0xD - D_00236B38), STR_0023DC38);
    debugColour(0xFFC0C000);
    switch (D_00236B3C) {
    case 0:
        DebugPuts(0x1000D, STR_0023DC40);
        break;
    case 1:
        DebugPuts(0x1000D, STR_0023DC48);
        break;
    case 2:
        DebugPuts(0x1000D, STR_0023DC58);
        if (D_00236CC0 == 0xFFFF) {
            D_00236B3C = 3;
        }
        break;
    case 3:
        DebugPuts(0x1000D, STR_0023DC60);
        break;
    default:
        if (D_00236CC0 == 0xFFFF) {
            D_00236B3C = 3;
        }
        break;
    }
    debugColour(0xFFC0C0C0);
}
