#include "common.h"

extern char D_003FC278[];
extern void scePrintf(char *);
extern char D_003FC290[];
extern s32 D_002E6BD8;
extern s32 D_002E7150;
extern f32 cosf(f32);

void njColorClampMode(void) {
    scePrintf(D_003FC278);
}

void njCombination(void) {
    scePrintf(D_003FC290);
}

void func_00257D98(s32 arg0) {
    if (arg0 & 0x40000000) {
        D_002E7150 ^= arg0 & 0x3FF00000;
        return;
    }
    D_002E6BD8 = arg0;
}

f32 func_00257DD0(s32 x) {
    return cosf(x * 6.283184 / 65536.0);
}
