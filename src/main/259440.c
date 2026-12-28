#include "common.h"

extern u8 D_002E6E40[];
extern s32 D_002E6D28;
extern s32 *func_002745D8(s32);

u8 *func_00259440(void) {
    return D_002E6E40;
}

u32 njGetTextureNum(void) {
    s32 *p = func_002745D8(D_002E6D28);

    if (p != 0) {
        return *p;
    }
    return -1;
}
