#include "common.h"
#include "field_debug.h"
#include "slots.h"

extern s32 gDebugScenarioCursor;
extern s32 gDebugScenarioPage;
extern s32 gDebugCursorRow;
extern char gDebugScenarioCursorMark[]; /* the cursor mark */

void DebugScenarioSelect(void) {
    if (gFieldPad->held & PAD_Y) {
        if (gFieldPad->pressed & PAD_UP) {
            gDebugScenarioCursor -= 1;
        }
        if (gFieldPad->pressed & PAD_DOWN) {
            gDebugScenarioCursor += 1;
        }
        if (gDebugScenarioCursor >= 5) {
            gDebugScenarioCursor = 0;
        }
        if (gDebugScenarioCursor < 0) {
            gDebugScenarioCursor = 4;
        }
        if (gFieldPad->pressed & PAD_TRIGGER_R) {
            gDebugCursorRow = 0;
            gDebugScenarioPage = gDebugScenarioCursor + 1;
        }
    }
    njPrintC((gDebugScenarioCursor + 5) | 0x20000, gDebugScenarioCursorMark);
    njPrintC(0x30005, STR_0023DB38);
    njPrintC(0x30006, STR_0023DB48);
    njPrintC(0x30007, STR_0023DB58);
    njPrintC(0x30008, STR_0023DB68);
    njPrintC(0x30009, STR_0023DB80);
}

typedef struct {
    u8 pad0[0x1C];
    s16 leftX;
    s16 leftY;
    s16 rightX;
    s16 rightY;
} Sticks;

extern u16 gDebugMessageId;
extern s8 gDebugDigitColumn;
extern s32 gDebugCursorRow;
extern s8 gDebugMessageResult;
extern u16 gMsgState;
extern u16 gFontDrawColor;
extern u16 gTextDrawColor;
extern s32 gDebugScenarioPage;


s32 ScriptVarRead(s32 width, s32 var);
void ScriptVarWrite(s32 width, s32 var, s32 value);
void MsgClose(void);
s32 MsgRequest(u16 id, u8 box);
void TextClear(s32 a);


void DebugMessageTestPage(void) {
    s32 value = ScriptVarRead(1, 8);
    s32 step;

    njPrint(0x10003, STR_0023DB98);
    if (gFieldPad->held & PAD_Y) {
        if (gFieldPad->pressed & PAD_RIGHT) {
            gDebugDigitColumn--;
        }
        if (gFieldPad->pressed & PAD_LEFT) {
            gDebugDigitColumn++;
        }
        if (gDebugCursorRow == 1) {
            if (gDebugDigitColumn < 0) {
                gDebugDigitColumn = 0;
            }
            if (gDebugDigitColumn >= 5) {
                gDebugDigitColumn = 4;
            }
        } else {
            if (gDebugDigitColumn < 0) {
                gDebugDigitColumn = 0;
            }
            if (gDebugDigitColumn >= 4) {
                gDebugDigitColumn = 3;
            }
        }
        if (gFieldPad->pressed & PAD_B) {
            gFieldPad->pressed &= ~2;
            gDebugCursorRow++;
        }
        if (gDebugCursorRow < 0) {
            gDebugCursorRow = 3;
        }
        if (gDebugCursorRow >= 4) {
            gDebugCursorRow = 0;
        }
        if (gDebugCursorRow == 0) {
            if (gFieldPad->pressed & PAD_DOWN) {
                gDebugMessageId -= 1 << (gDebugDigitColumn * 4);
            }
            if (gFieldPad->pressed & PAD_UP) {
                gDebugMessageId += 1 << (gDebugDigitColumn * 4);
            }
        } else if (gDebugCursorRow == 3) {
            if (gFieldPad->pressed & PAD_DOWN) {
                gFontDrawColor -= 1 << (gDebugDigitColumn * 4);
            }
            if (gFieldPad->pressed & PAD_UP) {
                gFontDrawColor += 1 << (gDebugDigitColumn * 4);
            }
        } else if (gDebugCursorRow == 2) {
            if (gFieldPad->pressed & PAD_DOWN) {
                gTextDrawColor -= 1 << (gDebugDigitColumn * 4);
            }
            if (gFieldPad->pressed & PAD_UP) {
                gTextDrawColor += 1 << (gDebugDigitColumn * 4);
            }
        } else if (gDebugCursorRow == 1) {
            switch (gDebugDigitColumn) {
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
            if (gFieldPad->pressed & PAD_DOWN) {
                value -= step;
            }
            if (gFieldPad->pressed & PAD_UP) {
                value += step;
            }
        }
        if (gFieldPad->pressed & PAD_TRIGGER_R) {
            if (gDebugMessageId == 0xFFFF) {
                MsgClose();
            } else if (MsgRequest(gDebugMessageId, 0) == 0) {
                gDebugMessageResult = 2;
                TextClear(1);
            } else {
                gDebugMessageResult = 1;
            }
        }
        if (gFieldPad->pressed & PAD_TRIGGER_L) {
            gDebugScenarioPage = 0;
        }
    }
    ScriptVarWrite(1, 8, value);
    njPrint(0x10005, STR_0023DBA8, ((Sticks *)gFieldPad)->leftX, ((Sticks *)gFieldPad)->leftY);
    njPrint(0x10006, STR_0023DBC0, ((Sticks *)gFieldPad)->rightX, ((Sticks *)gFieldPad)->rightY);
    njPrint(0x10007, STR_0023DBD8, gFieldPad->held);
    njPrint(0x10008, STR_0023DBE8, gFieldPad->pressed);
    njPrint(0x10009, STR_0023DBF8, gFontDrawColor);
    njPrint(0x1000A, STR_0023DC08, gTextDrawColor);
    njPrint(0x1000B, STR_0023DC18, value);
    njPrint(0x1000C, STR_0023DC28, gDebugMessageId);
    njPrintColor(0xFFC0C000);
    njPrint(((0xF - gDebugDigitColumn) << 16) | (0xD - gDebugCursorRow), STR_0023DC38);
    njPrintColor(0xFFC0C000);
    switch (gDebugMessageResult) {
    case 0:
        njPrintC(0x1000D, STR_0023DC40);
        break;
    case 1:
        njPrintC(0x1000D, STR_0023DC48);
        break;
    case 2:
        njPrintC(0x1000D, STR_0023DC58);
        if (gMsgState == 0xFFFF) {
            gDebugMessageResult = 3;
        }
        break;
    case 3:
        njPrintC(0x1000D, STR_0023DC60);
        break;
    default:
        if (gMsgState == 0xFFFF) {
            gDebugMessageResult = 3;
        }
        break;
    }
    njPrintColor(0xFFC0C0C0);
}
