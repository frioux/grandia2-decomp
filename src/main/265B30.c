#include "common.h"

extern void func_00265AE8(void *, s32, s32);
extern f32 njConstantMaterial[];

void func_00265B30(void *arg0, s32 arg1) {
    s32 temp_s3;
    s32 var_s1;
    void *var_s0;

    if (arg1 != 0) {
        temp_s3 = arg1 - 2;
        var_s1 = 0;
        if (temp_s3 >= 0) {
            var_s0 = arg0;
            do {
                if (!((*(f32 *)((u8 *)((*(void **)((u8 *)(var_s0) + 0))) + 0x1C)) <= (*(f32 *)((u8 *)((*(void **)((u8 *)(var_s0) + 4))) + 0x1C)))) {
                    func_00265AE8(arg0, var_s1, arg1);
                }
                var_s1 += 1;
                var_s0 += 4;
            } while (temp_s3 >= var_s1);
        }
    }
}

s32 func_00265BC8(u8 *r, u8 *g, u8 *b, u8 *a) {
    *r = njConstantMaterial[1] * 255.0f;
    *g = njConstantMaterial[2] * 255.0f;
    *b = njConstantMaterial[3] * 255.0f;
    if (0.0f < njConstantMaterial[0]) {
        *a = njConstantMaterial[0] * 128.0f;
    } else {
        *a = 0;
    }
    return 1;
}
