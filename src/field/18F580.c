#include "common.h"
#include "field_debug.h"

typedef struct {
    f32 value[16];
} RainSetup;

typedef struct {
    s32 value[6];
} RainCounts;

typedef struct {
    f32 x, y;
    u8 pad8[0x18];
} RainState;

extern s16 D_00236C84; /* cursor row */
extern char D_0023F360[];
extern char D_0023F368[];
extern char D_0023F390[]; /* the cursor mark */
extern s32 FieldGetState(void);
extern void FldRainStart(RainSetup *);
extern void FldRainFree(void);
extern void FldRainGetSetup(RainSetup *, RainState *);
extern void FldRainSetSetup(RainSetup *, s32);
extern void FldRainGetFlags(RainCounts *);
extern void FldRainSetFlags(RainCounts *, s32);

/* the rain editor */
void DebugRainPage(void) {
    RainSetup setup;
    RainState state;
    RainCounts counts;

    njPrint(0xA0002, STR_0023F6F0);
    if (FieldGetState() == 2) {
        FldRainGetSetup(&setup, &state);
        FldRainGetFlags(&counts);
        if (setup.value[0] <= 0.0f) {
            njPrint(0x30005, D_0023F360);
        } else {
            njPrint(0x30005, D_0023F368);
        }
        njPrint(0x30006, STR_0023F700, (s32)setup.value[0]);
        njPrint(0x30007, STR_0023F710, setup.value[1]);
        njPrint(0x30008, STR_0023F728, setup.value[2]);
        njPrint(0x30009, STR_0023F740, setup.value[3]);
        njPrint(0x3000A, STR_0023F758, setup.value[4]);
        njPrint(0x3000B, STR_0023F770, setup.value[5]);
        njPrint(0x3000C, STR_0023F788, setup.value[6]);
        njPrint(0x3000D, STR_0023F7A0, setup.value[7]);
        njPrint(0x3000E, STR_0023F7B8, setup.value[8]);
        njPrint(0x3000F, STR_0023F7D0, setup.value[9]);
        njPrint(0x30010, STR_0023F7E8, setup.value[10]);
        njPrint(0x30011, STR_0023F800, (s32)setup.value[11]);
        njPrint(0x30012, STR_0023F810, (s32)setup.value[12]);
        njPrint(0x30013, STR_0023F820, (s32)setup.value[13]);
        njPrint(0x30014, STR_0023F830, (s32)setup.value[14]);
        njPrint(0x30015, STR_0023F840, counts.value[0]);
        njPrint(0x30016, STR_0023F850, counts.value[1]);
        njPrint(0x30017, STR_0023F860, counts.value[2]);
        njPrint(0x30018, STR_0023F870, counts.value[3]);
        njPrint(0x30019, STR_0023F880, counts.value[4]);
        njPrint(0x3001A, STR_0023F890, counts.value[5]);
        njPrintC(D_00236C84 | 0x20000, D_0023F390);
        njPrint(0x180011, STR_0023F8A0, (s32)state.x);
        njPrint(0x180012, STR_0023F8B0, (s32)state.y);
        if (gFieldPad->held & 0x200) {
            if (gFieldPad->pressed & 0x10) {
                D_00236C84 -= 1;
                if (D_00236C84 < 5) {
                    D_00236C84 = 26;
                }
            } else if (gFieldPad->pressed & 0x20) {
                D_00236C84 += 1;
                if (D_00236C84 >= 27) {
                    D_00236C84 = 5;
                }
            }
            if (D_00236C84 >= 7 && D_00236C84 <= 20) {
                s32 i = D_00236C84 - 6;

                if (gFieldPad->pressed & 0x40) {
                    setup.value[i] -= 1.0f;
                }
                if (gFieldPad->pressed & 0x80) {
                    setup.value[i] += 1.0f;
                }
                FldRainSetSetup(&setup, 0xFFFF);
            }
            if (D_00236C84 >= 21 && D_00236C84 <= 26) {
                s32 i = D_00236C84 - 21;

                if (gFieldPad->pressed & 0x40) {
                    counts.value[i] -= 1;
                }
                if (gFieldPad->pressed & 0x80) {
                    counts.value[i] += 1;
                }
                FldRainSetFlags(&counts, 0xFFFF);
            }
            if (D_00236C84 == 5 && (gFieldPad->pressed & 0x82)) {
                if (setup.value[0] <= 0.0f) {
                    setup.value[9] = setup.value[13];
                    FldRainStart(&setup);
                } else {
                    FldRainFree();
                }
                D_00236C84 = 5;
            }
        }
    }
}

typedef struct {
    f32 value[4];
} FlareSetup;

typedef struct {
    f32 value[2];
} FlareSize;

typedef struct {
    s16 value[4];
} FlareColor;

