#include "common.h"
#include "field_debug.h"
#include "slots.h"

typedef struct {
    u8 pad0[0x424];
    u8 flags[1];
} SaveData;

extern SaveData *gSaveData;
extern s32 gDebugScenarioFlagBase;
extern s32 gDebugScenarioDigit;
extern s32 gDebugScenarioFlagCursor;
extern s32 gDebugScenarioUpRepeat;
extern s32 gDebugScenarioDownRepeat;
extern s32 gDebugScenarioPage;

void DebugFlagsTestPage(u8 mode) {
    char lines[32][128];
    char hexHeader[] = STR_0023DD68;
    char bitHeader[] = STR_0023DD88;
    SaveData *save;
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
                p = save->flags;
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
                flags = save->flags;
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
    flags = save->flags;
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
