#include "common.h"
#include "field_debug.h"
#include "slots.h"
#include "field_pad.h"

extern s8 gDebugWindowSwitch;

void DebugWindowPage(void) {
    s32 *temp_new;
    (*((s32 (**)()) njPrintColorSlot))(0xFFC00000, temp_new);
    (*((s32 (**)(s32, s32 *)) njPrintSlot))(0x20002, STR_0023DF40);
    temp_new = (s32 *) (((u8 *) gFieldPad) + 8);
    if ((*temp_new) & 0x200) {
        if ((*((s32 *) (((u8 *) gFieldPad) + 0x10))) & 0x40) {
            gDebugWindowSwitch = 0;
        }
        if ((*((s32 *) (((u8 *) gFieldPad) + 0x10))) & 0x80) {
            gDebugWindowSwitch = 1;
        }
    }
    if (gDebugWindowSwitch != 0) {
        (*((s32 (**)(s32, s32 *)) njPrintCSlot))(0x140002, STR_0023DF58);
    } else {
        (*((s32 (**)()) njPrintCSlot))(0x140002, STR_0023DF70);
    }
    (*((s32 (**)()) njPrintColorSlot))(0xFFC0C0C0);
}

typedef struct {
    s32 frames;
    s32 unk4;
    s32 unk8;
    s32 unkC;
    s32 unk10;
    s32 unk14;
    s32 unk18;
    s32 unk1C;
    u8 pad20[3];
    s8 unk23;
} SaveTotals;

typedef struct {
    s8 digits[10];
} DigitCounts;

typedef struct {
    s32 row;
    s32 column;
} Cursor;

extern SaveTotals *gSaveData;
extern Cursor gDebugCursor;

/* 10 to the power of n: the step for the digit under the cursor. */
static inline s32 Pow10(s32 n) {
    s32 p = 1;
    for (; n != 0; n--) {
        p *= 10;
    }
    return p;
}

void DebugSaveTotalsInput(void) {
    DigitCounts counts = {STR_0023DF88};
    SaveTotals *save;
    s32 step;
    s32 n;
    s32 temp;
    save = gSaveData;
    if (!(gFieldPad->held & PAD_Y)) {
        if (gFieldPad->pressed & PAD_X) {
            gDebugCursor.row--;
        }
        if (gDebugCursor.row < 0) {
            gDebugCursor.row = 8;
        }
        if (gDebugCursor.row > 8) {
            gDebugCursor.row = 0;
        }
        if (gFieldPad->pressed & PAD_RIGHT) {
            gDebugCursor.column++;
        }
        if (gFieldPad->pressed & PAD_LEFT) {
            gDebugCursor.column--;
        }
        if (gDebugCursor.column < 0) {
            gDebugCursor.column = 0;
        }
        if (gDebugCursor.column >= counts.digits[gDebugCursor.row]) {
            gDebugCursor.column = counts.digits[gDebugCursor.row] - 1;
        }
        temp = gDebugCursor.column + 1;
        n = counts.digits[gDebugCursor.row] - temp;
        step = Pow10(n);

        if (gFieldPad->pressed & PAD_DOWN) {
            switch (gDebugCursor.row) {
                case 0:
                    save->unk4 -= step;
                    break;

                case 1:
                    save->unk8 -= step;
                    break;

                case 2:
                    save->unkC -= step;
                    break;

                case 3:
                    save->unk23 -= step;
                    break;

                case 4:
                    save->unk10 -= step;
                    break;

                case 5:
                    save->unk14 -= step;
                    break;

                case 6:
                    save->unk18 -= step;
                    break;

                case 7:
                    save->unk1C -= step;
                    break;

                case 8:
                    if (step == 1) {
                        save->frames -= 30;
                    } else if (step == 10) {
                        save->frames -= 300;
                    } else if (step == 100) {
                        save->frames -= 1800;
                    } else if (step == 1000) {
                        save->frames -= 18000;
                    } else if (step == 10000) {
                        save->frames -= 108000;
                    } else if (step == 100000) {
                        save->frames -= 1080000;
                    } else if (step == 1000000) {
                        save->frames -= 10800000;
                    }
                    break;

                case 9:
                    break;
            }
        }
        if (gFieldPad->pressed & PAD_UP) {
            switch (gDebugCursor.row) {
                case 0:
                    save->unk4 += step;
                    break;

                case 1:
                    save->unk8 += step;
                    break;

                case 2:
                    save->unkC += step;
                    break;

                case 3:
                    save->unk23 += step;
                    break;

                case 4:
                    save->unk10 += step;
                    break;

                case 5:
                    save->unk14 += step;
                    break;

                case 6:
                    save->unk18 += step;
                    break;

                case 7:
                    save->unk1C += step;
                    break;

                case 8:
                    if (step == 1) {
                        save->frames += 30;
                    } else if (step == 10) {
                        save->frames += 300;
                    } else if (step == 100) {
                        save->frames += 1800;
                    } else if (step == 1000) {
                        save->frames += 18000;
                    } else if (step == 10000) {
                        save->frames += 108000;
                    } else if (step == 100000) {
                        save->frames += 1080000;
                    } else if (step == 1000000) {
                        save->frames += 10800000;
                    }
                    break;

                case 9:
                    break;
            }
        }
        if (save->unk4 > 9999999) {
            save->unk4 = 9999999;
        }
        if (save->unk4 < 0) {
            save->unk4 = 0;
        }
        if (save->unk8 > 99999) {
            save->unk8 = 99999;
        }
        if (save->unk8 < 0) {
            save->unk8 = 0;
        }
        if (save->unkC > 99999) {
            save->unkC = 99999;
        }
        if (save->unkC < 0) {
            save->unkC = 0;
        }
        if (save->unk23 < 0) {
            save->unk23 = 0;
        }
        if (save->unk10 > 9999999) {
            save->unk10 = 9999999;
        }
        if (save->unk10 < 0) {
            save->unk10 = 0;
        }
        if (save->unk14 > 9999999) {
            save->unk14 = 9999999;
        }
        if (save->unk14 < 0) {
            save->unk14 = 0;
        }
        if (save->unk18 > 9999999) {
            save->unk18 = 9999999;
        }
        if (save->unk18 < 0) {
            save->unk18 = 0;
        }
        if (save->unk1C > 9999999) {
            save->unk1C = 9999999;
        }
        if (save->unk1C < 0) {
            save->unk1C = 0;
        }
        if (save->frames > 107999970) {
            save->frames = 107999970;
        }
        if (save->frames < 0) {
            save->frames = 0;
        }
    }
}
