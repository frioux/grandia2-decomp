#include "common.h"

extern s32 func_0028CC38(s32);
extern s32 D_003F8D08;
extern s32 D_003F8D6C;
extern s32 D_003F8D70;
extern s32 D_003F8D80;
extern s32 D_003F8DA8;
extern s32 D_003F8DB8;

void func_0028D600(void) {
    s32 temp_s0;
    s32 var_s1;
    s32 var_s2;
    if (D_003F8D08 != 0) {
        if (D_003F8D80 != 0) {
            var_s2 = (D_003F8D70 != 0) ? (3) : (2);
        } else {
            goto block_4;
        }
    } else
        if (D_003F8D6C != 3) {
        block_4:
        var_s2 = 1;
    } else {
        var_s2 = (D_003F8D80 != 0) ? (D_003F8D6C) : (2);
    }
    var_s1 = 0;
    if (var_s2 > 0) {
        do {
            temp_s0 = var_s1 * 4;
            var_s1 += 1;
            *((s32 *) (temp_s0 + ((u8 *) (&D_003F8DA8)))) = func_0028CC38(0x10);
            func_0028CC38(1);
            *((s32 *) (temp_s0 + ((u8 *) (&D_003F8DB8)))) = func_0028CC38(0x10);
            func_0028CC38(1);
        }
        while (var_s1 < var_s2);
    }
}
