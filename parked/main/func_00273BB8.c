/* score 5: the zero of case 10 goes to the other saved register. */
#include "common.h"

/* a GS register write: value, register number, and what else the packet needs */
typedef struct {
    u32 value;
    s32 reg;
    u64 unk8;
} Reg;

extern s32 D_002E718C;
extern s32 D_002E7190;
extern char D_003FE640[];
extern char D_003FE670[];
extern char D_003FE6A8[];
extern void scePrintf();

void func_00273BB8(Reg *reg) {
    s32 a = 0;
    u32 b = 1;
    s32 c = 0;
    s32 d = 1;
    s32 number = 0x80;

    if (D_002E718C == 8) {
        switch (D_002E7190) {
        case 6:
            break;
        case 10:
            a = b = 0;
            d = 2;
            break;
        }
    } else if (D_002E718C == 10) {
        if (D_002E7190 == 10) {
            a = 0;
            d = 2;
            c = 2;
        } else {
            scePrintf(D_003FE640, D_002E7190);
        }
    } else if (D_002E718C == 11) {
        if (D_002E7190 == 9) {
            a = 2;
            d = 2;
            c = 2;
            b = 0;
        } else {
            scePrintf(D_003FE670, D_002E7190);
        }
    } else {
        scePrintf(D_003FE6A8, D_002E718C);
    }
    reg->unk8 = 0x42;
    reg->reg = number;
    reg->value = a;
    reg->value = ((b << 6) | reg->value) | ((d << 2) | (c << 4));
}
