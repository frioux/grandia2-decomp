/* Parked: score 11531. m2c draft made to compile (levers only), not yet worked on by hand. */
#include "common.h"

extern s32 D_00161B18;
extern s32 D_00168380;
extern s32 D_001684C0;
extern s32 D_16FF50;
extern s32 *UnitPartPosition();
extern s32 func_0010BAF0();
extern s32 func_0010E080();
extern s32 func_00118B08();

void func_00136FA8(void) {
    u8 sp[112];
    f32 sp0;
    f32 sp4;
    f32 sp10;
    f32 sp14;
    f32 sp18;
    f32 sp1C;
    f32 sp20;
    f32 sp24;
    f32 sp28;
    f32 sp2C;
    f32 sp30;
    f32 sp34;
    s32 sp38;
    s32 sp3C;
    f32 temp_f0;
    f32 temp_f1;
    f32 temp_f1_2;
    f32 temp_f20;
    f32 temp_f2;
    f32 temp_f7;
    f32 temp_f8;
    f32 var_f20;
    s32 *var_s1;
    s32 *var_s3;
    s32 temp_a1;
    s32 temp_s0;
    s32 var_s0;
    s32 var_v0;
    s32 var_s2;
    u8 *temp_a1_2;
    u8 *temp_v0;
    var_s3 = &D_16FF50;
    var_s2 = 0;
    var_v0 = D_16FF50;
    loop_1:
    if (((var_v0 >= 0) && ((temp_s0 = var_s2 * 0x254, temp_v0 = (&D_00161B18) + temp_s0, temp_f1 = *((f32 *) (((u8 *) temp_v0) + 0xC)), temp_f1 > 0.0f))) && ((*((s32 *) (((u8 *) temp_v0) + 8))) & 1)) {
        (*((s32 (**)()) 0x1009F4))(0, (((s32) (temp_f1 * 255.0f)) << 0x18) | 0xFFFFFF);
        func_0010E080(0, UnitPartPosition(var_s2, 1), sp);
        temp_f8 = sp0 - 41.0f;
        temp_f7 = sp4 + 48.0f;
        sp0 = temp_f8;
        sp4 = temp_f7;
        if (((*((s32 *) (((u8 *) var_s3) + 4))) > 0) || ((*((s32 *) (((u8 *) var_s3) + 0x18))) > 0)) {
            temp_a1 = *((s32 *) (((u8 *) (temp_s0 + (&D_00161B18))) + 0x130));
            temp_f20 = (-1.0f) / ((((f32) var_s2) * 0.01f) + (-2.4f));
            sp20 = 0.0f;
            sp24 = 0.71875f;
            sp2C = 0.80859375f;
            sp1C = temp_f7 + 24.0f;
            temp_f1_2 = ((((f32) (temp_a1 - (*((s32 *) (((u8 *) var_s3) + 8))))) / ((f32) temp_a1)) * 76.0f) + 4.0f;
            sp14 = temp_f7;
            sp10 = temp_f8;
            sp18 = temp_f8 + temp_f1_2;
            sp28 = temp_f1_2 * 0.00390625f;
            (*((s32 (**)()) 0x100600))(&sp10, temp_a1, temp_f20);
            temp_f2 = *((f32 *) (((u8 *) var_s3) + 0x10));
            if ((sp18 - sp0) < temp_f2) {
                sp24 = 0.8125f;
                sp2C = 0.90234375f;
                sp20 = temp_f2 * 0.00390625f;
                sp10 = sp0 + temp_f2;
                (*((s32 (**)()) 0x100600))(&sp10, *((s32 *) (&temp_f20)));
            }
            sp24 = 0.90625f;
            sp2C = 0.99609375f;
            sp20 = (*((f32 *) (((u8 *) var_s3) + 0x10))) * 0.00390625f;
            sp28 = 0.328125f;
            sp10 = sp0 + (*((f32 *) (((u8 *) var_s3) + 0x10)));
            sp18 = sp0 + 84.0f;
            (*((s32 (**)()) 0x100600))(&sp10, *((s32 *) (&temp_f20)));
        }
        if ((*((s32 *) (((u8 *) var_s3) + 0))) >= 2) {
            sp38 = 0;
            temp_f0 = 1.0f - (*((f32 *) (((u8 *) var_s3) + 0xC)));
            sp3C = 0;
            sp30 = ((temp_f0 * temp_f0) * 4.0f) + 1.0f;
            sp34 = (*((f32 *) (((u8 *) var_s3) + 0xC))) * ((*((f32 (**)()) 0x100A44))((*((s32 *) (((u8 *) var_s3) + 0x14))) << 0xC) + 1.0f);
            var_s0 = func_0010BAF0(*((s32 *) (((u8 *) var_s3) + 0)), (s32 *) (sp + 0x50));
            var_f20 = sp0 - (((((f32) (8 - var_s0)) * 16.0f) * sp30) * 0.5f);
            if (var_s0 < 8) {
                var_s2 += 1;
                var_s1 = var_s3 + 0x1C;
                do {
                    temp_a1_2 = (((s32 *) (sp + 0x50))[var_s0] << 5) + (&D_00168380);
                    var_s0 += 1;
                    func_00118B08(&sp30, temp_a1_2, var_f20, sp4 - 12.0f, 0.41666666f, sp34);
                    var_f20 += sp30 * 16.0f;
                }
                while (var_s0 < 8);
            } else {
                var_s2 += 1;
                var_s1 = var_s3 + 0x1C;
            }
            sp34 = *((f32 *) (((u8 *) var_s3) + 0xC));
            func_00118B08(&sp30, &D_001684C0, var_f20 + 8.0f, sp4 - 12.0f, 0.41666666f);
        } else {
            goto block_16;
        }
    } else {
        block_16:
        var_s2 += 1;
        var_s1 = var_s3 + 0x1C;
    }
    var_s3 = var_s1;
    if (((s32) var_s2) < 0xC) {
        var_v0 = *var_s3;
        goto loop_1;
    }
}
