/* Parked: score 12679. m2c draft made to compile (levers only), not yet worked on by hand. */
#include "common.h"

extern s32 D_00168320;
extern s32 D_00168340;
extern s32 D_00168360;
extern s32 D_001684E0;
extern s32 D_001685E0;
extern s32 D_00168620;
extern s32 D_16F950;
extern s32 func_0010BAF0();
extern s32 func_0010E080();
extern s32 func_00118B08();

void func_00137A90(void) {
    u8 sp[64];
    f32 sp0;
    f32 sp4;
    s32 sp8;
    s32 spC;
    s32 *var_a1;
    f32 temp_f0;
    f32 temp_f0_2;
    f32 temp_f0_3;
    f32 temp_f1;
    f32 temp_f2;
    f32 var_f12;
    f32 var_f13;
    f32 var_f13_2;
    f32 var_f1;
    f32 var_f20;
    f32 var_f21;
    s32 *var_s1;
    s32 *var_s4;
    s32 temp_a0;
    s32 temp_a2;
    s32 temp_v0;
    s32 temp_v0_2;
    s32 temp_v1;
    s32 temp_v1_2;
    s32 temp_v1_3;
    s32 temp_v1_4;
    s32 var_a0;
    s32 var_s0;
    s32 var_s2;
    s32 var_s2_2;
    s32 var_s3;
    s32 var_v0;
    s32 var_v0_2;
    s32 var_v0_3;
    var_s3 = 0;
    var_s1 = &D_16F950;
    sp8 = 0;
    spC = 0;
    var_v0 = D_16F950;
    loop_1:
    if ((var_v0 != 0) && ((*((s32 *) (((u8 *) var_s1) + 4))) >= 0)) {
        func_0010E080(0, var_s1 + 0xC, (f32 *) (var_s1 + 0x20));
        temp_a2 = *((s32 *) (((u8 *) var_s1) + 4));
        var_s2 = (((*((s32 *) (((u8 *) var_s1) + 0))) & 0xF) <= 3) ? (0xFFE0C000) : (-1);
        *((f32 *) (((u8 *) var_s1) + 0x24)) = (f32) ((*((f32 *) (((u8 *) var_s1) + 0x24))) + 64.0f);
        if (temp_a2 >= 0x21) {
            var_s2 = (var_s2 & 0xFFFFFF) | (((s32) (((64.0f - ((f32) temp_a2)) * 0.03125f) * 255.0f)) << 0x18);
        }
        (*((s32 (**)()) 0x1009F4))(0, var_s2, temp_a2);
        if ((*((s32 *) (((u8 *) var_s1) + 0))) & 0x2000) {
            if ((*((s32 *) (((u8 *) var_s1) + 4))) < 0x20) {
                sp0 = 1.3f;
                var_f1 = *((f32 *) (((u8 *) var_s1) + 0x1C));
            } else {
                var_f1 = (*((f32 *) (((u8 *) var_s1) + 0x1C))) + 0.3f;
                sp0 = var_f1;
            }
            sp4 = var_f1;
            var_f21 = (*((f32 *) (((u8 *) var_s1) + 0x24))) + (*((f32 *) (((u8 *) var_s1) + 0x18)));
        } else {
            temp_f2 = *((f32 *) (((u8 *) var_s1) + 0x1C));
            sp4 = temp_f2;
            sp0 = temp_f2;
            var_f21 = ((*((f32 *) (((u8 *) var_s1) + 0x24))) + (*((f32 *) (((u8 *) var_s1) + 0x18)))) - (temp_f2 * 12.0f);
        }
        var_s0 = func_0010BAF0(*((s32 *) (((u8 *) var_s1) + 8)), (s32 *) (sp + 0x20));
        var_f20 = (*((f32 *) (((u8 *) var_s1) + 0x20))) - (((((f32) (8 - var_s0)) * 15.0f) * sp0) * 0.5f);
        if (var_s0 < 8) {
            var_s2_2 = var_s2 | 0xFF;
            var_s3 += 1;
            var_s4 = var_s1 + 0x30;
            do {
                func_00118B08(sp, (((s32 *) (sp + 0x20))[var_s0] << 5) + (&D_001684E0), var_f20 + (*((f32 *) (((u8 *) var_s1) + 0x28))), var_f21 + (*((f32 *) (((u8 *) var_s1) + 0x2C))), 0.45454544f);
                var_s0 += 1;
                var_f20 += sp0 * 15.0f;
            }
            while (var_s0 < 8);
        } else {
            var_s2_2 = var_s2 | 0xFF;
            var_s3 += 1;
            var_s4 = var_s1 + 0x30;
        }
        (*((s32 (**)()) 0x1009F8))(var_s2_2 | 0xFFFF00);
        temp_a0 = *((s32 *) (((u8 *) var_s1) + 0));
        temp_v1 = temp_a0 & 0xF;
        if (((u32) (temp_v1 - 2)) < 2U) {
            var_f13 = sp4 * 24.0f;
            var_a1 = (temp_v1 << 5) + (&D_001685E0);
            var_f12 = (sp0 * 15.0f) * 0.33f;
            goto block_22;
        }
        if (temp_a0 & 0x4000) {
            var_f13 = sp4 * 24.0f;
            var_a1 = &D_00168620;
            var_f12 = (sp0 * 15.0f) * 0.33f;
            block_22:
            func_00118B08(sp, var_a1, var_f20 - var_f12, var_f21 + (var_f13 * 0.5f), 0.4587156f);
        }
        var_v0_2 = (*((s32 *) (((u8 *) var_s1) + 0))) & 0x100;
        if ((*((s32 *) (((u8 *) var_s1) + 0))) & 0x200) {
            temp_v1_2 = *((s32 *) (((u8 *) var_s1) + 4));
            if (temp_v1_2 >= 0xA) {
                sp4 = 1.0f;
                sp0 = 1.0f;
            } else {
                temp_f1 = ((f32) temp_v1_2) * 0.1f;
                temp_f0 = 1.0f - temp_f1;
                sp4 = temp_f1;
                sp0 = ((temp_f0 * temp_f0) * 4.0f) + 1.0f;
            }
            func_00118B08(sp, &D_00168320, *((f32 *) (((u8 *) var_s1) + 0x20)), (*((f32 *) (((u8 *) var_s1) + 0x24))) - 48.0f, 0.45454544f, temp_f0_2);
            var_v0_2 = (*((s32 *) (((u8 *) var_s1) + 0))) & 0x100;
        }
        var_v0_3 = (*((s32 *) (((u8 *) var_s1) + 0))) & 0x800;
        if ((var_v0_2 != 0) && ((temp_v1_3 = *((s32 *) (((u8 *) var_s1) + 4)), var_v0_3 = (*((s32 *) (((u8 *) var_s1) + 0))) & 0x800, (temp_v1_3 < 5) == 0))) {
            if (temp_v1_3 < 0x18) {
                sp4 = 1.0f;
                temp_f0_2 = ((f32) (temp_v1_3 - 4)) * 0.05f;
                sp0 = temp_f0_2 * temp_f0_2;
            } else {
                sp4 = 1.0f;
                sp0 = 1.0f;
            }
            func_00118B08(sp, &D_00168340, *((f32 *) (((u8 *) var_s1) + 0x20)), *((f32 *) (((u8 *) var_s1) + 0x24)), 0.45454544f);
        } else
            if (var_v0_3 != 0) {
            temp_v0 = *((s32 *) (((u8 *) var_s1) + 4));
            temp_f0_3 = (f32) temp_v0;
            if (temp_f0_3 < 48.0f) {
                var_a0 = -1;
                if (temp_v0 >= 0x21) {
                    var_a0 = (((s32) (((48.0f - temp_f0_3) * 0.0625f) * 255.0f)) << 0x18) | 0xFFFFFF;
                }
                (*((s32 (**)()) 0x1009F8))(var_a0);
                temp_v1_4 = *((s32 *) (((u8 *) var_s1) + 4));
                sp4 = 1.0f;
                sp0 = 1.0f;
                var_f13_2 = *((f32 *) (((u8 *) var_s1) + 0x24));
                if ((temp_v1_4 < 0x18) && (temp_v1_4 & 1)) {
                    temp_v0_2 = temp_v1_4 & 0xFC;
                    if (temp_v1_4 & 2) {
                        var_f13_2 += ((24.0f - ((f32) temp_v0_2)) / 24.0f) * 32.0f;
                    } else {
                        var_f13_2 -= ((24.0f - ((f32) temp_v0_2)) / 24.0f) * 32.0f;
                    }
                }
                func_00118B08(sp, &D_00168360, *((f32 *) (((u8 *) var_s1) + 0x20)), var_f13_2, 0.45454544f);
            }
        }
    } else {
        var_s3 += 1;
        var_s4 = var_s1 + 0x30;
    }
    var_s1 = var_s4;
    if (var_s3 < 0x20) {
        var_v0 = *var_s1;
        goto loop_1;
    }
}
