/* PARKED at score 210: same code, other registers from the copy of the digit
 * counts on. */
#include "common.h"
#include "field_debug.h"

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

extern DigitCounts D_0023DF88;
extern SaveTotals *D_0023A358;
extern Cursor D_00246608;

void func_00186738(void) {
    DigitCounts counts = D_0023DF88;
    SaveTotals *save;
    s32 step;
    s32 n;
    save = D_0023A358;
    if (!(gFieldPad->held & 0x200)) {
        if (gFieldPad->pressed & 0x400) {
            D_00246608.row--;
        }
        if (D_00246608.row < 0) {
            D_00246608.row = 8;
        }
        if (D_00246608.row > 8) {
            D_00246608.row = 0;
        }
        if (gFieldPad->pressed & 0x80) {
            D_00246608.column++;
        }
        if (gFieldPad->pressed & 0x40) {
            D_00246608.column--;
        }
        if (D_00246608.column < 0) {
            D_00246608.column = 0;
        }
        do {
            if (D_00246608.column >= counts.digits[D_00246608.row]) {
                D_00246608.column = counts.digits[D_00246608.row] - 1;
            }
        }
        while (0);
        step = 1;
        for (n = counts.digits[D_00246608.row] - (D_00246608.column + (-0x1)); n != 0; n--) {
            step *= 10;
        }
        if (gFieldPad->pressed & 0x20) {
            switch (D_00246608.row) {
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
                } else
                    if (step == 10) {
                    save->frames -= 300;
                } else
                    if (step == 100) {
                    save->frames -= 1800;
                } else
                    if (step == 1000) {
                    save->frames -= 18000;
                } else
                    if (step == 10000) {
                    save->frames -= 108000;
                } else
                    if (step == 100000) {
                    save->frames -= 1080000;
                } else
                    if (step == 1000000) {
                    save->frames -= 10800000;
                }
                    break;
                case 9:
                    break;
            }
        }
        if (gFieldPad->pressed & 0x10) {
            switch (D_00246608.row) {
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
                } else
                    if (step == 10) {
                    save->frames += 300;
                } else
                    if (step == 100) {
                    save->frames += 1800;
                } else
                    if (step == 1000) {
                    save->frames += 18000;
                } else
                    if (step == 10000) {
                    save->frames += 108000;
                } else
                    if (step == 100000) {
                    save->frames += 1080000;
                } else
                    if (step == 1000000) {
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
