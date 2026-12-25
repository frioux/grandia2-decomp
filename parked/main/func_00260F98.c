/* score 625, 9 rows differ: 112 bytes against the disc's 132. */
#include "common.h"

extern volatile u32 *D_002E70E0[];

s32 func_00260F98(s32 channel, s32 wait) {
    s32 i;

    if (wait != 0) {
        volatile u32 *reg = D_002E70E0[channel];

        while (*reg & 0x100) {
            for (i = 0x31; i >= 0; i--) {
            }
        }
        return 0;
    }
    return *D_002E70E0[channel] & 0x100;
}

