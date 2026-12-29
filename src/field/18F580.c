#include "common.h"
#include "field_debug.h"
#include "field_rain.h"

extern s16 gDebugRainCursor; /* cursor row */
extern char gDebugRainStartText[];
extern char gDebugRainStopText[];
extern char gDebugEditCursorMark[]; /* the cursor mark */
extern s32 FieldGetState(void);
extern void FldRainStart(RainStart *);
extern void FldRainFree(void);
extern void FldRainGetSetup(f32 *, f32 *);
extern void FldRainSetSetup(f32 *, s32);
extern void FldRainGetFlags(s32 *);
extern void FldRainSetFlags(s32 *, s32);

/* the rain editor */
void DebugRainPage(void) {
    f32 setup[RAIN_SETUP_SIZE];
    f32 counts[8]; /* of the vertices and triangles under the rain */
    s32 look[RAIN_LOOK_SIZE];

    njPrint(0xA0002, STR_0023F6F0);
    if (FieldGetState() == 2) {
        FldRainGetSetup(setup, counts);
        FldRainGetFlags(look);
        if (setup[RAIN_DROP_COUNT] <= 0.0f) {
            njPrint(0x30005, gDebugRainStartText);
        } else {
            njPrint(0x30005, gDebugRainStopText);
        }
        njPrint(0x30006, STR_0023F700, (s32)setup[RAIN_DROP_COUNT]);
        njPrint(0x30007, STR_0023F710, setup[RAIN_TOP]);
        njPrint(0x30008, STR_0023F728, setup[RAIN_BOTTOM]);
        njPrint(0x30009, STR_0023F740, setup[RAIN_SPREAD]);
        njPrint(0x3000A, STR_0023F758, setup[RAIN_DROP_RATE]);
        njPrint(0x3000B, STR_0023F770, setup[RAIN_VELOCITY_X]);
        njPrint(0x3000C, STR_0023F788, setup[RAIN_VELOCITY_Y]);
        njPrint(0x3000D, STR_0023F7A0, setup[RAIN_VELOCITY_Z]);
        njPrint(0x3000E, STR_0023F7B8, setup[RAIN_STREAK]);
        njPrint(0x3000F, STR_0023F7D0, setup[RAIN_SPLASH_COUNT]);
        njPrint(0x30010, STR_0023F7E8, setup[RAIN_SPLASH_RATE]);
        njPrint(0x30011, STR_0023F800, (s32)setup[RAIN_TRI_CULL]);
        njPrint(0x30012, STR_0023F810, (s32)setup[RAIN_SHOW_ROOFS]);
        njPrint(0x30013, STR_0023F820, (s32)setup[RAIN_SPLASH_MODE]);
        njPrint(0x30014, STR_0023F830, (s32)setup[RAIN_QUADS]);
        njPrint(0x30015, STR_0023F840, look[RAIN_CAMERA_MODE]);
        njPrint(0x30016, STR_0023F850, look[RAIN_ADDITIVE]);
        njPrint(0x30017, STR_0023F860, look[RAIN_HEAD_ALPHA]);
        njPrint(0x30018, STR_0023F870, look[RAIN_TAIL_ALPHA]);
        njPrint(0x30019, STR_0023F880, look[RAIN_HEAD_SHADE]);
        njPrint(0x3001A, STR_0023F890, look[RAIN_TAIL_SHADE]);
        njPrintC(gDebugRainCursor | 0x20000, gDebugEditCursorMark);
        njPrint(0x180011, STR_0023F8A0, (s32)counts[0]);
        njPrint(0x180012, STR_0023F8B0, (s32)counts[1]);
        if (gFieldPad->held & PAD_Y) {
            if (gFieldPad->pressed & PAD_UP) {
                gDebugRainCursor -= 1;
                if (gDebugRainCursor < 5) {
                    gDebugRainCursor = 26;
                }
            } else if (gFieldPad->pressed & PAD_DOWN) {
                gDebugRainCursor += 1;
                if (gDebugRainCursor >= 27) {
                    gDebugRainCursor = 5;
                }
            }
            if (gDebugRainCursor >= 7 && gDebugRainCursor <= 20) {
                s32 i = gDebugRainCursor - 6;

                if (gFieldPad->pressed & PAD_LEFT) {
                    setup[i] -= 1.0f;
                }
                if (gFieldPad->pressed & PAD_RIGHT) {
                    setup[i] += 1.0f;
                }
                FldRainSetSetup(setup, RAIN_ALL);
            }
            if (gDebugRainCursor >= 21 && gDebugRainCursor <= 26) {
                s32 i = gDebugRainCursor - 21;

                if (gFieldPad->pressed & PAD_LEFT) {
                    look[i] -= 1;
                }
                if (gFieldPad->pressed & PAD_RIGHT) {
                    look[i] += 1;
                }
                FldRainSetFlags(look, RAIN_ALL);
            }
            if (gDebugRainCursor == 5 && (gFieldPad->pressed & (PAD_B | PAD_RIGHT))) {
                if (setup[RAIN_DROP_COUNT] <= 0.0f) {
                    /* where RainStart has it */
                    setup[RAIN_SPLASH_COUNT] = setup[RAIN_SPLASH_MODE];
                    FldRainStart((RainStart *) setup);
                } else {
                    FldRainFree();
                }
                gDebugRainCursor = 5;
            }
        }
    }
}

