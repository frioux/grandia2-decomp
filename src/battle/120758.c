#include "common.h"

extern s32 D_16D4E8;
extern f32 D_0016D6E8;

void func_00120758(void) {
    s32 *var_s0;
    f32 temp_f0;
    f32 temp_f1;
    s32 var_s1;
    var_s1 = 0;
    var_s0 = &D_16D4E8;
    do {
        if ((*((s32 *) (((u8 *) var_s0) + 0))) != 0) {
            (*((s32 (**)(s32)) (((u8 *) var_s0) + 0x18)))(var_s1);
        }
        var_s1 += 1;
        var_s0 += 8;
    }
    while (var_s1 < 0x10);
    temp_f1 = D_0016D6E8;
    if (temp_f1 > 0.0f) {
        temp_f0 = temp_f1 - 0.0625f;
        D_0016D6E8 = temp_f0;
        if (temp_f0 < 0.0f) {
            D_0016D6E8 = 0.0f;
        }
    }
}
