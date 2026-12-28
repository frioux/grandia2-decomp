#include "common.h"

extern s32 *mapWallList;
extern s32 D_00246DDC;
extern s32 D_00246DD8;

s32 *func_001DB7F8(s32 *arg0) {
    *arg0 = 0;
    mapWallList = arg0;
    return (s32 *) (((u8 *) arg0) + 0x400);
}

void func_001DB810(void) {
    s32 temp_new;
    temp_new = D_00246DDC;
    *mapWallList = 0;
    D_00246DD8 = temp_new;
}
