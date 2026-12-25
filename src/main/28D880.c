#include "common.h"

extern void func_0028E178();
extern void func_0028E290(s32, s32, s32);
extern void *D_003F8B9C;
extern s32 D_003F8BC0;
extern s32 D_003F8BC8;
extern s32 D_003F8BCC;
extern s32 D_003F8BD4;
extern s32 D_003F8BD8;
extern s32 D_003F8BE0;
extern s32 D_003F8D3C;
extern s32 D_003F8D6C;

void func_0028D880(s32 arg0, s32 arg1) {
    s32 var_a0;
    s32 var_a0_2;
    s32 var_a1;
    void *temp_s0;
    temp_s0 = *((void **) (((u8 *) D_003F8B9C) + 0x40));
    if (arg1 != 0) {
        if (D_003F8D6C == 3) {
            if (D_003F8D3C == 3) {
                var_a0 = D_003F8BC8;
            } else {
                var_a0 = D_003F8BC0;
            }
            func_0028E178(var_a0, arg0 - 1);
        } else {
            if (D_003F8D3C == 3) {
                var_a0_2 = D_003F8BD4;
                var_a1 = D_003F8BE0;
            } else {
                var_a0_2 = D_003F8BCC;
                var_a1 = D_003F8BD8;
            }
            func_0028E290(var_a0_2, var_a1, arg0 - 1);
        }
    }
    if ((*((s32 *) (((u8 *) temp_s0) + 0xF8))) == 1) {
        *((s32 *) (((u8 *) temp_s0) + 0xF8)) = 2;
    }
}
