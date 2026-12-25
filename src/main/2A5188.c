#include "common.h"

extern void Exit(s32);
extern s32 *func_0029A298();

s32 func_002A5188(void) {
    return 0x1;
}

s32 func_002A5190(s32 arg0, s32 arg1) {
    if (arg0 == 1) {
        Exit(arg1);
    }
    return 0;
}

s32 func_002A51B8(void) {
    *func_0029A298() = 5;
    return -1;
}

s32 func_002A51E0(void) {
    *func_0029A298() = 5;
    return -1;
}
