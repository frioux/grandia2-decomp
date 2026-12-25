#include "common.h"

extern s32 sdFindHandle();
extern s32 sdRelease(s32);

s32 func_0027A6A0(void) {
    return 0;
}

s32 sdStop(void) {
    s32 handle;

    handle = sdFindHandle();
    if (handle == 0) {
        return -3;
    }
    return sdRelease(handle);
}
