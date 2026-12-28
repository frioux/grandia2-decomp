/* Parked: score 14126. m2c draft made to compile (levers only), not yet worked on by hand. */
#include "common.h"

extern s32 SePlay();
extern s32 __divdf3();
extern s32 __extendsfdf2();
extern s32 __fixdfsi();
extern s32 __muldf3();
extern s32 func_0010C988();
extern s32 func_0011E418();
extern s32 func_001206A8();
extern s32 func_0012A5B0();
extern s32 func_0012C2D8();
extern s32 func_00138B18();
extern s32 D_00161B18;
extern s32 D_00164E98;
extern s64 D_0016BF50;
extern s64 D_0016BF58;
extern s64 D_0016BF60;
extern s64 D_0016BF68;
extern s32 gSpecialBattle;

void func_00158210(void *arg0) {
    u8 sp[16];
    f32 sp0;
    f32 sp8;
    f32 (*temp_a1)(void *, s32, f32, f32);
    f32 (*temp_a1_2)(void *, s32, f32, f32);
    f32 (*temp_a1_4)(void *, s32, f32, f32);
    f32 (*temp_a1_5)(void *, s32, f32, f32);
    f32 temp_a3;
    f32 temp_f0;
    f32 temp_f0_2;
    f32 temp_f0_3;
    f32 temp_f0_4;
    f32 temp_f1;
    f32 temp_f20;
    f32 temp_f21;
    f32 temp_f21_2;
    f32 var_f0;
    f32 var_f0_2;
    s32 temp_a0;
    s32 temp_a0_3;
    s32 temp_a1_3;
    s32 temp_v0;
    s32 temp_v0_3;
    s32 temp_v1;
    s32 temp_v1_2;
    s32 temp_v1_3;
    s32 temp_v1_4;
    s64 temp_a2;
    u8 *temp_a0_2;
    u8 *temp_a0_4;
    u8 *temp_a0_5;
    u8 *temp_a0_6;
    u8 *temp_s0;
    u8 *temp_s3;
    u8 *temp_v0_2;
    temp_a0 = *((s32 *) (((u8 *) arg0) + 0x50));
    temp_s3 = *((void **) (((u8 *) arg0) + 0x120));
    switch (temp_a0) {
        case 0:
            temp_v1 = *((s32 *) (((u8 *) arg0) + 0x54));
            switch (temp_v1) {
            case 0:
                temp_a1 = *((s32 *) 0x10190C);
                temp_a0_2 = (&D_00161B18) + ((*((s32 *) (((u8 *) arg0) + 0x5C))) * 0x254);
                temp_v0 = __fixdfsi(__divdf3(__muldf3(__extendsfdf2(temp_a1(temp_a0_2, temp_a1, (*((f32 *) (((u8 *) temp_a0_2) + 0x80))) - (*((f32 *) (((u8 *) arg0) + 0x80))), (*((f32 *) (((u8 *) temp_a0_2) + 0x88))) - (*((f32 *) (((u8 *) arg0) + 0x88))))), 0x81E0 << 0x2F), D_0016BF50));
                *((s32 *) (((u8 *) arg0) + 0xA8)) = temp_v0;
                temp_f21 = (((f32 (*)()) (*((s32 *) 0x100A44)))(temp_v0 + 0x4000) * 100.0f) + (*((f32 *) (((u8 *) arg0) + 0x80)));
                temp_f0 = (((f32 (*)()) (*((s32 *) 0x100598)))((*((s32 *) (((u8 *) arg0) + 0xA8))) + 0x4000) * 100.0f) + (*((f32 *) (((u8 *) arg0) + 0x88)));
                temp_f21_2 = (temp_f21 * temp_f21) + (temp_f0 * temp_f0);
                temp_f20 = (((f32 (*)()) (*((s32 *) 0x100A44)))((*((s32 *) (((u8 *) arg0) + 0xA8))) - 0x4000) * 100.0f) + (*((f32 *) (((u8 *) arg0) + 0x80)));
                temp_f0_2 = (((f32 (*)()) (*((s32 *) 0x100598)))((*((s32 *) (((u8 *) arg0) + 0xA8))) - 0x4000) * 100.0f) + (*((f32 *) (((u8 *) arg0) + 0x88)));
                if (temp_f21_2 < ((temp_f20 * temp_f20) + (temp_f0_2 * temp_f0_2))) {
                var_f0 = 20.0f;
            } else {
                var_f0 = -20.0f;
            }
                *((f32 *) (((u8 *) arg0) + 0x114)) = var_f0;
                func_00138B18(arg0);
                temp_v0_2 = *((void **) (((u8 *) temp_s3) + 0x28));
                temp_v1_2 = *((s32 *) (((u8 *) temp_s3) + 0x50));
                *((void **) (((u8 *) arg0) + 0x28)) = temp_v0_2;
                temp_a0_3 = *((s32 *) (((u8 *) temp_v0_2) + 4));
                *((s32 *) (((u8 *) arg0) + 0x30)) = temp_v1_2;
                *((s32 *) (((u8 *) arg0) + 0x2C)) = (s32) (*((s32 *) (((u8 *) temp_s3) + 0x3C)));
                *((f32 *) (((u8 *) arg0) + 0x38)) = 0.0f;
                *((s32 *) (((u8 *) arg0) + 0x34)) = temp_v1_2;
                *((f32 *) (((u8 *) arg0) + 0x40)) = 0.0f;
                if (temp_a0_3 >= 0) {
                var_f0_2 = (f32) temp_a0_3;
            } else {
                var_f0_2 = 2.0f * ((f32) ((temp_a0_3 & 1) | (((u32) temp_a0_3) >> 1)));
            }
                *((f32 *) (((u8 *) arg0) + 0x44)) = (f32) (var_f0_2 - 1.0f);
                *((s64 *) (((u8 *) arg0) + 0x108)) = (s64) (*((f32 *) (((u8 *) arg0) + 0x80)));
                *((f32 *) (((u8 *) arg0) + 0x110)) = (f32) (*((f32 *) (((u8 *) arg0) + 0x88)));
                *((s32 *) (((u8 *) arg0) + 0x4C)) = 0;
                temp_s0 = arg0 + 0x80;
                if ((*((s32 *) (((u8 *) arg0) + 0x64))) & 0x100) {
                func_001206A8(arg0, 0, 0x3F800000, 1.0f, 0x3F800000);
                SePlay(0x1B, temp_s0);
                *((s32 *) (((u8 *) arg0) + 0x54)) = 0;
                *((f32 *) (((u8 *) arg0) + 0xC)) = 0.0f;
                *((s32 *) (((u8 *) arg0) + 0x50)) = (s32) ((*((s32 *) (((u8 *) arg0) + 0x50))) + 1);
            } else {
                SePlay(0x1A, temp_s0, 0x3F800000);
                *((s32 *) (((u8 *) arg0) + 0x54)) = (s32) ((*((s32 *) (((u8 *) arg0) + 0x54))) + 1);
                block_21:
                temp_v1_3 = *((s32 *) (((u8 *) arg0) + 0x4C));
                if ((temp_v1_3 < 6) && (!(temp_v1_3 & 1))) {
                    func_0012C2D8(2, 0, *((f32 *) (((u8 *) arg0) + 0x80)), *((f32 *) (((u8 *) arg0) + 0x88)));
                }
                temp_a1_2 = *((s32 *) 0x10190C);
                temp_a0_4 = (&D_00161B18) + ((*((s32 *) (((u8 *) arg0) + 0x5C))) * 0x254);
                temp_v0_3 = __fixdfsi(__divdf3(__muldf3(__extendsfdf2(temp_a1_2(temp_a0_4, temp_a1_2, (*((f32 *) (((u8 *) temp_a0_4) + 0x80))) - (*((f32 *) (((u8 *) arg0) + 0x80))), (*((f32 *) (((u8 *) temp_a0_4) + 0x88))) - (*((f32 *) (((u8 *) arg0) + 0x88))))), 0x81E0 << 0x2F), D_0016BF58));
                *((s32 *) (((u8 *) arg0) + 0xA8)) = temp_v0_3;
                func_0012A5B0(arg0, temp_v0_3 + 0x4000, 3, (*((f32 *) (((u8 *) arg0) + 0x114))) * (1.0f - ((s32 (*)()) (*((s32 *) 0x100A44)))((*((s32 *) (((u8 *) arg0) + 0x4C))) << 0xA)));
                temp_a1_3 = *((s32 *) (((u8 *) arg0) + 0x4C));
                if (temp_a1_3 < 4) {
                    *(((*((s32 *) (((u8 *) arg0) + 0))) * 4) + (&D_00164E98)) = ((f32) (4 - temp_a1_3)) * 0.25f;
                    if (temp_a1_3 == 1) {
                        sp0 = (s64) (*((f32 *) (((u8 *) arg0) + 0x80)));
                        sp8 = *((f32 *) (((u8 *) arg0) + 0x88));
                        temp_a2 = *((s64 *) (((u8 *) arg0) + 0x108));
                        temp_a3 = *((f32 *) (((u8 *) arg0) + 0x110));
                        *((f32 *) (((u8 *) arg0) + 0x80)) = temp_a2;
                        *((f32 *) (((u8 *) arg0) + 0x88)) = temp_a3;
                        func_001206A8(arg0, 0, temp_a2, temp_a3, 0, 0x3E4CCCCD, 0x3F000000);
                        *((f32 *) (((u8 *) arg0) + 0x80)) = *((s64 *) (&sp0));
                        *((f32 *) (((u8 *) arg0) + 0x88)) = sp8;
                    }
                } else
                    if (temp_a1_3 >= 0xF) {
                    block_49:
                    *((s32 *) (((u8 *) arg0) + 0x4C)) = 0;
                    *((s32 *) (((u8 *) arg0) + 0x54)) = (s32) ((*((s32 *) (((u8 *) arg0) + 0x54))) + 1);
                }
            }
                break;
            case 1:
                goto block_21;
            case 2:
                if ((*((s32 *) (((u8 *) arg0) + 0x4C))) >= 0x10) {
                func_0011E418(arg0);
            }
                break;
        }
            break;
        case 1:
            temp_v1_4 = *((s32 *) (((u8 *) arg0) + 0x54));
            if (temp_v1_4 != temp_a0) {
            switch (temp_v1_4) {
                case 0:
                    if ((*((s32 *) (((u8 *) arg0) + 0x4C))) >= 0xF) {
                    *((s32 *) (((u8 *) arg0) + 0x54)) = temp_a0;
                }
                    break;
                case 3:
                    func_0012A5B0(arg0, 0, 3, 0.0f);
                    temp_a1_4 = *((f32 (**)()) 0x10190C);
                    temp_a0_5 = (&D_00161B18) + ((*((s32 *) (((u8 *) arg0) + 0x5C))) * 0x254);
                    temp_f0_3 = (*((f32 *) (((u8 *) arg0) + 0xC))) + 0.0625f;
                    *((s32 *) (((u8 *) arg0) + 0xA8)) = __fixdfsi();
                    *((f32 *) (((u8 *) arg0) + 0xC)) = temp_f0_3;
                    if (temp_f0_3 > 1.0f) {
                    *((f32 *) (((u8 *) arg0) + 0xC)) = 1.0f;
                    func_0011E418(arg0);
                }
                    break;
            }
        } else {
            if (gSpecialBattle < 0x65) {
                func_0010C988(sp, 1);
                *((f32 *) (((u8 *) arg0) + 0x8C)) = sp0;
                *((f32 *) (((u8 *) arg0) + 0x94)) = *((s32 *) (sp + 0x4));
            }
            temp_f1 = *((f32 *) (((u8 *) arg0) + 0x8C));
            temp_f0_4 = *((f32 *) (((u8 *) arg0) + 0x94));
            *((f32 *) (((u8 *) arg0) + 0x80)) = temp_f1;
            *((f32 *) (((u8 *) arg0) + 0x88)) = temp_f0_4;
            temp_a1_5 = *((s32 *) 0x10190C);
            temp_a0_6 = (&D_00161B18) + ((*((s32 *) (((u8 *) arg0) + 0x5C))) * 0x254);
            *((s32 *) (((u8 *) arg0) + 0xA8)) = __fixdfsi(__divdf3(__muldf3(__extendsfdf2(temp_a1_5(temp_a0_6, temp_a1_5, (*((f32 *) (((u8 *) temp_a0_6) + 0x80))) - temp_f1, (*((f32 *) (((u8 *) temp_a0_6) + 0x88))) - temp_f0_4)), 0x81E0 << 0x2F), D_0016BF60));
            *((s32 *) (((u8 *) arg0) + 0x4C)) = 0;
            *((s32 *) (((u8 *) arg0) + 0x54)) = (s32) ((*((s32 *) (((u8 *) arg0) + 0x54))) + 1);
            case 2:
                if ((*((s32 *) (((u8 *) arg0) + 0x4C))) >= 2) {
                func_001206A8(arg0, 0, 0x3F800000, 1.0f, 0x3F800000);
                goto block_49;
            }
        }
            break;
    }
}
