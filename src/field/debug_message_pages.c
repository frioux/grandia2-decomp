/*
 * Debug pages that pick a scenario, try messages and show their state, and
 * test the event flags.
 */
#include "common.h"
#include "field_debug.h"
#include "slots.h"
#include "field_save.h"

typedef struct {
    u8 pad0[0x1C];
    s16 leftX;
    s16 leftY;
    s16 rightX;
    s16 rightY;
} Sticks;

extern s32 gDebugScenarioCursor;
extern s32 gDebugScenarioPage;
extern s32 gDebugCursorRow;
extern char gDebugScenarioCursorMark[]; /* the cursor mark */
extern u16 gDebugMessageId;
extern s8 gDebugDigitColumn;
extern s8 gDebugMessageResult;
extern u16 gMsgState;
extern u16 gFontDrawColor;
extern u16 gTextDrawColor;
extern u16 gMsgActorBank;
extern u8 *gMsgCursor;
extern u8 *gSaveMenuSetPtr;
extern u8 gMenuLoadedSet;
extern s32 gDebugScenarioFlagBase;
extern s32 gDebugScenarioDigit;
extern s32 gDebugScenarioFlagCursor;
extern s32 gDebugScenarioUpRepeat;
extern s32 gDebugScenarioDownRepeat;

s32 ScriptVarRead(s32 width, s32 var); /* the definition has a third argument, ignored on a read */
void ScriptVarWrite(u8 width, u16 offset, u32 value);
void MsgClose(void);
s32 MsgRequest(u16 id, u8 box);
void TextClear(s32 a);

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
    njPrint(0x2000A, STR_0023DD20, gSaveData->radarGroup);
    njPrint(0x2000B, STR_0023DD38, (u16)(gMsgActorBank >> 13));
    njPrint(0x2000C, STR_0023DD50, (u16)((gMsgActorBank & 0x1F00) >> 8));
    njPrintColor(0xFFC0C000);
    njPrint((gDebugCursorRow + 5) | 0x10000, gDebugScenarioCursorMark);
    njPrintColor(0xFFC0C0C0);
}

