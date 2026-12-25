#include "common.h"

extern void func_00288CC8(s32 *, s32);
extern void func_0028E178(s32, s32);
extern void func_0028E290(s32, s32, s32);
extern s32 D_003F8BC4;
extern s32 D_003F8BD0;
extern s32 D_003F8BDC;
extern s32 D_003F8CDC;
extern s32 D_003F8D6C;
extern s32 D_003FFE18;

void func_00288AE0(s32 arg0) {
    if (D_003F8CDC != 0) {
        func_00288CC8(&D_003FFE18, arg0);
    } else if (D_003F8D6C == 3) {
        func_0028E178(D_003F8BC4, arg0 - 1);
    } else {
        func_0028E290(D_003F8BD0, D_003F8BDC, arg0 - 1);
    }
    D_003F8CDC = 0;
}
