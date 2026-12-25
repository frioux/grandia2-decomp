#include "common.h"

extern u8 *func_00179FA8(s32 index);
extern s32 D_00187B38;

u8 *func_0017B1A0(s32 index) {
    /* the original frame has 16 bytes of locals */
    s32 unused[4] __attribute__((unused));

    return func_00179FA8(index) + 0x14;
}

s32 func_0017B1C0(void) {
    return D_00187B38;
}
