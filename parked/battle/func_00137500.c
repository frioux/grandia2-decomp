/* Parked: score 6015. m2c draft made to compile (levers only), not yet worked on by hand. */
#include "common.h"

extern s32 D_00165648;
extern s32 D_16F954;
extern s32 D_16F950;
extern s32 func_0010E080();

void func_00137500(void) {
    f32 *temp_a0;
    f32 temp_f0;
    f32 temp_f0_2;
    f32 temp_f0_3;
    f32 temp_f0_4;
    f32 temp_f12;
    f32 temp_f1;
    f32 temp_f20;
    f32 temp_f21;
    f32 temp_f23;
    f32 temp_f24;
    f32 temp_f3;
    f32 var_f0;
    f32 var_f1;
    f32 var_f1_2;
    f32 var_f22;
    f32 var_f23;
    f32 var_f24;
    f32 var_f25;
    s32 *temp_a2;
    s32 *var_s0;
    s32 *var_s3;
    s32 temp_a1;
    s32 temp_v0;
    s32 var_a0;
    s32 var_s1;
    s32 var_s2;
    s32 var_s4;
    s32 var_s5;
    s32 var_v0;
    s32 var_v0_2;
    u8 *temp_v1;
    s16 temp_new;
    var_s5 = 0;
    var_s0 = &D_16F950;
    temp_new = var_s5 + 1;
    do {
        temp_a1 = *((s32 *) (((u8 *) var_s0) + 0));
        if (temp_a1 != 0) {
            var_a0 = *((s32 *) (((u8 *) var_s0) + 4));
            var_v0 = temp_a1 & 0x1000;
            if (var_a0 < 0) {
                var_s4 = temp_new;
                if (D_00165648 == 0xC) {
                    *((s32 *) (((u8 *) var_s0) + 4)) = 0;
                    var_a0 = 0;
                    var_v0 = temp_a1 & 0x1000;
                    goto block_5;
                }
                goto block_48;
            }
            block_5:
            if (var_v0 != 0) {
                if ((var_a0 < 0x18) && (var_a0 & 1)) {
                    temp_v0 = var_a0 & 0xFC;
                    if (var_a0 & 2) {
                        var_f1 = (*((f32 *) (((u8 *) var_s0) + 0x18))) + (((24.0f - ((f32) temp_v0)) / 24.0f) * 16.0f);
                    } else {
                        var_f1 = (*((f32 *) (((u8 *) var_s0) + 0x18))) - (((24.0f - ((f32) temp_v0)) / 24.0f) * 16.0f);
                    }
                    *((f32 *) (((u8 *) var_s0) + 0x18)) = var_f1;
                }
                var_v0_2 = var_a0;
                var_v0_2 += 1;
                if (var_a0 >= 0x21) {
                    var_f0 = (((f32) (var_a0 - 0x20)) * 0.015625f) + 2.0f;
                    goto block_21;
                }
            } else {
                if (temp_a1 & 0x2000) {
                    if (var_a0 < 0x20) {
                        temp_f0 = (*((f32 (**)()) 0x100A44))(var_a0 << 9, temp_a1, temp_a1);
                        temp_f1 = 1.0f - temp_f0;
                        *((f32 *) (((u8 *) var_s0) + 0x18)) = (f32) ((-48.0f) - (temp_f0 * 48.0f));
                        *((f32 *) (((u8 *) var_s0) + 0x1C)) = (*((f32 (**)()) 0x100598))((s32) (((1.0f - (temp_f1 * temp_f1)) * 163840.0f) + 32768.0f));
                        var_a0 = *((s32 *) (((u8 *) var_s0) + 4));
                    } else {
                        var_f0 = 1.0f - ((((f32) var_a0) - 32.0f) * 0.0078125f);
                        goto block_21;
                    }
                } else {
                    if (var_a0 < 0x1C) {
                        *((f32 *) (((u8 *) var_s0) + 0x18)) = (f32) ((*((f32 *) (((u8 *) var_s0) + 0x18))) + ((((f32) var_a0) * 0.5f) + (-10.0f)));
                    }
                    var_f0 = (((f32) var_a0) * 0.015625f) + 1.0f;
                    block_21:
                    *((f32 *) (((u8 *) var_s0) + 0x1C)) = var_f0;
                }
                var_v0_2 = var_a0 + 1;
            }
            *((s32 *) (((u8 *) var_s0) + 4)) = var_v0_2;
            if (var_v0_2 >= 0x41) {
                *((s32 *) (((u8 *) var_s0) + 0)) = 0;
            }
            var_s4 = temp_new;
            if ((*((f32 *) (((u8 *) var_s0) + 0x1C))) != 0.0f) {
                var_f23 = 0.0f;
                func_0010E080(0, var_s0 + 0xC, (f32 *) (var_s0 + 0x20));
                var_f25 = 0.0f;
                var_f24 = 0.0f;
                temp_f3 = fabsf((f32) (*((s32 *) (((u8 *) var_s0) + 8))));
                *((f32 *) (((u8 *) var_s0) + 0x24)) = (f32) ((*((f32 *) (((u8 *) var_s0) + 0x24))) + 64.0f);
                if (temp_f3 >= 1000.0f) {
                    var_f1_2 = 4.0f;
                    goto block_30;
                }
                if (temp_f3 >= 100.0f) {
                    var_f1_2 = 3.0f;
                    block_30:
                    var_f22 = ((*((f32 *) (((u8 *) var_s0) + 0x1C))) * 12.0f) * var_f1_2;
                } else {
                    temp_f0_2 = *((f32 *) (((u8 *) var_s0) + 0x1C));
                    if (temp_f3 >= 10.0f) {
                        var_f22 = 2.0f * (temp_f0_2 * 12.0f);
                    } else {
                        var_f22 = temp_f0_2 * 12.0f;
                    }
                }
                var_s2 = 0;
                var_s4 = temp_new;
                var_s3 = var_s0 + 0x30;
                var_s1 = 0;
                do {
                    if (var_s2 != var_s5) {
                        temp_a2 = var_s1 + (&D_16F954);
                        if ((*(var_s1 + (&D_16F950))) != 0) {
                            temp_v1 = (&D_16F950) + var_s1;
                            temp_a0 = var_s1 + ((&D_16F954) + 0x1C);
                            if ((*temp_a2) >= 0) {
                                temp_f21 = ((*((f32 *) (((u8 *) temp_v1) + 0x24))) + (*((f32 *) (((u8 *) temp_v1) + 0x2C)))) + (*((f32 *) (((u8 *) temp_v1) + 0x18)));
                                temp_f20 = (*temp_a0) + (*((f32 *) (((u8 *) temp_v1) + 0x28)));
                                temp_f0_3 = ((((*((f32 *) (((u8 *) var_s0) + 0x24))) + (*((f32 *) (((u8 *) var_s0) + 0x2C)))) + (*((f32 *) (((u8 *) var_s0) + 0x18)))) - temp_f21) * (((*((f32 *) (((u8 *) var_s0) + 0x1C))) * 24.0f) / var_f22);
                                temp_f12 = ((*((f32 *) (((u8 *) var_s0) + 0x20))) + (*((f32 *) (((u8 *) var_s0) + 0x28)))) - temp_f20;
                                if ((*((f32 (**)()) 0x100A4C))(temp_a0, temp_v1, temp_a2, temp_v1, (temp_f12 * temp_f12) + (temp_f0_3 * temp_f0_3)) < var_f22) {
                                    var_f24 += temp_f20;
                                    var_f23 += temp_f21;
                                    var_f25 += 1.0f;
                                }
                            }
                        }
                    }
                    var_s2 += 1;
                    var_s1 += 0x30;
                }
                while (var_s2 < 0x20);
                var_s5 = var_s4;
                if (var_f25 > 0.0f) {
                    temp_f24 = ((*((f32 *) (((u8 *) var_s0) + 0x20))) + (*((f32 *) (((u8 *) var_s0) + 0x28)))) - (var_f24 / var_f25);
                    temp_f23 = ((((*((f32 *) (((u8 *) var_s0) + 0x24))) + (*((f32 *) (((u8 *) var_s0) + 0x2C)))) + (*((f32 *) (((u8 *) var_s0) + 0x18)))) - (var_f23 / var_f25)) * (((*((f32 *) (((u8 *) var_s0) + 0x1C))) * 24.0f) / var_f22);
                    temp_f0_4 = (*((f32 (**)()) 0x100A4C))((temp_f24 * temp_f24) + (temp_f23 * temp_f23));
                    if (!(temp_f0_4 > 1.0f)) {
                        *((f32 *) (((u8 *) var_s0) + 0x2C)) = (f32) ((*((f32 *) (((u8 *) var_s0) + 0x2C))) - 2.0f);
                    } else {
                        *((f32 *) (((u8 *) var_s0) + 0x2C)) = (f32) ((*((f32 *) (((u8 *) var_s0) + 0x2C))) + (2.0f * (temp_f23 / temp_f0_4)));
                        *((f32 *) (((u8 *) var_s0) + 0x28)) = (f32) ((*((f32 *) (((u8 *) var_s0) + 0x28))) + (2.0f * (temp_f24 / temp_f0_4)));
                    }
                    goto block_49;
                }
            } else {
                goto block_48;
            }
        } else {
            var_s4 = temp_new;
            block_48:
            var_s3 = var_s0 + 0x30;
            block_49:
            var_s5 = var_s4;
        }
        var_s0 = var_s3;
    }
    while (var_s5 < 0x20);
}
