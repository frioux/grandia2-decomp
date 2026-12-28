/* score 22744: a compiling draft from the disc's code, not yet worked on. */
#include "common.h"
extern s32 func_00255940();
extern s32 func_002604D8();

/* A compiling draft: a starting point, not a match. */
#define M2C_UNK s32
#define M2C_UNK8 u8
#define M2C_UNK16 s16
#define M2C_UNK32 s32
#define M2C_UNK64 s64
#define M2C_FIELD(e, t, o) (*(t)((s8 *)(e) + (o)))
#define M2C_ERROR(x) 0
#define M2C_BITWISE(t, e) ((t)(e))

s32 func_00255940();                    /* extern */
s32 func_0025FF88(M2C_UNK, s32);                    /* extern */
M2C_UNK func_00260408(s64);                         /* extern */
M2C_UNK func_002604D8();                   /* extern */
M2C_UNK func_00260530(M2C_UNK *, s32);              /* extern */
M2C_UNK func_00260590(M2C_UNK);                     /* extern */
M2C_UNK func_00260808();                            /* extern */
M2C_UNK func_00260A08(s32, M2C_UNK);                /* extern */
M2C_UNK func_00260A40();                            /* extern */
M2C_UNK func_00260A80();                            /* extern */
extern s32 D_00401870;
extern f32 D_00401874;
extern f32 D_00401878;
extern f32 D_0040187C;
extern f32 D_00401880;
extern f32 D_00401884;
extern s32 D_00401888;
extern s32 D_0040188C;
extern s32 D_00401890;
extern M2C_UNK D_40A760;
extern M2C_UNK D_40B7E0;

