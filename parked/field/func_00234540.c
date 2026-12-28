/* score 240 - the 0x8000 constant lives in a register on the disc */
#include "common.h"

typedef struct {
    s32 unk0;
    s16 *code;
} S234540;

void func_00234540(S234540 *arg0, s32 arg1) {
    s16 *p;
    s32 found = 0;
    s32 op;

    if (arg0 == 0) {
        return;
    }
    p = arg0->code;
    if (p == 0) {
        return;
    }
    while ((op = *p++) != 0xFF) {
        op &= 0xFF;
        if (op >= 8) {
            if (op < 0x10) {
                if (op == 8 && (*(u16 *)p & 0x1FFF) == arg1) {
                    found = 1;
                }
                p++;
            } else if (op < 0x40) {
                p += *p + 1;
            } else {
                if (found) {
                    *(u16 *)(p - 1) |= -0x8000;
                }
                return;
            }
        }
    }
}
