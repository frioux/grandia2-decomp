/* score 8190: a compiling draft from the disc's code, not yet worked on. */
#include "common.h"

/* A compiling draft: a starting point, not a match. */
#define M2C_UNK s32
#define M2C_UNK8 u8
#define M2C_UNK16 s16
#define M2C_UNK32 s32
#define M2C_UNK64 s64
#define M2C_FIELD(e, t, o) (*(t)((s8 *)(e) + (o)))
#define M2C_ERROR(x) 0
#define M2C_BITWISE(t, e) ((t)(e))

f32 func_00257DD0(s32);                             /* extern */
f32 func_0025D528(s32, f32, f32, f32, f32, f32, f32, f32, f32); /* extern */
f32 func_0025D588(f32);                             /* extern */
extern void *D_002E6BA0;

void func_0025B878(void *arg0, void *arg1, s32 arg2) {
    f32 temp_f0;
    f32 temp_f0_2;
    f32 temp_f0_3;
    f32 temp_f10;
    f32 temp_f10_2;
    f32 temp_f11;
    f32 temp_f11_2;
    f32 temp_f12;
    f32 temp_f13;
    f32 temp_f13_2;
    f32 temp_f14;
    f32 temp_f14_2;
    f32 temp_f15;
    f32 temp_f16;
    f32 temp_f16_2;
    f32 temp_f17;
    f32 temp_f17_2;
    f32 temp_f18;
    f32 temp_f18_2;
    f32 temp_f19;
    f32 temp_f19_2;
    f32 temp_f1;
    f32 temp_f20;
    f32 temp_f20_2;
    f32 temp_f21;
    f32 temp_f21_2;
    f32 temp_f22;
    f32 temp_f25;
    f32 temp_f25_10;
    f32 temp_f25_11;
    f32 temp_f25_12;
    f32 temp_f25_2;
    f32 temp_f25_3;
    f32 temp_f25_4;
    f32 temp_f25_5;
    f32 temp_f25_6;
    f32 temp_f25_7;
    f32 temp_f25_8;
    f32 temp_f25_9;
    f32 temp_f2;
    f32 temp_f2_2;
    f32 temp_f2_3;
    f32 temp_f3;
    f32 temp_f3_2;
    f32 temp_f4;
    f32 temp_f4_2;
    f32 temp_f4_3;
    f32 temp_f5;
    f32 temp_f5_2;
    f32 temp_f5_3;
    f32 temp_f6;
    f32 temp_f6_2;
    f32 temp_f7;
    f32 temp_f7_2;
    f32 temp_f8;
    f32 temp_f9;
    f32 var_f26;
    f32 var_f27;
    f32 var_f28;
    f32 var_f29;
    void *var_s0;

    var_s0 = arg0;
    temp_f20 = M2C_FIELD(arg1, f32 *, 4);
    temp_f21 = M2C_FIELD(arg1, f32 *, 8);
    temp_f22 = M2C_FIELD(arg1, f32 *, 0);
    temp_f2 = func_0025D588((temp_f20 * temp_f20) + (temp_f21 * temp_f21));
    if ((temp_f21 == 0.0f) && (temp_f20 != 0.0f)) {
        var_f29 = -1.0f;
        var_f27 = 0.0f;
        if (temp_f20 > 0.0f) {
            var_f29 = 1.0f;
        }
    } else {
        var_f29 = 0.0f;
        if (temp_f20 == 0.0f) {
            var_f27 = -1.0f;
            if (temp_f21 > 0.0f) {
                var_f27 = 1.0f;
            }
        } else {
            var_f29 = temp_f20 / temp_f2;
            var_f27 = temp_f21 / temp_f2;
        }
    }
    if ((temp_f2 == 0.0f) && (temp_f22 != 0.0f)) {
        var_f28 = -1.0f;
        var_f26 = 0.0f;
        if (temp_f22 > 0.0f) {
            var_f28 = 1.0f;
        }
    } else {
        var_f28 = 0.0f;
        if (temp_f22 == 0.0f) {
            var_f26 = -1.0f;
            if (temp_f2 > 0.0f) {
                var_f26 = 1.0f;
            }
        } else {
            var_f28 = temp_f22;
            var_f26 = temp_f2;
        }
    }
    temp_f0 = -var_f29;
    if (var_s0 == NULL) {
        var_s0 = D_002E6BA0;
    }
    temp_f25 = M2C_FIELD(var_s0, f32 *, 0x10);
    temp_f17 = M2C_FIELD(var_s0, f32 *, 0x20);
    temp_f13 = M2C_FIELD(var_s0, f32 *, 0x24);
    temp_f11 = M2C_FIELD(var_s0, f32 *, 0x28);
    temp_f25_2 = M2C_FIELD(var_s0, f32 *, 0x14);
    temp_f10 = M2C_FIELD(var_s0, f32 *, 0x2C);
    temp_f25_3 = M2C_FIELD(var_s0, f32 *, 0x18);
    temp_f2_2 = (temp_f17 * var_f27) - (temp_f25 * temp_f0);
    temp_f25_4 = M2C_FIELD(var_s0, f32 *, 0x1C);
    temp_f3 = (temp_f13 * var_f27) - (temp_f25_2 * temp_f0);
    temp_f25_5 = M2C_FIELD(var_s0, f32 *, 0);
    temp_f4 = (temp_f11 * var_f27) - (temp_f25_3 * temp_f0);
    temp_f5 = (temp_f10 * var_f27) - (temp_f25_4 * temp_f0);
    temp_f25_6 = M2C_FIELD(var_s0, f32 *, 4);
    temp_f25_7 = M2C_FIELD(var_s0, f32 *, 8);
    temp_f25_8 = M2C_FIELD(var_s0, f32 *, 0xC);
    temp_f17_2 = temp_f17 * temp_f0;
    temp_f13_2 = temp_f13 * temp_f0;
    temp_f15 = (temp_f3 * var_f26) + (temp_f25_6 * var_f28);
    temp_f12 = (temp_f4 * var_f26) + (temp_f25_7 * var_f28);
    M2C_FIELD(var_s0, f32 *, 0x10) = (f32) ((temp_f25 * var_f27) + temp_f17_2);
    temp_f16 = (temp_f5 * var_f26) + (temp_f25_8 * var_f28);
    M2C_FIELD(var_s0, f32 *, 0x20) = (f32) ((temp_f2_2 * var_f26) + (temp_f25_5 * var_f28));
    temp_f19 = (temp_f25_2 * var_f27) + temp_f13_2;
    M2C_FIELD(var_s0, f32 *, 0x24) = temp_f15;
    temp_f18 = (temp_f25_3 * var_f27) + (temp_f11 * temp_f0);
    M2C_FIELD(var_s0, f32 *, 0x28) = temp_f12;
    temp_f14 = (temp_f25_4 * var_f27) + (temp_f10 * temp_f0);
    M2C_FIELD(var_s0, f32 *, 0x2C) = temp_f16;
    M2C_FIELD(var_s0, f32 *, 0x14) = temp_f19;
    M2C_FIELD(var_s0, f32 *, 0x18) = temp_f18;
    M2C_FIELD(var_s0, f32 *, 0x1C) = temp_f14;
    M2C_FIELD(var_s0, f32 *, 0) = (f32) ((temp_f25_5 * var_f26) - (temp_f2_2 * var_f28));
    M2C_FIELD(var_s0, f32 *, 4) = (f32) ((temp_f25_6 * var_f26) - (temp_f3 * var_f28));
    M2C_FIELD(var_s0, f32 *, 8) = (f32) ((temp_f25_7 * var_f26) - (temp_f4 * var_f28));
    M2C_FIELD(var_s0, f32 *, 0xC) = (f32) ((temp_f25_8 * var_f26) - (temp_f5 * var_f28));
    temp_f20_2 = func_0025D528(arg2, temp_f12, temp_f13_2, temp_f14, temp_f15, temp_f16, temp_f17_2, temp_f18, temp_f19);
    temp_f0_2 = func_00257DD0(arg2);
    temp_f25_9 = M2C_FIELD(var_s0, f32 *, 0);
    temp_f3_2 = -var_f28;
    temp_f4_2 = M2C_FIELD(var_s0, f32 *, 0x10);
    temp_f5_2 = M2C_FIELD(var_s0, f32 *, 0x14);
    temp_f7 = M2C_FIELD(var_s0, f32 *, 0x18);
    temp_f25_10 = M2C_FIELD(var_s0, f32 *, 4);
    temp_f6 = M2C_FIELD(var_s0, f32 *, 0x1C);
    temp_f21_2 = M2C_FIELD(var_s0, f32 *, 0x20);
    temp_f19_2 = M2C_FIELD(var_s0, f32 *, 0x24);
    temp_f25_11 = M2C_FIELD(var_s0, f32 *, 8);
    temp_f9 = (temp_f25_9 * temp_f0_2) + (temp_f4_2 * temp_f20_2);
    temp_f18_2 = M2C_FIELD(var_s0, f32 *, 0x28);
    temp_f16_2 = M2C_FIELD(var_s0, f32 *, 0x2C);
    temp_f25_12 = M2C_FIELD(var_s0, f32 *, 0xC);
    temp_f8 = (temp_f25_10 * temp_f0_2) + (temp_f5_2 * temp_f20_2);
    temp_f2_3 = (temp_f25_11 * temp_f0_2) + (temp_f7 * temp_f20_2);
    temp_f1 = (temp_f25_12 * temp_f0_2) + (temp_f6 * temp_f20_2);
    temp_f4_3 = (temp_f4_2 * temp_f0_2) - (temp_f25_9 * temp_f20_2);
    temp_f5_3 = (temp_f5_2 * temp_f0_2) - (temp_f25_10 * temp_f20_2);
    temp_f7_2 = (temp_f7 * temp_f0_2) - (temp_f25_11 * temp_f20_2);
    temp_f6_2 = (temp_f6 * temp_f0_2) - (temp_f25_12 * temp_f20_2);
    temp_f0_3 = (temp_f21_2 * var_f26) + (temp_f9 * temp_f3_2);
    temp_f11_2 = (temp_f18_2 * var_f26) + (temp_f2_3 * temp_f3_2);
    temp_f10_2 = (temp_f19_2 * var_f26) + (temp_f8 * temp_f3_2);
    temp_f14_2 = (temp_f16_2 * var_f26) + (temp_f1 * temp_f3_2);
    M2C_FIELD(var_s0, f32 *, 0) = (f32) ((temp_f9 * var_f26) - (temp_f21_2 * temp_f3_2));
    M2C_FIELD(var_s0, f32 *, 0x20) = (f32) ((temp_f0_3 * var_f27) - (temp_f4_3 * var_f29));
    M2C_FIELD(var_s0, f32 *, 0x24) = (f32) ((temp_f10_2 * var_f27) - (temp_f5_3 * var_f29));
    M2C_FIELD(var_s0, f32 *, 0x28) = (f32) ((temp_f11_2 * var_f27) - (temp_f7_2 * var_f29));
    M2C_FIELD(var_s0, f32 *, 0x2C) = (f32) ((temp_f14_2 * var_f27) - (temp_f6_2 * var_f29));
    M2C_FIELD(var_s0, f32 *, 4) = (f32) ((temp_f8 * var_f26) - (temp_f19_2 * temp_f3_2));
    M2C_FIELD(var_s0, f32 *, 8) = (f32) ((temp_f2_3 * var_f26) - (temp_f18_2 * temp_f3_2));
    M2C_FIELD(var_s0, f32 *, 0xC) = (f32) ((temp_f1 * var_f26) - (temp_f16_2 * temp_f3_2));
    M2C_FIELD(var_s0, f32 *, 0x10) = (f32) ((temp_f4_3 * var_f27) + (temp_f0_3 * var_f29));
    M2C_FIELD(var_s0, f32 *, 0x14) = (f32) ((temp_f5_3 * var_f27) + (temp_f10_2 * var_f29));
    M2C_FIELD(var_s0, f32 *, 0x18) = (f32) ((temp_f7_2 * var_f27) + (temp_f11_2 * var_f29));
    M2C_FIELD(var_s0, f32 *, 0x1C) = (f32) ((temp_f6_2 * var_f27) + (temp_f14_2 * var_f29));
}
