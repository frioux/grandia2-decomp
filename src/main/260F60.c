#include "common.h"

extern s32 func_0027C250();
extern s32 D_820BB0;

void func_00260F60(s32 arg0) {
    *((s32 *) ((arg0 * 4) + ((u8 *) (&D_820BB0)))) = func_0027C250();
}

extern volatile u32 *D_002E70E0[];

s32 func_00260F98(s32 channel, s32 wait) {
    s32 i;

    if (wait != 0) {
        volatile u32 *reg = D_002E70E0[channel];

        if (*reg & 0x100) {
            do {
                for (i = 0x31; i >= 0; i--) {
                }
            } while (*reg & 0x100);
        }
    } else {
        return *D_002E70E0[channel] & 0x100;
    }
    return 0;
}