extern s16 D_00236C86; /* cursor row */
extern s16 D_00236C88; /* flare */
extern char D_0023F390[]; /* the cursor mark */
extern s32 FieldGetState(void);
extern void FldLensFlareGet(u16 *, u16 *, FlareSetup *, FlareSize *);
extern s16 FldLensFlareGetLevel(void);
extern void FldLensFlareSetLevel(s16);
extern void FldLensFlareSetMask(s16);
extern void FldLensFlareSetOn(s16);
extern void FldLensFlareSet(FlareSetup *);
extern void FldLensFlareSetOffset(FlareSize *);
extern void FldLensFlareGetColor(s16, FlareColor *);
extern void FldLensFlareSetColor(s16, FlareColor *);

/* "Flare": the lens flare editor */
void DebugFlarePage(void) {
    FlareSetup setup;
    FlareSize size;
    FlareColor color;
    u16 mask;
    u16 on;
    s16 level;
    s16 bit;
    s32 scaled;

    FldLensFlareGet(&mask, &on, &setup, &size);
    level = FldLensFlareGetLevel();
    njPrint(0xA0002, STR_0023F8C0);
    if (FieldGetState() == 2) {
        njPrintC(D_00236C86 | 0x20000, D_0023F390);
        njPrint(0x30005, STR_0023F8D0, (s16)on);
        njPrint(0x30006, STR_0023F8E0, level);
        njPrint(0x30007, STR_0023F8F0, setup.value[0]);
        njPrint(0x30008, STR_0023F908, setup.value[1]);
        njPrint(0x30009, STR_0023F920, setup.value[2]);
        njPrint(0x3000A, STR_0023F938, setup.value[3]);
        njPrint(0x3000B, STR_0023F950, size.value[0]);
        njPrint(0x3000C, STR_0023F968, size.value[1]);
        njPrint(0x3000D, STR_0023F980, D_00236C88);
        bit = ((s16)mask >> D_00236C88) & 1;
        FldLensFlareGetColor(D_00236C88, &color);
        scaled = color.value[2] * (level / 255.0f);
        njPrint(0x5000E, STR_0023F990, bit);
        njPrint(0x5000F, STR_0023F9A0, color.value[0]);
        njPrint(0x50010, STR_0023F9B0, color.value[1]);
        njPrint(0x50011, STR_0023F9C0, color.value[2], scaled);
        njPrint(0x50012, STR_0023F9D8, color.value[3]);
        if (gFieldPad->held & 0x200) {
            if (gFieldPad->pressed & 0x10) {
                D_00236C86 -= 1;
                if (D_00236C86 < 5) {
                    D_00236C86 = 17;
                }
            } else if (gFieldPad->pressed & 0x20) {
                D_00236C86 += 1;
                if (D_00236C86 >= 18) {
                    D_00236C86 = 5;
                }
            }
            switch (D_00236C86) {
            case 5:
                if (gFieldPad->pressed & 0xC0) {
                    on ^= 1;
                    FldLensFlareSetOn(on);
                }
                break;
            case 6:
                if (gFieldPad->pressed & 0x80) {
                    level += 1;
                }
                if (gFieldPad->pressed & 0x40) {
                    level -= 1;
                }
                FldLensFlareSetLevel(level);
                break;
            case 7:
                if (gFieldPad->pressed & 0x80) {
                    setup.value[0] += 0.01f;
                }
                if (gFieldPad->pressed & 0x40) {
                    setup.value[0] -= 0.01f;
                }
                FldLensFlareSet(&setup);
                break;
            case 8:
            case 9:
            case 10: {
                s32 i = D_00236C86 - 7;

                if (gFieldPad->pressed & 0x80) {
                    setup.value[i] += 1.0f;
                }
                if (gFieldPad->pressed & 0x40) {
                    setup.value[i] -= 1.0f;
                }
                FldLensFlareSet(&setup);
                break;
            }
            case 11:
            case 12: {
                s32 i = D_00236C86 - 11;

                if (gFieldPad->pressed & 0x80) {
                    size.value[i] += 1.0f;
                }
                if (gFieldPad->pressed & 0x40) {
                    size.value[i] -= 1.0f;
                }
                FldLensFlareSetOffset(&size);
                break;
            }
            case 13:
                if (gFieldPad->pressed & 0x80) {
                    if (D_00236C88 < 7) {
                        D_00236C88 += 1;
                    }
                }
                if (gFieldPad->pressed & 0x40) {
                    if (D_00236C88 > 0) {
                        D_00236C88 -= 1;
                    }
                }
                break;
            case 14:
                if (gFieldPad->pressed & 0xC0) {
                    mask ^= 1 << D_00236C88;
                    FldLensFlareSetMask(mask);
                }
                break;
            case 15:
            case 16:
            case 17:
            case 18: {
                s32 i = D_00236C86 - 15;

                if (gFieldPad->pressed & 0x80) {
                    color.value[i] += 1;
                }
                if (gFieldPad->pressed & 0x40) {
                    color.value[i] -= 1;
                }
                FldLensFlareSetColor(D_00236C88, &color);
                break;
            }
            }
        }
    }
}
