#include "common.h"

extern void func_00288CC8(s32 *);
extern s32 func_0028B918(s32);
extern s32 D_003F8CDC;
extern s32 D_003F8D6C;
extern void *D_003F8E04;
extern void *D_003F8E08;
extern void *D_003F8E0C;
extern s32 D_00400188;
extern s32 D_004001A8;

s32 func_0028D7A0(s32 arg0) {
    s32 temp_v0;
    void *var_s0;

    if (D_003F8D6C == 3) {
        if (D_003F8CDC != 0) {
            func_00288CC8(&D_00400188);
            D_003F8CDC = 0;
        }
    }
    switch (D_003F8D6C) {                           
    case 3:
        var_s0 = D_003F8E04;
        break;
    case 1:
        var_s0 = D_003F8E08;
        break;
    case 2:
        var_s0 = D_003F8E0C;
        break;
    default:
        var_s0 = D_003F8E04;
        func_00288CC8(&D_004001A8);
        break;
    }
    temp_v0 = func_0028B918(arg0);
    if (temp_v0 != 0) {
        *(s32 *)((u8 *)(var_s0) + 0x28) = 1;
    }
    return temp_v0;
}
