/* score 13715: a compiling draft from the disc's code, not yet worked on. */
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
M2C_UNK func_0025A3E0(void *, M2C_UNK *);           /* extern */
M2C_UNK func_0025C450(void *, void *, s64, M2C_UNK *, M2C_UNK, M2C_UNK, M2C_UNK); /* extern */
f32 func_0025D528(s32);                             /* extern */
f32 func_0025D600(s32, s64, s64, M2C_UNK *);        /* extern */
M2C_UNK func_0026D240(M2C_UNK *);                   /* extern */
f32 sqrtf(f32);                                     /* extern */
extern M2C_UNK D_002E6B08;
extern M2C_UNK D_002E6B20;
extern M2C_UNK D_002E6B60;
extern void *D_002E6BA0;
extern void *D_002E6BA4;
extern f32 D_002E6BB8;
extern f32 D_002E6BBC;
extern f32 D_002E6BC0;
extern s32 D_002E6CD0;
extern M2C_UNK D_002E6CD8;

void func_0025C5F0(void *arg0) {
    s32 second;
    s32 saved_reg_f21;
    f32 temp_f0;
    f32 temp_f0_2;
    f32 temp_f0_3;
    f32 temp_f0_4;
    f32 temp_f10;
    f32 temp_f1;
    f32 temp_f1_2;
    f32 temp_f1_3;
    f32 temp_f20;
    f32 temp_f23;
    f32 temp_f24;
    f32 temp_f25;
    f32 temp_f26;
    f32 temp_f2;
    f32 temp_f3;
    f32 temp_f4;
    f32 temp_f5;
    f32 temp_f6;
    f32 temp_f7;
    f32 temp_f8;
    f32 temp_f9;
    f32 var_f0;
    f32 var_f10;
    f32 var_f13;
    f32 var_f1;
    f32 var_f23;
    s64 temp_a1;
    s64 temp_a2;
    u32 temp_a0;

    temp_f24 = func_0025D528(-M2C_FIELD(arg0, s32 *, 0x18));
    temp_f25 = func_00257DD0(-M2C_FIELD(arg0, s32 *, 0x18));
    temp_f1 = M2C_FIELD(arg0, f32 *, 0xC);
    temp_f0 = M2C_FIELD(arg0, f32 *, 0x14);
    var_f1 = temp_f1 * temp_f1;
    temp_f20 = var_f1 + (temp_f0 * temp_f0);
    M2C_ERROR(0);
    var_f23 = saved_reg_f21;
    if (saved_reg_f21 != saved_reg_f21) {
        temp_f0_2 = sqrtf(temp_f20);
        ; /* m2c: not converted */
        var_f23 = temp_f0_2;
    }
    temp_f2 = M2C_FIELD(arg0, f32 *, 0x10);
    M2C_ERROR(0);
    if (var_f1 != var_f1) {
        var_f1 = sqrtf((temp_f2 * temp_f2) + temp_f20);
    }
    temp_f1_2 = 1.0f / var_f1;
    temp_f26 = M2C_FIELD(arg0, f32 *, 0x10) * temp_f1_2;
    temp_f23 = var_f23 * temp_f1_2;
    if (temp_f20 > 0.000001f) {
        var_f0 = saved_reg_f21;
        if (saved_reg_f21 != saved_reg_f21) {
            var_f0 = sqrtf(temp_f20);
        }
        temp_f0_3 = 1.0f / var_f0;
        var_f10 = M2C_FIELD(arg0, f32 *, 0x14) * temp_f0_3;
        var_f13 = -M2C_FIELD(arg0, f32 *, 0xC) * temp_f0_3;
    } else {
        var_f13 = 0.0f;
        var_f10 = 1.0f;
    }
    temp_f0_4 = temp_f24 * temp_f26;
    temp_f1_3 = temp_f25 * temp_f26;
    M2C_FIELD(&D_002E6B60, f32 *, 0x18) = temp_f26;
    M2C_FIELD(&D_002E6B60, s32 *, 0xC) = 0;
    M2C_FIELD(&D_002E6B60, s32 *, 0x1C) = 0;
    M2C_FIELD(&D_002E6B60, s32 *, 0x2C) = 0;
    D_002E6CD0 = 1;
    D_002E6BA0 = D_002E6BA4;
    temp_f8 = (temp_f24 * var_f13) - (temp_f1_3 * var_f10);
    temp_f9 = temp_f25 * temp_f23;
    temp_f4 = (temp_f25 * var_f10) - (temp_f0_4 * var_f13);
    temp_f6 = (temp_f24 * var_f10) + (temp_f1_3 * var_f13);
    M2C_FIELD(&D_002E6B60, f32 *, 0x24) = temp_f8;
    temp_f5 = (temp_f25 * var_f13) + (temp_f0_4 * var_f10);
    M2C_FIELD(&D_002E6B60, f32 *, 0x14) = temp_f9;
    temp_f10 = temp_f23 * var_f10;
    M2C_FIELD(&D_002E6B60, f32 *, 0) = temp_f4;
    temp_f7 = -temp_f23 * var_f13;
    M2C_FIELD(&D_002E6B60, f32 *, 4) = temp_f6;
    temp_f3 = -temp_f24 * temp_f23;
    M2C_FIELD(&D_002E6B60, f32 *, 0x20) = temp_f5;
    M2C_FIELD(&D_002E6B60, f32 *, 0x28) = temp_f10;
    M2C_FIELD(&D_002E6B60, f32 *, 8) = temp_f7;
    M2C_FIELD(&D_002E6B60, f32 *, 0x10) = temp_f3;
    M2C_FIELD(&D_002E6B60, f32 *, 0x30) = (f32) ((-M2C_FIELD(arg0, f32 *, 0) * temp_f4) + (-M2C_FIELD(arg0, f32 *, 4) * temp_f3) + (-M2C_FIELD(arg0, f32 *, 8) * temp_f5));
    M2C_FIELD(&D_002E6B60, f32 *, 0x34) = (f32) ((-M2C_FIELD(arg0, f32 *, 0) * temp_f6) + (-M2C_FIELD(arg0, f32 *, 4) * temp_f9) + (-M2C_FIELD(arg0, f32 *, 8) * temp_f8));
    M2C_FIELD(&D_002E6B60, f32 *, 0x3C) = 1.0f;
    M2C_FIELD(&D_002E6B60, f32 *, 0x38) = (f32) ((-M2C_FIELD(arg0, f32 *, 0) * temp_f7) + (-M2C_FIELD(arg0, f32 *, 4) * temp_f26) + (-M2C_FIELD(arg0, f32 *, 8) * temp_f10));
    M2C_FIELD(D_002E6BA4, s64 *, 0) = (s64) M2C_FIELD(&D_002E6CD8, s64 *, 0);
    M2C_FIELD(D_002E6BA4, s64 *, 8) = (s64) M2C_FIELD(&D_002E6CD8, s64 *, 8);
    M2C_FIELD(D_002E6BA4, s64 *, 0x10) = (s64) M2C_FIELD(&D_002E6CD8, s64 *, 0x10);
    M2C_FIELD(D_002E6BA4, s64 *, 0x18) = (s64) M2C_FIELD(&D_002E6CD8, s64 *, 0x18);
    M2C_FIELD(D_002E6BA4, s64 *, 0x20) = (s64) M2C_FIELD(&D_002E6CD8, s64 *, 0x20);
    M2C_FIELD(D_002E6BA4, s64 *, 0x28) = (s64) M2C_FIELD(&D_002E6CD8, s64 *, 0x28);
    M2C_FIELD(D_002E6BA4, s64 *, 0x30) = (s64) M2C_FIELD(&D_002E6CD8, s64 *, 0x30);
    M2C_FIELD(D_002E6BA4, s64 *, 0x38) = (s64) M2C_FIELD(&D_002E6CD8, s64 *, 0x38);
    func_0025C450(D_002E6BA4, D_002E6BA4, M2C_FIELD(&D_002E6CD8, s64 *, 0x28), &D_002E6CD8, 0xBF800000, 0xBF800000, 0x3F800000);
    func_0025A3E0(D_002E6BA4, &D_002E6B60);
    M2C_FIELD(&D_002E6B20, s64 *, 0) = (s64) M2C_FIELD(D_002E6BA4, s64 *, 0);
    M2C_FIELD(&D_002E6B20, s64 *, 8) = (s64) M2C_FIELD(D_002E6BA4, s64 *, 8);
    M2C_FIELD(&D_002E6B20, s64 *, 0x10) = (s64) M2C_FIELD(D_002E6BA4, s64 *, 0x10);
    temp_a2 = M2C_FIELD(D_002E6BA4, s64 *, 0x28);
    M2C_FIELD(&D_002E6B20, s64 *, 0x18) = (s64) M2C_FIELD(D_002E6BA4, s64 *, 0x18);
    M2C_FIELD(&D_002E6B20, s64 *, 0x20) = (s64) M2C_FIELD(D_002E6BA4, s64 *, 0x20);
    M2C_FIELD(&D_002E6B20, s64 *, 0x28) = temp_a2;
    temp_a1 = M2C_FIELD(D_002E6BA4, s64 *, 0x38);
    M2C_FIELD(&D_002E6B20, s64 *, 0x30) = (s64) M2C_FIELD(D_002E6BA4, s64 *, 0x30);
    M2C_FIELD(&D_002E6B20, s64 *, 0x38) = temp_a1;
    temp_a0 = M2C_FIELD(arg0, u32 *, 0x1C);
    M2C_FIELD(&D_002E6B08, f32 *, 0) = (f32) ((M2C_FIELD(&D_002E6B08, f32 *, 4) / D_002E6BC0) / (2.0f * func_0025D600((s32) (temp_a0 + (temp_a0 >> 0x1F)) >> 1, temp_a1, temp_a2, &D_002E6B20)));
    D_002E6BBC = -M2C_FIELD(arg0, f32 *, 0x24);
    D_002E6BB8 = -M2C_FIELD(arg0, f32 *, 0x20);
    func_0026D240(&D_002E6B08);
}
