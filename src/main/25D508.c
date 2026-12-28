#include "common.h"

extern char D_003FD0D8[];
extern void scePrintf(char *);
extern s32 D_002E6C38;
extern f32 sinf(f32);

void njSetWaitVsyncCount(void) {
    scePrintf(D_003FD0D8);
}

void func_0025D518(s32 value) {
    D_002E6C38 = value;
}

f32 func_0025D528(s32 x) {
    return sinf(x * 6.283184 / 65536.0);
}
