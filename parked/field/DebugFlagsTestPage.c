/* PARKED at score 2495: register allocation and instruction order differ. */
#include "common.h"
#include "field_debug.h"
#include "slots.h"

typedef struct {
    u8 pad0[0x424];
    u8 flags[1];
} SaveData;

extern SaveData *gSaveData;
extern s32 D_00236B28;
extern s32 D_00236B2C;
extern s32 D_00236B30;
extern s32 D_00246554;
extern s32 D_00246558;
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
    s32 k;
    save = gSaveData;
    njPrintColor(0xFFC0C0C0);
    njPrintC(0xA0002, STR_0023DDB8);
    switch (mode) {
        case 0:
        case 1:
            if (gFieldPad->held & 0x200) {
            if (gFieldPad->pressed & 0x40) {
                D_00236B2C--;
            }
            if (gFieldPad->pressed & 0x80) {
                D_00236B2C++;
            }
            if (D_00236B2C >= 3) {
                D_00236B2C = 0;
            }
            if (D_00236B2C < 0) {
                D_00236B2C = 2;
            }
            step = 0;
            if (gFieldPad->held & 0x10) {
                if (gFieldPad->pressed & 0x10) {
                    step = 1;
                    D_00246554 = 0;
                } else
                    if (D_00246554 >= 5) {
                    D_00246554 = 0;
                    step = 1;
                }
                D_00246554++;
            }
            if (gFieldPad->held & 0x20) {
                if (gFieldPad->pressed & 0x20) {
                    step = -1;
                    D_00246558 = 0;
                } else
                    if (D_00246558 >= 5) {
                    D_00246558 = 0;
                    step = -1;
                }
                D_00246558++;
            }
            if (gFieldPad->held & 0x30) {
                s32 unit = 0x10 << ((2 - D_00236B2C) * 4);
                if ((D_00236B28 + (step * unit)) < 0) {
                    step = 0;
                }
                D_00236B28 += unit * step;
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
                    D_00236B30 -= 0x10;
                }
                if (gFieldPad->pressed & 0x20) {
                    D_00236B30 += 0x10;
                }
                if (gFieldPad->pressed & 0x40) {
                    D_00236B30--;
                }
                if (gFieldPad->pressed & 0x80) {
                    D_00236B30++;
                }
                do {
                }
                while (0);
                if (D_00236B30 >= 0x161) {
                    D_00236B30 = 0x15F;
                }
                if (D_00236B30 < 0) {
                    D_00236B30 = 0;
                }
            } else {
                p = save->flags;
                p += D_00236B28 + (D_00236B30 >> 1);
                if (gFieldPad->pressed & 0x10) {
                    *p += (D_00236B30 & 1) ? (1) : (0x10);
                }
                if (gFieldPad->pressed & 0x20) {
                    *p -= (D_00236B30 & 1) ? (1) : (0x10);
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
                    D_00236B30 -= 0x20;
                }
                if (gFieldPad->pressed & 0x20) {
                    D_00236B30 += 0x20;
                }
                if (gFieldPad->pressed & 0x40) {
                    D_00236B30--;
                }
                if (gFieldPad->pressed & 0x80) {
                    D_00236B30++;
                }
                if (D_00236B30 >= 0x2C1) {
                    D_00236B30 = 0x2BF;
                }
                if (D_00236B30 < 0) {
                    D_00236B30 = 0;
                }
            } else {
                flags = save->flags;
                p = flags;
                p += D_00236B28 + (D_00236B30 >> 3);
                if (gFieldPad->pressed & 0x10) {
                    *p |= 0x80 >> (D_00236B30 & 7);
                }
                if (gFieldPad->pressed & 0x20) {
                    *p &= ~(0x80 >> (D_00236B30 & 7));
                }
            }
            if (gFieldPad->pressed & 0x20000) {
                gDebugScenarioPage -= 2;
            }
        }
            break;
    }
    flags = save->flags;
    p = flags + D_00236B28;
    if (!(mode & 1)) {
        s32 i;
            s32 j;
        for (i = 0; i < 22; i++) {
            s = lines[i];
            for (j = 0; j < 8; j++) {
                u8 c = p[j];
                s32 high = c >> 4;
                s32 low = c & 0xF;
                *(s++) = ' ';
                *(s++) = (high >= 10) ? (high + 0x37) : (high + '0');
                do {
                    *(s++) = (low >= 10) ? (low + 0x37) : (low + '0');
                }
                while (0);
            }
            *(s++) = ' ';
            for (j = 0; j < 8; j++) {
                *(s++) = *(p++);
            }
            *s = 0;
            njPrint((i + 9) | 0x10000, STR_0023DDC8, D_00236B28 + (i * 8), lines[i]);
        }
        (*((void (**)()) njPrintCSlot))(0x10007, hexHeader, k);
    } else {
        s32 i;
            s32 j;
        for (i = 0; i < 22; i++) {
            s = lines[i];
            do {
            } while (0);
            for (j = 0; j < 4; j++) {
                s8 c = p[j];
                *(s++) = ' ';
                for (k = 0; k < 8; k++) {
                    if (((c >> (7 - k)) & 1) != 1) {
                        *(s++) = '0';
                    } else {
                        *(s++) = '1';
                    }
                }
            }
            for (j = 0; j < 4; j++) {
                p++;
            }
            *s = 0;
            njPrint((i + 9) | 0x10000, STR_0023DDC8, D_00236B28 + (i * 4), lines[i]);
        }
        njPrintC(0x10007, bitHeader);
    }
    njPrint(0x20006, STR_0023DDD0, D_00236B28);
    njPrintColor(0xFFFFFF00);
    switch (mode) {
        case 0:
        case 1:
            njPrintC(((D_00236B2C + 0xD) << 16) | 5, STR_0023DDE0);
            break;
        case 2:
            njPrintC((((((D_00236B30 & 0xE) >> 1) + 9) + (D_00236B30 & 0xF)) << 16) | ((((u32) D_00236B30) >> 4) + 8), STR_0023DDE0);
            break;
        case 3:
            njPrintC((((((D_00236B30 & 0x18) >> 3) + 9) + (D_00236B30 & 0x1F)) << 16) | ((((u32) D_00236B30) >> 5) + 8), STR_0023DDE0);
            break;
    }
    njPrintColor(0xFFC0C0C0);
}