void DebugFlagsTestPage(u8 mode) {
    char lines[32][128];
    char hexHeader[] = STR_0023DD68;
    char bitHeader[] = STR_0023DD88;
    SaveStatus *save;
    u8 *p;
    u8 *flags;
    char *s;
    s32 step;
    s32 i;
    s32 j;
    s32 k;
    s32 d;
    s8 c;
    save = gSaveData;
    njPrintColor(0xFFC0C0C0);
    njPrintC(0xA0002, STR_0023DDB8);
    switch (mode) {
    case 0:
    case 1:
        if (gFieldPad->held & 0x200) {
            if (gFieldPad->pressed & 0x40) {
                gDebugScenarioDigit--;
            }
            if (gFieldPad->pressed & 0x80) {
                gDebugScenarioDigit++;
            }
            if (gDebugScenarioDigit >= 3) {
                gDebugScenarioDigit = 0;
            }
            if (gDebugScenarioDigit < 0) {
                gDebugScenarioDigit = 2;
            }
            step = 0;
            if (gFieldPad->held & 0x10) {
                if (gFieldPad->pressed & 0x10) {
                    step = 1;
                    gDebugScenarioUpRepeat = 0;
                } else if (gDebugScenarioUpRepeat >= 5) {
                    gDebugScenarioUpRepeat = 0;
                    step = 1;
                }
                gDebugScenarioUpRepeat++;
            }
            if (gFieldPad->held & 0x20) {
                if (gFieldPad->pressed & 0x20) {
                    step = -1;
                    gDebugScenarioDownRepeat = 0;
                } else if (gDebugScenarioDownRepeat >= 5) {
                    gDebugScenarioDownRepeat = 0;
                    step = -1;
                }
                gDebugScenarioDownRepeat++;
            }
            if (gFieldPad->held & 0x30) {
                s32 unit = 0x10 << ((2 - gDebugScenarioDigit) * 4);
                if ((gDebugScenarioFlagBase + (step * unit)) < 0) {
                    step = 0;
                }
                gDebugScenarioFlagBase += unit * step;
            }
            if (gFieldPad->pressed & 0x20000) {
                gDebugScenarioPage = 0;
            }
            if (gFieldPad->pressed & 0x10000) {
                gDebugScenarioPage += 2;
            }
        }
        break;
    case 2:
        if (gFieldPad->held & 0x200) {
            if (!(gFieldPad->held & 2)) {
                if (gFieldPad->pressed & 0x10) {
                    gDebugScenarioFlagCursor -= 0x10;
                }
                if (gFieldPad->pressed & 0x20) {
                    gDebugScenarioFlagCursor += 0x10;
                }
                if (gFieldPad->pressed & 0x40) {
                    gDebugScenarioFlagCursor--;
                }
                if (gFieldPad->pressed & 0x80) {
                    gDebugScenarioFlagCursor++;
                }
                if (gDebugScenarioFlagCursor >= 0x161) {
                    gDebugScenarioFlagCursor = 0x15F;
                }
                if (gDebugScenarioFlagCursor < 0) {
                    gDebugScenarioFlagCursor = 0;
                }
            } else {
                p = save->vars;
                p += gDebugScenarioFlagBase + (gDebugScenarioFlagCursor >> 1);
                if (gFieldPad->pressed & 0x10) {
                    if (gDebugScenarioFlagCursor & 1) {
                        *p += 1;
                    } else {
                        *p += 0x10;
                    }
                }
                if (gFieldPad->pressed & 0x20) {
                    if (gDebugScenarioFlagCursor & 1) {
                        *p -= 1;
                    } else {
                        *p -= 0x10;
                    }
                }
            }
            if (gFieldPad->pressed & 0x20000) {
                gDebugScenarioPage -= 2;
            }
        }
        break;
    case 3:
        if (gFieldPad->held & 0x200) {
            if (!(gFieldPad->held & 2)) {
                if (gFieldPad->pressed & 0x10) {
                    gDebugScenarioFlagCursor -= 0x20;
                }
                if (gFieldPad->pressed & 0x20) {
                    gDebugScenarioFlagCursor += 0x20;
                }
                if (gFieldPad->pressed & 0x40) {
                    gDebugScenarioFlagCursor--;
                }
                if (gFieldPad->pressed & 0x80) {
                    gDebugScenarioFlagCursor++;
                }
                if (gDebugScenarioFlagCursor >= 0x2C1) {
                    gDebugScenarioFlagCursor = 0x2BF;
                }
                if (gDebugScenarioFlagCursor < 0) {
                    gDebugScenarioFlagCursor = 0;
                }
            } else {
                flags = save->vars;
                p = flags;
                p += gDebugScenarioFlagBase + (gDebugScenarioFlagCursor >> 3);
                if (gFieldPad->pressed & 0x10) {
                    *p |= 0x80 >> (gDebugScenarioFlagCursor & 7);
                }
                if (gFieldPad->pressed & 0x20) {
                    *p &= ~(0x80 >> (gDebugScenarioFlagCursor & 7));
                }
            }
            if (gFieldPad->pressed & 0x20000) {
                gDebugScenarioPage -= 2;
            }
        }
        break;
    }
    flags = save->vars;
    p = flags + gDebugScenarioFlagBase;
    if (!(mode & 1)) {
        for (i = 0; i < 22; i++) {
            s = lines[i];
            for (j = 0; j < 8; j++) {
                c = p[j];
                *s++ = ' ';
                d = (c >> 4) & 0xF;
                if (d >= 10) {
                    *s = d + 0x37;
                } else {
                    *s = d + 0x30;
                }
                s++;
                d = c & 0xF;
                if (d >= 10) {
                    *s = d + 0x37;
                } else {
                    *s = d + 0x30;
                }
                s++;
            }
            *s++ = ' ';
            for (j = 0; j < 8; j++) {
                *s++ = *p++;
            }
            *s = 0;
            njPrint((i + 9) | 0x10000, STR_0023DDC8, gDebugScenarioFlagBase + i * 8, lines[i]);
        }
        njPrintC(0x10007, hexHeader);
    } else {
        for (i = 0; i < 22; i++) {
            s = lines[i];
            for (j = 0; j < 4; j++) {
                c = p[j];
                *s++ = ' ';
                for (k = 0; k < 8; k++) {
                    d = (c >> (7 - k)) & 1;
                    if (d == 1) {
                        *s++ = '1';
                    } else {
                        *s++ = '0';
                    }
                }
            }
            for (j = 0; j < 4; j++) {
                p++;
            }
            *s = 0;
            njPrint((i + 9) | 0x10000, STR_0023DDC8, gDebugScenarioFlagBase + i * 4, lines[i]);
        }
        njPrintC(0x10007, bitHeader);
    }
    njPrint(0x20006, STR_0023DDD0, gDebugScenarioFlagBase);
    njPrintColor(0xFFFFFF00);
    switch (mode) {
    case 0:
    case 1:
        njPrintC(((gDebugScenarioDigit + 0xD) << 16) | 5, STR_0023DDE0);
        break;
    case 2: {
        s32 x = ((gDebugScenarioFlagCursor & 0xE) >> 1) + 9;
        njPrintC(((gDebugScenarioFlagCursor & 0xF) + x) << 16 | (((u32) gDebugScenarioFlagCursor >> 4) + 8), STR_0023DDE0);
    } break;
    case 3: {
        s32 x = ((gDebugScenarioFlagCursor & 0x18) >> 3) + 9;
        njPrintC(((gDebugScenarioFlagCursor & 0x1F) + x) << 16 | (((u32) gDebugScenarioFlagCursor >> 5) + 8), STR_0023DDE0);
    } break;
    }
    njPrintColor(0xFFC0C0C0);
}
