/* score 6304: a compiling draft from the disc's code, not yet worked on. */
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

s32 __extendsfdf2(f32);                             /* extern */
s32 cos(s32);                                       /* extern */
s32 dpmul(s32, s64);                                /* extern */
f32 dptofp(s32);                                    /* extern */
s32 litodp(s32, s32);                               /* extern */
s32 sin(s32);                                       /* extern */
extern s64 D_003FDAE8;

void func_00266568(void *arg0, void *arg1, s32 arg2, void *arg3) {
    f32 temp_f0;
    f32 temp_f0_2;
    f32 temp_f10;
    f32 temp_f11;
    f32 temp_f1;
    f32 temp_f1_2;
    f32 temp_f21;
    f32 temp_f22;
    f32 temp_f23;
    f32 temp_f2;
    f32 temp_f2_2;
    f32 temp_f2_3;
    f32 temp_f3;
    f32 temp_f3_2;
    f32 temp_f3_3;
    f32 temp_f4;
    f32 temp_f4_2;
    f32 temp_f4_3;
    f32 temp_f4_4;
    f32 temp_f5;
    f32 temp_f5_2;
    f32 temp_f6;
    f32 temp_f6_2;
    f32 temp_f7;
    f32 temp_f7_2;
    f32 temp_f9;
    f32 var_f8;
    f32 var_f9;
    s32 temp_a0;
    s32 temp_a2;
    s32 temp_s4;
    s32 var_a2;
    s32 var_a3;
    s32 var_t0;
    s32 var_t2;
    s32 var_t3;
    s32 var_t4;
    void *temp_s1;
    void *temp_s2;

    temp_a2 = arg2 * 0x14;
    temp_s4 = M2C_ERROR(0);
    temp_s1 = M2C_FIELD(arg0, void **, 0);
    temp_f5 = M2C_FIELD(temp_s1, f32 *, 0xC);
    temp_s2 = M2C_FIELD(temp_s1, s32 *, 0x1C) + temp_a2;
    temp_f4 = M2C_FIELD(temp_s1, f32 *, 0x10);
    temp_f22 = (f32) M2C_FIELD(temp_s2, s16 *, 0) * temp_f5;
    temp_f23 = (f32) M2C_FIELD(temp_s2, s16 *, 2) * temp_f4;
    if ((M2C_FIELD(arg0, s32 *, 8) & 1) && (temp_a0 = M2C_FIELD(temp_s1, s32 *, 0x14), (temp_a0 != 0))) {
        temp_f0 = dptofp(dpmul(dpmul(litodp(temp_a0, temp_a2), D_003FDAE8), 0xFBC0 << 0x2E));
        temp_f21 = dptofp(cos(__extendsfdf2(temp_f0)));
        temp_f0_2 = dptofp(sin(__extendsfdf2(temp_f0)));
        temp_f10 = M2C_FIELD(arg1, f32 *, 0);
        temp_f11 = M2C_FIELD(arg1, f32 *, 4);
        temp_f1 = -((f32) M2C_FIELD(temp_s2, s16 *, 6) * M2C_FIELD(temp_s1, f32 *, 0x10));
        temp_f3 = -((f32) M2C_FIELD(temp_s2, s16 *, 4) * M2C_FIELD(temp_s1, f32 *, 0xC));
        temp_f4_2 = temp_f1 + temp_f23;
        temp_f2 = temp_f3 + temp_f22;
        temp_f5_2 = temp_f3 * temp_f21;
        temp_f6 = temp_f4_2 * temp_f0_2;
        temp_f7 = temp_f2 * temp_f0_2;
        temp_f9 = temp_f1 * temp_f21;
        temp_f2_2 = temp_f2 * temp_f21;
        temp_f1_2 = temp_f1 * temp_f0_2;
        temp_f3_2 = temp_f3 * temp_f0_2;
        temp_f4_3 = temp_f4_2 * temp_f21;
        var_t2 = (s32) ((f32) ((s32) (temp_f5_2 - temp_f1_2) & 0xFFFF) + temp_f10) & 0xFFFF;
        var_t4 = (s32) ((f32) ((s32) (temp_f2_2 - temp_f1_2) & 0xFFFF) + temp_f10) & 0xFFFF;
        var_a2 = (s32) ((f32) ((s32) (temp_f2_2 - temp_f6) & 0xFFFF) + temp_f10) & 0xFFFF;
        var_f8 = (f32) ((s32) ((f32) ((s32) (temp_f5_2 - temp_f6) & 0xFFFF) + temp_f10) & 0xFFFF);
        var_a3 = (s32) ((f32) ((s32) (temp_f3_2 + temp_f9) & 0xFFFF) + temp_f11) & 0xFFFF;
        var_t3 = (s32) ((f32) ((s32) (temp_f3_2 + temp_f4_3) & 0xFFFF) + temp_f11) & 0xFFFF;
        var_f9 = (f32) ((s32) ((f32) ((s32) (temp_f7 + temp_f9) & 0xFFFF) + temp_f11) & 0xFFFF);
        var_t0 = (s32) ((f32) ((s32) (temp_f7 + temp_f4_3) & 0xFFFF) + temp_f11) & 0xFFFF;
    } else {
        var_t2 = (s32) (M2C_FIELD(arg1, f32 *, 0) - ((f32) M2C_FIELD(temp_s2, s16 *, 4) * temp_f5)) & 0xFFFF;
        var_a3 = (s32) (M2C_FIELD(arg1, f32 *, 4) - ((f32) M2C_FIELD(temp_s2, s16 *, 6) * temp_f4)) & 0xFFFF;
        var_f8 = (f32) var_t2;
        var_f9 = (f32) var_a3;
        var_a2 = (s32) (var_f8 + temp_f22) & 0xFFFF;
        var_t0 = (s32) (var_f9 + temp_f23) & 0xFFFF;
        var_t4 = var_a2;
        var_t3 = var_t0;
    }
    temp_f4_4 = M2C_FIELD(arg1, f32 *, 8);
    temp_f7_2 = (f32) M2C_FIELD(temp_s2, s16 *, 0xE) * 0.00392157f;
    M2C_FIELD(arg3, f32 *, 0) = (f32) var_t2;
    temp_f2_3 = (f32) M2C_FIELD(temp_s2, s16 *, 8) * 0.00392157f;
    M2C_FIELD(arg3, f32 *, 4) = (f32) var_a3;
    temp_f3_3 = (f32) M2C_FIELD(temp_s2, s16 *, 0xA) * 0.00392157f;
    M2C_FIELD(arg3, f32 *, 0x18) = var_f8;
    temp_f6_2 = (f32) M2C_FIELD(temp_s2, s16 *, 0xC) * 0.00392157f;
    M2C_FIELD(arg3, s32 *, 0x5C) = temp_s4;
    M2C_FIELD(arg3, s32 *, 0x14) = temp_s4;
    M2C_FIELD(arg3, s32 *, 0x2C) = temp_s4;
    M2C_FIELD(arg3, s32 *, 0x44) = temp_s4;
    M2C_FIELD(arg3, f32 *, 0x24) = temp_f2_3;
    M2C_FIELD(arg3, f32 *, 0x34) = var_f9;
    M2C_FIELD(arg3, f32 *, 0x40) = temp_f3_3;
    M2C_FIELD(arg3, f32 *, 0x1C) = (f32) var_t3;
    M2C_FIELD(arg3, f32 *, 0x30) = (f32) var_t4;
    M2C_FIELD(arg3, f32 *, 0x48) = (f32) var_a2;
    M2C_FIELD(arg3, f32 *, 0x4C) = (f32) var_t0;
    M2C_FIELD(arg3, f32 *, 0x50) = temp_f4_4;
    M2C_FIELD(arg3, f32 *, 0x54) = temp_f6_2;
    M2C_FIELD(arg3, f32 *, 0x58) = temp_f7_2;
    M2C_FIELD(arg3, f32 *, 8) = temp_f4_4;
    M2C_FIELD(arg3, f32 *, 0xC) = temp_f2_3;
    M2C_FIELD(arg3, f32 *, 0x10) = temp_f3_3;
    M2C_FIELD(arg3, f32 *, 0x20) = temp_f4_4;
    M2C_FIELD(arg3, f32 *, 0x28) = temp_f7_2;
    M2C_FIELD(arg3, f32 *, 0x38) = temp_f4_4;
    M2C_FIELD(arg3, f32 *, 0x3C) = temp_f6_2;
}
