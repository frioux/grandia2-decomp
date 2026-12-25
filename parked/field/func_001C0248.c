/* Score 845: the two-way choices compile to movn/movz with the operands in other registers. */
#include "common.h"
#include "field_menu.h"
#include "field_msg.h"

extern FieldPad *D_00239834;
extern u16 D_002397EC;
extern s8 D_002425C8[];
extern void MsgPlaySound(s32 sound);

static inline s32 Zero(s32 page, s32 other, s32 zero) {
    return page != 0 ? other : zero;
}

static inline s32 One(s32 page, s32 other, s32 one) {
    return page != 1 ? other : one;
}

#define SEL(X, P, L, H) do { { s32 lo = L; s32 hi = H; X = P <= 1 ? lo : hi; } } while (0)

/* the wheel's input: turn it, change page, or choose */
void func_001C0248(void) {
    s32 c;

    if (D_00237938.unk34 < 160.0f) {
        return;
    }
    if (D_00237938.state != 0x10) {
        return;
    }
    if (D_00239834->pressed & 0xC0) {
        MsgPlaySound(1);
        if (D_00239834->pressed & 0x40) {
            s32 choice = D_00237938.choice;

            if (choice < 4) {
                SEL(c, D_00237938.page, choice - 1, choice + 1);
                D_00237938.choice = c & 3;
            } else {
                SEL(c, D_00237938.page, choice - 1, choice + 1);
                D_00237938.choice = c | 4;
            }
            SEL(D_00237938.turn, D_00237938.page, D_00237938.turn - 0x4000, D_00237938.turn + 0x4000);
        } else {
            s32 choice = D_00237938.choice;

            if (choice < 4) {
                SEL(c, D_00237938.page, choice + 1, choice - 1);
                D_00237938.choice = c & 3;
            } else {
                SEL(c, D_00237938.page, choice + 1, choice - 1);
                D_00237938.choice = c | 4;
            }
            SEL(D_00237938.turn, D_00237938.page, D_00237938.turn + 0x4000, D_00237938.turn - 0x4000);
        }
        if (D_00237938.turn < -0x10000) {
            D_00237938.turn += 0x10000;
        } else if (D_00237938.turn > 0x10000) {
            D_00237938.turn -= 0x10000;
        }
    }
    if (D_00239834->pressed & 0x30) {
        MsgPlaySound(1);
        if (!(D_00237938.page & 1)) {
            if (D_00239834->pressed & 0x20) {
                D_00237938.choice = Zero(D_00237938.page++, D_00237938.choice - 4, D_00237938.choice + 4);
                D_00237938.spin += 8224.0f;
            } else {
                if (D_00237938.choice < 4) {
                    D_00237938.choice = Zero(D_00237938.page, D_00237938.choice - 2, D_00237938.choice + 2) & 3;
                } else {
                    D_00237938.choice = Zero(D_00237938.page, D_00237938.choice - 2, D_00237938.choice + 2) | 4;
                }
                D_00237938.page--;
                D_00237938.spin += -24544.0f;
            }
        } else {
            if (D_00239834->pressed & 0x20) {
                if (D_00237938.choice < 4) {
                    D_00237938.choice = One(D_00237938.page, D_00237938.choice - 2, D_00237938.choice + 2) & 3;
                } else {
                    D_00237938.choice = One(D_00237938.page, D_00237938.choice - 2, D_00237938.choice + 2) | 4;
                }
                D_00237938.page++;
                D_00237938.spin += 24544.0f;
            } else {
                D_00237938.choice = One(D_00237938.page--, D_00237938.choice + 4, D_00237938.choice - 4);
                D_00237938.spin += -8224.0f;
            }
        }
        D_00237938.page &= 3;
        if (D_00237938.spin > 0x10000) {
            D_00237938.spin -= 0x10000;
        } else if (D_00237938.spin < -0x10000) {
            D_00237938.spin += 0x10000;
        }
    }
    D_00237938.choice &= 7;
    if (D_00239834->pressed & 4) {
        MsgPlaySound(2);
        switch (D_00237938.page) {
        case 0:
            D_00237938.base = 0;
            break;
        case 1:
            D_00237938.base = 0x2020;
            break;
        case 2:
            D_00237938.base = 0x8000;
            break;
        case 3:
            D_00237938.base = -0x5FE0;
            break;
        }
        if (D_00237938.page < 2) {
            D_00237938.unk28 = D_00237938.choice << 14;
        } else {
            D_00237938.unk28 = ((D_00237938.choice - 2) & 3) << 14;
        }
        D_00237938.turn = 0;
        D_00237938.spin = 0;
        D_002397EC = D_002425C8[D_00237938.choice] << 12;
    }
}