void func_002559C0(s32 arg0, s32 arg1, s32 arg2) {
    s32 sp0;
    s32 sp4;
    s32 sp8;
    u64 sp10;
    s64 sp18;
    u64 sp20;
    s64 sp28;
    s64 sp30;
    s32 sp38;
    s32 sp3C;
    s32 sp40;
    f32 temp_f1;
    f32 temp_f1_3;
    f32 temp_f1_4;
    f32 temp_f20;
    f32 temp_f21;
    f32 temp_f22;
    f32 temp_f23;
    f32 temp_f26;
    f32 temp_f27;
    f32 temp_f28;
    f32 temp_f29;
    f32 var_f0;
    s32 temp_a1;
    s32 temp_f1_2;
    s32 temp_s0;
    s32 temp_s0_2;
    s32 temp_s0_3;
    s32 temp_s4;
    s32 temp_v0_4;
    s32 temp_v1;
    s32 var_a2;
    s32 var_s0;
    s32 var_s3;
    s32 var_v0_3;
    s64 temp_v0_2;
    s64 temp_v0_3;
    s64 var_a0;
    s64 var_f12;
    s64 var_f12_2;
    s64 var_v0;
    s64 var_v0_2;
    u64 temp_a0;
    u64 temp_v0;
    void *temp_s1;
    void *temp_s1_10;
    void *temp_s1_11;
    void *temp_s1_12;
    void *temp_s1_13;
    void *temp_s1_14;
    void *temp_s1_15;
    void *temp_s1_16;
    void *temp_s1_17;
    void *temp_s1_18;
    void *temp_s1_19;
    void *temp_s1_20;
    void *temp_s1_21;
    void *temp_s1_22;
    void *temp_s1_23;
    void *temp_s1_24;
    void *temp_s1_25;
    void *temp_s1_26;
    void *temp_s1_2;
    void *temp_s1_3;
    void *temp_s1_4;
    void *temp_s1_5;
    void *temp_s1_6;
    void *temp_s1_7;
    void *temp_s1_8;
    void *temp_s1_9;
    void *var_s1;

    sp4 = arg1 >> 4;
    sp8 = arg2 >> 4;
    sp0 = arg0;
    if (D_00401888 != 0) {
        temp_f1 = 65536.0f - D_00401884;
        if (temp_f1 >= 0.0f) {
            var_f0 = temp_f1 + 0.5f;
        } else {
            var_f0 = temp_f1 - 0.5f;
        }
        temp_f1_2 = (s32) var_f0;
        temp_v0 = 1 << 0x20;
        sp20 = (s64) D_00401870 << 0x20;
        sp10 = temp_v0;
        temp_a0 = temp_v0 >> 0x20;
        M2C_FIELD(&D_40A760, s64 *, 0) = (s64) ((0x10000000 << 0x20) | 8);
        M2C_FIELD(&D_40A760, s64 *, 8) = 0xE;
        temp_s1 = &D_40A760 + 0x10;
        M2C_FIELD(&D_40A760, s64 *, 0x10) = (s64) ((temp_a0 << 0x10) | sp20 | (temp_a0 << 0x30));
        M2C_FIELD(temp_s1, s64 *, 8) = 0x50;
        temp_s1_2 = temp_s1 + 0x10;
        M2C_FIELD(temp_s1_2, s64 *, 8) = 0x52;
        M2C_FIELD(temp_s1, s64 *, 0x10) = (s64) (((u64) (0x10 << 0x20) >> 0x20) | (((u64) (0x10 << 0x20) >> 0x20) << 0x20));
        temp_a1 = *(s32 *)0x40B820;
        temp_s4 = (temp_f1_2 <= 0) ? 1 : temp_f1_2;
        sp18 = 0 << 0x20;
        temp_s1_3 = temp_s1_2 + 0x10;
        if (temp_a1 == 0) {
            temp_v0_2 = func_0025FF88(1, temp_a1) | 0x3A000000;
            M2C_FIELD(temp_s1_3, s64 *, 8) = 0x4E;
            M2C_FIELD(temp_s1_2, s64 *, 0x10) = temp_v0_2;
            var_s1 = temp_s1_3 + 0x10;
            if (temp_s4 > 0xFDE8) {
                var_v0 = 0x30000;
            } else {
                goto block_9;
            }
        } else {
            temp_v0_3 = func_0025FF88(1, temp_a1) | (0x9D00 << 0x11);
            M2C_FIELD(temp_s1_3, s64 *, 8) = 0x4E;
            M2C_FIELD(temp_s1_2, s64 *, 0x10) = temp_v0_3;
            var_s1 = temp_s1_3 + 0x10;
            if (temp_s4 > 0xFDE8) {
                var_v0 = 0x30000;
            } else {
block_9:
                var_v0 = 0x50000;
            }
        }
        M2C_FIELD(var_s1, s64 *, 0) = var_v0;
        M2C_FIELD(var_s1, s64 *, 8) = 0x47;
        M2C_FIELD(temp_s1_4, s64 *, 8) = 0x1A;
        temp_s1_4 = var_s1 + 0x10;
        M2C_FIELD(var_s1, s64 *, 0x10) = 1;
        temp_v1 = *(s32 *)0x40B820;
        temp_s1_5 = temp_s1_4 + 0x10;
        if (temp_v1 != 0) {
            if (temp_v1 != 1) {
                var_a0 = (0x80 << 0x20) | 0x68;
                M2C_FIELD(temp_s1_4, s64 *, 0x10) = (s64) ((0x80 << 0x20) | 0x80);
            } else {
                var_v0_2 = 0x3F;
                goto block_15;
            }
        } else {
            var_v0_2 = 0x80;
block_15:
            M2C_FIELD(temp_s1_4, s64 *, 0x10) = var_v0_2;
            var_a0 = 0x44;
        }
        M2C_FIELD(temp_s1_5, s64 *, 8) = 0x3B;
        temp_s1_6 = temp_s1_5 + 0x10;
        M2C_FIELD(temp_s1_5, s64 *, 0x10) = var_a0;
        M2C_FIELD(temp_s1_6, s64 *, 8) = 0x42;
        temp_s1_7 = temp_s1_6 + 0x10;
        M2C_FIELD(temp_s1_7, s64 *, 8) = 0x14;
        M2C_FIELD(temp_s1_6, s64 *, 0x10) = 0x60;
        func_00260408(var_a0);
        func_002604D8();
        ; /* m2c: not converted */
        func_00260808();
        var_a2 = 0;
        temp_f28 = (2048.0f - (f32) D_0040188C) + D_00401874;
        temp_f27 = (2048.0f - (f32) D_00401890) + D_00401878;
        temp_f22 = D_0040187C / (f32) arg1;
        temp_f23 = D_00401880 / (f32) arg2;
        if (sp4 > 0) {
            temp_f29 = (f32) sp8;
            sp40 = sp8 << 8;
            do {
                temp_f26 = (f32) var_a2;
                sp38 = var_a2 + 1;
                sp30 = 0;
                sp28 = (sp20 >> 0x20) | (0xA000 << 0x12);
                var_v0_3 = 0;
loop_19:
                var_s0 = 0;
                if (sp8 > 0) {
                    var_s3 = var_v0_3 * 0x10;
                    sp3C = var_v0_3 + 1;
                    do {
                        M2C_FIELD(&D_40A760, s64 *, -0x58A0) = (s64) ((0x10000000 << 0x20) | 2);
                        M2C_FIELD(&D_40A760, s64 *, 8) = 0xE;
                        temp_s1_8 = &D_40A760 + 0x10;
                        M2C_FIELD(&D_40A760, s64 *, 0x10) = (s64) ((var_s0 * 0x10) << 0x30);
                        M2C_FIELD(temp_s1_8, s64 *, 8) = 0x51;
                        temp_s1_9 = temp_s1_8 + 0x10;
                        M2C_FIELD(temp_s1_9, s64 *, 8) = 0x53;
                        var_s0 += 1;
                        M2C_FIELD(temp_s1_8, s64 *, 0x10) = 0;
                        temp_s1_10 = temp_s1_9 + 0x10;
                        M2C_FIELD(temp_s1_9, s64 *, 0x10) = (s64) ((0x08000000 << 0x20) | 0x40);
                        M2C_FIELD(temp_s1_10, s64 *, 8) = 0;
                        func_002604D8((M2C_UNK *) sp8);
        ; /* m2c: not converted */
                        func_00260808();
                        func_002604D8();
                        func_00260590(0x40);
                        func_00260808();
                        func_00260A80();
                        func_00260A08(sp0 & 0x0FFFFFFF, 0x40);
                        sp0 += 0x400;
                        func_00260A40();
                    } while (var_s0 < sp8);
                } else {
                    var_s3 = var_v0_3 * 0x10;
                    sp3C = var_v0_3 + 1;
                }
                M2C_FIELD(&D_40A760, s64 *, -0x58A0) = (s64) ((0x10000000 << 0x20) | 2);
                M2C_FIELD(&D_40A760, s64 *, 8) = 0xE;
                M2C_FIELD(temp_s1_11, s64 *, 8) = 0x3F;
                M2C_FIELD(&D_40A760, s64 *, 0x10) = 0;
                temp_s1_12 = temp_s1_11 + 0x10;
                temp_s1_13 = temp_s1_12 + 0x10;
                temp_s1_11 = &D_40A760 + 0x10;
                M2C_FIELD(temp_s1_11, s64 *, 0x10) = (s64) (sp28 | (sp30 | ((sp10 >> 0x20) << 0xE)) | (0x8500 << 0x13));
                M2C_FIELD(temp_s1_12, s64 *, 0x10) = (s64) ((0xC0AE4000 << 0x20) | 1);
                M2C_FIELD(temp_s1_12, s64 *, 8) = 6;
                M2C_FIELD(temp_s1_13, s64 *, 8) = (s64) ((((0x4134 << 0x10) | 0x1341) << 0x10) | 0x3413);
                temp_s1_14 = temp_s1_13 + 0x10;
                M2C_FIELD(temp_s1_13, s32 *, 0x10) = func_00255940(sp30, 0x3F000000);
                M2C_FIELD(temp_s1_14, s32 *, 4) = 8;
                M2C_FIELD(temp_s1_14, s32 *, 8) = 0;
                M2C_FIELD(temp_s1_14, s32 *, 0xC) = 0;
                temp_s1_15 = temp_s1_14 + 0x10;
                M2C_FIELD(temp_s1_15, s32 *, 4) = (s32) M2C_FIELD(&D_40B7E0, s32 *, 4);
                M2C_FIELD(temp_s1_15, s32 *, 8) = (s32) M2C_FIELD(&D_40B7E0, s32 *, 8);
                M2C_FIELD(temp_s1_15, s32 *, 0xC) = (s32) M2C_FIELD(&D_40B7E0, s32 *, 0xC);
                M2C_FIELD(temp_s1_14, s32 *, 0x10) = (s32) *(s32 *)0x40B7E0;
                temp_s1_16 = temp_s1_15 + 0x10;
                M2C_FIELD(temp_s1_15, s32 *, 0x10) = func_00255940(M2C_BITWISE(s64, (temp_f28 + (temp_f26 * 16.0f * temp_f22))));
                M2C_FIELD(temp_s1_16, s32 *, 4) = func_00255940(M2C_BITWISE(s64, (temp_f27 + ((f32) var_s3 * temp_f23 * temp_f29))));
                M2C_FIELD(temp_s1_16, s32 *, 8) = temp_s4;
                M2C_FIELD(temp_s1_16, s32 *, 0xC) = 0;
                temp_f1_3 = (f32) (s32) temp_f22;
                temp_s1_17 = temp_s1_16 + 0x10;
                if (temp_f22 < 0.0f) {
                    if ((-temp_f22 - temp_f1_3) == 0.0f) {
                        goto block_29;
                    }
                    goto block_28;
                }
                if ((temp_f22 - temp_f1_3) != 0.0f) {
block_28:
                    var_f12 = 0x41780000;
                } else {
block_29:
                    var_f12 = 0x41800000;
                }
                M2C_FIELD(temp_s1_16, s32 *, 0x10) = func_00255940(var_f12);
                M2C_FIELD(temp_s1_17, s32 *, 4) = 8;
                M2C_FIELD(temp_s1_17, s32 *, 8) = 0;
                M2C_FIELD(temp_s1_17, s32 *, 0xC) = 0;
                temp_s1_18 = temp_s1_17 + 0x10;
                M2C_FIELD(temp_s1_17, s32 *, 0x10) = (s32) M2C_FIELD(&D_40B7E0, s32 *, 0x10);
                M2C_FIELD(temp_s1_18, s32 *, 4) = (s32) M2C_FIELD(&D_40B7E0, s32 *, 0x14);
                M2C_FIELD(temp_s1_18, s32 *, 8) = (s32) M2C_FIELD(&D_40B7E0, s32 *, 0x18);
                M2C_FIELD(temp_s1_18, s32 *, 0xC) = (s32) M2C_FIELD(&D_40B7E0, s32 *, 0x1C);
                temp_s1_19 = temp_s1_18 + 0x10;
                M2C_FIELD(temp_s1_18, s32 *, 0x10) = func_00255940(M2C_BITWISE(s64, (temp_f21 + (temp_f22 * 16.0f))));
                temp_f21 = temp_f28 + (temp_f26 * 16.0f * temp_f22);
                temp_f20 = temp_f27 + ((f32) var_s3 * temp_f23 * temp_f29);
                M2C_FIELD(temp_s1_19, s32 *, 8) = temp_s4;
                M2C_FIELD(temp_s1_19, s32 *, 4) = temp_v0_4;
                temp_s1_20 = temp_s1_19 + 0x10;
                M2C_FIELD(temp_s1_19, s32 *, 0x10) = func_00255940(0x3F000000);
                temp_v0_4 = func_00255940(M2C_BITWISE(s64, temp_f20));
                M2C_FIELD(temp_s1_19, s32 *, 0xC) = 0;
                M2C_FIELD(temp_s1_20, s32 *, 8) = 0;
                M2C_FIELD(temp_s1_20, s32 *, 4) = sp40;
                M2C_FIELD(temp_s1_20, s32 *, 0xC) = 0;
                temp_s1_21 = temp_s1_20 + 0x10;
                M2C_FIELD(temp_s1_20, s32 *, 0x10) = (s32) M2C_FIELD(&D_40B7E0, s32 *, 0x20);
                M2C_FIELD(temp_s1_21, s32 *, 4) = (s32) M2C_FIELD(&D_40B7E0, s32 *, 0x24);
                M2C_FIELD(temp_s1_21, s32 *, 8) = (s32) M2C_FIELD(&D_40B7E0, s32 *, 0x28);
                M2C_FIELD(temp_s1_21, s32 *, 0xC) = (s32) M2C_FIELD(&D_40B7E0, s32 *, 0x2C);
                temp_s1_22 = temp_s1_21 + 0x10;
                M2C_FIELD(temp_s1_21, s32 *, 0x10) = func_00255940(M2C_BITWISE(s64, temp_f21));
                temp_s0 = func_00255940(M2C_BITWISE(s64, temp_f20));
                M2C_FIELD(temp_s1_22, s32 *, 4) = (s32) (temp_s0 + func_00255940(M2C_BITWISE(s64, (temp_f23 * 16.0f * temp_f29))));
                M2C_FIELD(temp_s1_22, s32 *, 8) = temp_s4;
                M2C_FIELD(temp_s1_22, s32 *, 0xC) = 0;
                temp_f1_4 = (f32) (s32) temp_f22;
                temp_s1_23 = temp_s1_22 + 0x10;
                if (temp_f22 < 0.0f) {
                    if ((-temp_f22 - temp_f1_4) == 0.0f) {
                        goto block_35;
                    }
                    goto block_34;
                }
                if ((temp_f22 - temp_f1_4) != 0.0f) {
block_34:
                    var_f12_2 = 0x41780000;
                } else {
block_35:
                    var_f12_2 = 0x41800000;
                }
                M2C_FIELD(temp_s1_22, s32 *, 0x10) = func_00255940(var_f12_2);
                M2C_FIELD(temp_s1_23, s32 *, 4) = sp40;
                M2C_FIELD(temp_s1_23, s32 *, 8) = 0;
                M2C_FIELD(temp_s1_23, s32 *, 0xC) = 0;
                temp_s1_24 = temp_s1_23 + 0x10;
                M2C_FIELD(temp_s1_23, s32 *, 0x10) = (s32) M2C_FIELD(&D_40B7E0, s32 *, 0x30);
                M2C_FIELD(temp_s1_24, s32 *, 4) = (s32) M2C_FIELD(&D_40B7E0, s32 *, 0x34);
                M2C_FIELD(temp_s1_24, s32 *, 8) = (s32) M2C_FIELD(&D_40B7E0, s32 *, 0x38);
                M2C_FIELD(temp_s1_24, s32 *, 0xC) = (s32) M2C_FIELD(&D_40B7E0, s32 *, 0x3C);
                temp_s1_25 = temp_s1_24 + 0x10;
                M2C_FIELD(temp_s1_24, s32 *, 0x10) = func_00255940(M2C_BITWISE(s64, (temp_f28 + (temp_f26 * 16.0f * temp_f22) + (temp_f22 * 16.0f))));
                temp_s0_2 = func_00255940(M2C_BITWISE(s64, (temp_f27 + ((f32) var_s3 * temp_f23 * temp_f29))));
                temp_s0_3 = temp_s0_2 + func_00255940(M2C_BITWISE(s64, (temp_f23 * 16.0f * temp_f29)));
                M2C_FIELD(temp_s1_25, s32 *, 8) = temp_s4;
                M2C_FIELD(temp_s1_25, s32 *, 4) = temp_s0_3;
                M2C_FIELD(temp_s1_25, s32 *, 0xC) = 0;
                func_002604D8();
        ; /* m2c: not converted */
                func_00260808();
                var_v0_3 = sp3C;
                if (var_v0_3 <= 0) {
                    goto loop_19;
                }
                var_a2 = sp38;
            } while (var_a2 < sp4);
        }
        M2C_FIELD(&D_40A760, s64 *, -0x58A0) = (s64) ((0x10000000 << 0x20) | 0x8001);
        M2C_FIELD(&D_40A760, s64 *, 8) = 0xE;
        temp_s1_26 = &D_40A760 + 0x10;
        M2C_FIELD(&D_40A760, s64 *, 0x10) = 0;
        M2C_FIELD(temp_s1_26, s64 *, 8) = 0x7F;
        func_002604D8(&D_40A760);
        ; /* m2c: not converted */
        func_00260808();
    }
}
