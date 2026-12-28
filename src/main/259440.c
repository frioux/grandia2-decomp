#include "common.h"

extern u8 D_002E6E40[];
extern s32 njCurrentTextureNum;
extern s32 *func_002745D8(s32);

u8 *func_00259440(void) {
    return D_002E6E40;
}

u32 njGetTextureNum(void) {
    s32 *p = func_002745D8(njCurrentTextureNum);

    if (p != 0) {
        return *p;
    }
    return -1;
}
