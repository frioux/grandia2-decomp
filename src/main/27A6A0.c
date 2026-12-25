#include "common.h"

extern s32 sdFindHandle();
extern s32 sdRelease(s32);

s32 func_0027A6A0(void) {
    return 0;
}

s32 sdStop(void) {
    s32 temp_v0;

    temp_v0 = sdFindHandle();
    if (temp_v0 == 0) {
        return -3;
    }
    return sdRelease(temp_v0);
}