extern s16 gDebugFlareCursor; /* cursor row */
extern s16 gDebugFlareIndex; /* flare */
extern char gDebugEditCursorMark[]; /* the cursor mark */
extern s32 FieldGetState(void);
extern void FldLensFlareGet(u16 *, u16 *, f32 *, LensFlareOffset *);
extern s16 FldLensFlareGetLevel(void);
extern void FldLensFlareSetLevel(s16);
extern void FldLensFlareSetMask(s16);
extern void FldLensFlareSetOn(s16);
extern void FldLensFlareSet(f32 *);
extern void FldLensFlareSetOffset(LensFlareOffset *);
extern void FldLensFlareGetColor(s16, LensFlarePart *);
extern void FldLensFlareSetColor(s16, LensFlarePart *);

/* "Flare": the lens flare editor */
void DebugFlarePage(void) {
    f32 setup[LENS_FLARE_SETUP_SIZE];
    f32 offset[2];
    s16 part[4];
    u16 mask;
    u16 on;
    s16 level;
    s16 bit;
    s32 scaled;

    FldLensFlareGet(&mask, &on, setup, (LensFlareOffset *) offset);
    level = FldLensFlareGetLevel();
    njPrint(0xA0002, STR_0023F8C0);
    if (FieldGetState() == 2) {
        njPrintC(gDebugFlareCursor | 0x20000, gDebugEditCursorMark);
        njPrint(0x30005, STR_0023F8D0, (s16)on);
        njPrint(0x30006, STR_0023F8E0, level);
        njPrint(0x30007, STR_0023F8F0, setup[LENS_FLARE_SCALE]);
        njPrint(0x30008, STR_0023F908, setup[LENS_FLARE_DEFAULT_DISTANCE]);
        njPrint(0x30009, STR_0023F920, setup[LENS_FLARE_DISTANCE]);
        njPrint(0x3000A, STR_0023F938, setup[LENS_FLARE_ANGLE]);
        njPrint(0x3000B, STR_0023F950, offset[0]);
        njPrint(0x3000C, STR_0023F968, offset[1]);
        njPrint(0x3000D, STR_0023F980, gDebugFlareIndex);
        bit = ((s16)mask >> gDebugFlareIndex) & 1;
        FldLensFlareGetColor(gDebugFlareIndex, (LensFlarePart *) part);
        scaled = part[2] * (level / 255.0f);
        njPrint(0x5000E, STR_0023F990, bit);
        njPrint(0x5000F, STR_0023F9A0, part[0]);
        njPrint(0x50010, STR_0023F9B0, part[1]);
        njPrint(0x50011, STR_0023F9C0, part[2], scaled);
        njPrint(0x50012, STR_0023F9D8, part[3]);
        if (gFieldPad->held & PAD_Y) {
            if (gFieldPad->pressed & PAD_UP) {
                gDebugFlareCursor -= 1;
                if (gDebugFlareCursor < 5) {
                    gDebugFlareCursor = 17;
                }
            } else if (gFieldPad->pressed & PAD_DOWN) {
                gDebugFlareCursor += 1;
                if (gDebugFlareCursor >= 18) {
                    gDebugFlareCursor = 5;
                }
            }
            switch (gDebugFlareCursor) {
            case 5:
                if (gFieldPad->pressed & (PAD_LEFT | PAD_RIGHT)) {
                    on ^= 1;
                    FldLensFlareSetOn(on);
                }
                break;
            case 6:
                if (gFieldPad->pressed & PAD_RIGHT) {
                    level += 1;
                }
                if (gFieldPad->pressed & PAD_LEFT) {
                    level -= 1;
                }
                FldLensFlareSetLevel(level);
                break;
            case 7:
                if (gFieldPad->pressed & PAD_RIGHT) {
                    setup[LENS_FLARE_SCALE] += 0.01f;
                }
                if (gFieldPad->pressed & PAD_LEFT) {
                    setup[LENS_FLARE_SCALE] -= 0.01f;
                }
                FldLensFlareSet(setup);
                break;
            case 8:
            case 9:
            case 10: {
                s32 i = gDebugFlareCursor - 7;

                if (gFieldPad->pressed & PAD_RIGHT) {
                    setup[i] += 1.0f;
                }
                if (gFieldPad->pressed & PAD_LEFT) {
                    setup[i] -= 1.0f;
                }
                FldLensFlareSet(setup);
                break;
            }
            case 11:
            case 12: {
                s32 i = gDebugFlareCursor - 11;

                if (gFieldPad->pressed & PAD_RIGHT) {
                    offset[i] += 1.0f;
                }
                if (gFieldPad->pressed & PAD_LEFT) {
                    offset[i] -= 1.0f;
                }
                FldLensFlareSetOffset((LensFlareOffset *) offset);
                break;
            }
            case 13:
                if (gFieldPad->pressed & PAD_RIGHT) {
                    if (gDebugFlareIndex < 7) {
                        gDebugFlareIndex += 1;
                    }
                }
                if (gFieldPad->pressed & PAD_LEFT) {
                    if (gDebugFlareIndex > 0) {
                        gDebugFlareIndex -= 1;
                    }
                }
                break;
            case 14:
                if (gFieldPad->pressed & (PAD_LEFT | PAD_RIGHT)) {
                    mask ^= 1 << gDebugFlareIndex;
                    FldLensFlareSetMask(mask);
                }
                break;
            case 15:
            case 16:
            case 17:
            case 18: {
                s32 i = gDebugFlareCursor - 15;

                if (gFieldPad->pressed & PAD_RIGHT) {
                    part[i] += 1;
                }
                if (gFieldPad->pressed & PAD_LEFT) {
                    part[i] -= 1;
                }
                FldLensFlareSetColor(gDebugFlareIndex, (LensFlarePart *) part);
                break;
            }
            }
        }
    }
}
