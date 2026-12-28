/* score 13329: a compiling draft from the disc's code, not yet worked on. */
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

s32 __th_get_polyvtx_buff_pt(s32, s32, s32, s32);   /* extern */
M2C_UNK func_0026B088();  /* extern */
extern s32 D_002E7184;
extern s32 D_002E7188;

void func_0026B128(void *arg0, s32 *arg1, void *arg2) {
    u8 sp[0x400];
    f32 sp0;
    f32 sp4;
    s32 sp8;
    s32 spC;
    s32 sp10;
    s32 sp14;
    s32 sp18;
    s32 sp1C;
    f32 sp20;
    f32 sp24;
    f32 sp28;
    s32 sp2C;
    s64 sp30;
    f32 temp_f0;
    f32 temp_f23;
    f32 temp_f24;
    f32 temp_f27;
    f32 var_f0;
    f32 var_f0_2;
    f32 var_f0_3;
    f32 var_f0_4;
    f32 var_f20;
    f32 var_f21;
    f32 var_f22;
    f32 var_f25;
    f32 var_f26;
    s64 var_t2;
    s32 *temp_t5;
    s32 *var_a1;
    s32 *var_s5;
    s32 temp_a0;
    s32 temp_a1;
    s32 temp_s1;
    s32 temp_s5;
    s32 temp_t1_2;
    s32 temp_v0;
    s32 temp_v0_2;
    s32 temp_v0_4;
    s32 temp_v0_5;
    s32 temp_v0_6;
    s32 temp_v0_7;
    s32 temp_v1_2;
    s32 temp_v1_4;
    s32 temp_v1_6;
    s32 var_a3;
    s32 var_a3_2;
    s32 var_a3_3;
    s32 var_s1;
    s32 var_s4;
    s32 var_s5_2;
    s32 var_s6;
    s32 var_s7;
    s32 var_v0;
    s32 var_v1;
    s32 var_v1_2;
    s32 var_v1_3;
    u16 temp_t0;
    u16 temp_t0_2;
    u16 temp_t0_3;
    u16 temp_t1;
    u16 temp_t3;
    u16 temp_v1;
    u16 var_a2;
    u16 var_s3;
    u32 temp_v0_3;
    u32 temp_v1_3;
    u32 temp_v1_5;
    void *temp_v0_8;
    void *var_s0;

    var_a1 = arg1;
    temp_t5 = var_a1;
    var_a3 = 0;
    var_s5 = NULL;
    temp_f0 = M2C_FIELD(arg2, f32 *, 0x24);
    sp24 = temp_f0;
    temp_t0 = M2C_FIELD(arg2, u16 *, 4);
    var_a2 = M2C_FIELD(arg2, u16 *, 2);
    spC = *temp_t5;
    temp_t0_2 = var_a2;
    *temp_t5 = 0;
    temp_t3 = temp_t0_2;
    M2C_FIELD(arg0, f32 *, 0x1C) = temp_f0;
    if ((temp_t0 * temp_t0_2) > 0) {
        var_a2 = (u16) M2C_FIELD(arg2, s32 *, 0x10);
        do {
            var_a1 = var_s5 + 2;
            temp_v1 = M2C_FIELD(((var_a3 * 4) + var_a2), u16 *, 2);
            var_a3 += 1;
            var_s5 = ((temp_v1 ^ spC) == 0) ? var_a1 : var_s5;
        } while (var_a3 < (temp_t0 * temp_t3));
    }
    sp1C = (s32) var_s5;
    temp_v0 = (s32) (640.0f / (f32) (temp_t0_2 * M2C_FIELD(arg2, u16 *, 0))) + 2;
    sp10 = temp_v0;
    temp_v1_2 = (s32) (480.0f / (f32) (temp_t0 * M2C_FIELD(arg2, u16 *, 0))) + 2;
    sp14 = temp_v1_2;
    temp_s5 = (s32) var_s5 * (temp_v0 * temp_v1_2);
    *temp_t5 = temp_s5;
    sp30 = 0;
    var_s5_2 = 0;
    temp_v0_2 = __th_get_polyvtx_buff_pt(temp_s5 * 0x18, (s32) var_a1, (s32) var_a2, var_a3);
    sp8 = temp_v0_2;
    temp_t1 = M2C_FIELD(arg2, u16 *, 0);
    temp_f27 = (f32) temp_t1;
    M2C_FIELD(arg0, s32 *, 4) = temp_v0_2;
    var_t2 = 0;
    sp20 = (f32) ((s32) M2C_FIELD(arg2, f32 *, 0x14) % (s32) (M2C_FIELD(arg2, u16 *, 2) * temp_t1)) - (f32) D_002E7184;
    sp18 = (s32) ((f32) ((s32) M2C_FIELD(arg2, f32 *, 0x18) % (s32) (M2C_FIELD(arg2, u16 *, 4) * temp_t1)) - (f32) D_002E7188);
    var_a3_2 = 0;
    if (sp14 > 0) {
        do {
            var_s6 = (s32) sp20;
            var_v1 = 0;
            if (sp10 > 0) {
                sp2C = var_a3_2 + 1;
                sp28 = (f32) sp18;
                var_f25 = sp28;
                do {
                    var_s3 = 0;
                    if (M2C_FIELD(arg2, u16 *, 4) != 0) {
                        var_s7 = var_v1 + 1;
                        do {
                            var_f22 = (f32) var_s6;
                            var_v1_2 = (s32) M2C_FIELD(arg2, u16 *, 2);
                            var_a3_3 = 0;
                            if ((s32) M2C_FIELD(arg2, u16 *, 2) != 0) {
                                var_f26 = var_f25 + temp_f27;
                                var_s4 = var_s3 + 1;
                                do {
                                    temp_a1 = M2C_FIELD(arg2, s32 *, 0x10);
                                    temp_t1_2 = (var_s3 * var_v1_2) + var_a3_3;
                                    temp_a0 = temp_t1_2 * 4;
        ; /* m2c: not converted */
                                    if ((temp_v0_3 >> 0x10) != spC) {
                                        var_f22 += temp_f27;
                                        var_s1 = var_a3_3 + 1;
                                        goto block_41;
                                    }
                                    temp_v1_3 = temp_v0_3 >> 8;
                                    temp_v0_4 = temp_v1_3 & 0xFF;
                                    if (temp_v0_4 >= 0) {
                                        var_f0 = (f32) temp_v0_4;
                                    } else {
                                        var_f0 = 2.0f * (f32) ((temp_v1_3 & 1) | ((u32) temp_v0_4 >> 1));
                                    }
                                    temp_f24 = var_f0 / 255.0f;
        ; /* m2c: not converted */
                                    temp_v0_5 = temp_v1_4 & 0xFF;
                                    temp_s1 = var_a3_3 + 1;
                                    if (temp_v0_5 >= 0) {
                                        var_f0_2 = (f32) temp_v0_5;
                                    } else {
                                        var_f0_2 = 2.0f * (f32) ((temp_v1_4 & 1) | ((u32) temp_v0_5 >> 1));
                                    }
                                    temp_f23 = var_f0_2 / 255.0f;
                                    if (temp_s1 < (s32) M2C_FIELD(arg2, u16 *, 2)) {
                                        temp_v1_5 = (u32) M2C_FIELD((temp_a0 + temp_a1), u32 *, 4) >> 8;
                                        temp_v0_6 = temp_v1_5 & 0xFF;
                                        if (temp_v0_6 >= 0) {
                                            var_f0_3 = (f32) temp_v0_6;
                                        } else {
                                            var_f0_3 = 2.0f * (f32) ((temp_v1_5 & 1) | ((u32) temp_v0_6 >> 1));
                                        }
                                        var_f21 = var_f0_3 / 255.0f;
                                        var_v0 = var_s4 < (s32) M2C_FIELD(arg2, u16 *, 4);
                                        if (var_f21 == 0.0f) {
                                            goto block_27;
                                        }
                                    } else {
block_27:
                                        var_f21 = 1.0f;
                                        var_v0 = var_s4 < (s32) M2C_FIELD(arg2, u16 *, 4);
                                    }
                                    if (var_v0 != 0) {
        ; /* m2c: not converted */
                                        temp_v0_7 = temp_v1_6 & 0xFF;
                                        if (temp_v0_7 >= 0) {
                                            var_f0_4 = (f32) temp_v0_7;
                                        } else {
                                            var_f0_4 = 2.0f * (f32) ((temp_v1_6 & 1) | ((u32) temp_v0_7 >> 1));
                                        }
                                        var_f20 = var_f0_4 / 255.0f;
                                        if (var_f20 == 0.0f) {
                                            var_f20 = 1.0f;
                                        }
                                    } else {
                                        var_f20 = temp_f23 + (var_f21 - temp_f24);
                                    }
                                    sp0 = var_f22;
                                    sp4 = var_f25;
                                    var_s0 = sp8 + (var_s5_2 * 0x18);
                                    sp30 = var_t2;
                                    func_0026B088(arg2, sp, &sp4, var_a3_3);
                                    var_f22 += temp_f27;
                                    M2C_FIELD(var_s0, f32 *, 0) = sp0;
                                    M2C_FIELD(var_s0, f32 *, 0xC) = (f32) (0.0f + temp_f24);
                                    M2C_FIELD(var_s0, f32 *, 4) = sp4;
                                    M2C_FIELD(var_s0, f32 *, 0x10) = (f32) (0.0f + temp_f23);
                                    sp0 = var_f22;
                                    sp4 = var_f26;
                                    func_0026B088(arg2, sp, &sp4);
                                    temp_v0_8 = var_s0 + 0x18;
                                    M2C_FIELD(var_s0, f32 *, 0x18) = sp0;
                                    temp_t0_3 = M2C_FIELD(arg2, u16 *, 4);
                                    var_v1_3 = 1;
                                    M2C_FIELD(temp_v0_8, f32 *, 0x10) = (f32) (0.0f + var_f20);
                                    M2C_FIELD(temp_v0_8, f32 *, 4) = sp4;
                                    M2C_FIELD(temp_v0_8, f32 *, 0xC) = (f32) (0.0f + var_f21);
                                    var_t2 = sp30;
                                    do {
                                        var_v1_3 -= 1;
                                        M2C_FIELD(var_s0, f32 *, 8) = sp24;
                                        M2C_FIELD(var_s0, s32 *, 0x14) = (s32) M2C_FIELD(arg2, s32 *, 0x70);
                                        var_s0 += 0x18;
                                    } while (var_v1_3 >= 0);
                                    var_s5_2 += 2;
                                    var_a3_3 = temp_s1;
                                    if (sp1C == (var_s5_2 - var_t2)) {
                                        var_s3 = temp_t0_3;
                                        var_t2 += sp1C;
                                        var_s1 = M2C_FIELD(arg2, u16 *, 2) + 1;
                                        var_s4 = temp_t0_3 + 1;
block_41:
                                        var_a3_3 = var_s1;
                                    }
                                    var_v1_2 = (s32) M2C_FIELD(arg2, u16 *, 2);
                                } while (var_a3_3 < (s32) M2C_FIELD(arg2, u16 *, 2));
                            } else {
                                var_f26 = var_f25 + temp_f27;
                                var_s4 = var_s3 + 1;
                            }
                            var_s3 = (u16) var_s4;
                            var_f25 = var_f26;
                        } while ((s32) var_s3 < (s32) M2C_FIELD(arg2, u16 *, 4));
                    } else {
                        var_s7 = var_v1 + 1;
                    }
                    var_v1 = var_s7;
                    var_s6 += M2C_FIELD(arg2, u16 *, 2) * M2C_FIELD(arg2, u16 *, 0);
                    var_f25 = sp28;
                } while (var_v1 < sp10);
            } else {
                sp2C = var_a3_2 + 1;
            }
            var_a3_2 = sp2C;
            sp18 += M2C_FIELD(arg2, u16 *, 4) * M2C_FIELD(arg2, u16 *, 0);
        } while (var_a3_2 < sp14);
    }
}
