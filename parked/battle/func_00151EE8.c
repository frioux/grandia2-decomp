/* Parked: score 27501. m2c draft made to compile (levers only), not yet worked on by hand. */
#include "common.h"

extern u8 jtbl_0016BDE0[];
extern s32 KeyListFind();
extern s32 SePlay();
extern s32 __divdf3();
extern s32 __extendsfdf2();
extern s32 __fixdfsi();
extern s32 __muldf3();
extern f32 func_0010C130();
extern s32 func_0010C748();
extern s32 func_0010C908();
extern s32 func_0010C988();
extern s32 func_0011CE28();
extern s32 func_0011E418();
extern s32 func_001206A8();
extern s32 func_00129058();
extern s32 func_0012A5B0();
extern s32 func_0012C2D8();
extern s32 func_00138B18();
extern s32 D_00161B00;
extern s32 D_00161B18;
extern s32 D_00164E98;
extern s32 D_00166118;
extern s64 D_0016BDC8;
extern s64 D_0016BDD0;
extern s64 D_0016BDF8;
extern s64 D_0016BE00;
extern s64 D_0016BE08;
extern s64 D_0016BE10;
extern s32 gSpecialBattle;

void func_00151EE8(void *arg0) {
    u8 sp[16];
    f32 sp0;
    f32 sp8;
    f32 (*temp_a0_10)(s32, f32, f32, f32);
    f32 (*temp_a1)(s32, f32, f32, f32);
    f32 (*temp_a1_3)(s32, f32, f32, f32);
    f32 (*temp_a1_7)(s32, f32, f32, f32);
    f32 (*temp_a1_8)(s32, f32, f32, f32);
    f32 temp_a3;
    f32 temp_f0;
    f32 temp_f0_2;
    f32 temp_f0_3;
    f32 temp_f0_4;
    f32 temp_f0_5;
    f32 temp_f0_6;
    f32 temp_f12;
    f32 temp_f20;
    f32 temp_f20_2;
    f32 temp_f21;
    f32 temp_f21_2;
    f32 temp_f21_3;
    f32 temp_f21_4;
    f32 var_f0;
    f32 var_f0_2;
    f32 var_f1;
    f32 var_f1_2;
    s16 temp_a1_6;
    s32 temp_a0_2;
    s32 temp_a0_3;
    s32 temp_a0_5;
    s32 temp_a0_6;
    s32 temp_a1_4;
    s32 temp_s0;
    s32 temp_v0;
    s32 temp_v0_2;
    s32 temp_v0_3;
    s32 temp_v0_6;
    s32 temp_v1;
    s32 temp_v1_4;
    s32 temp_v1_5;
    s32 var_s0;
    s32 var_s5;
    s64 temp_a2;
    u32 temp_a1_5;
    u32 temp_v1_2;
    u8 *temp_a0;
    u8 *temp_a0_4;
    u8 *temp_a0_7;
    u8 *temp_a0_8;
    u8 *temp_a0_9;
    u8 *temp_a1_2;
    u8 *temp_s0_2;
    u32 *temp_s3;
    u8 *temp_s6;
    u8 *temp_v0_4;
    u8 *temp_v0_5;
    u8 *temp_v1_3;
    u8 *temp_v1_6;
    u8 *temp_v1_7;
    u8 *var_a1;
    temp_v1 = *((s32 *) (((u8 *) arg0) + 0x50));
    temp_s6 = *((u8 **) (((u8 *) arg0) + 0x120));
    switch (temp_v1) {
        case 0:
            temp_v1_2 = *((u32 *) (((u8 *) arg0) + 0x54));
            switch (temp_v1_2) {
            case 0:
                temp_a1 = *((s32 *) 0x10190C);
                temp_a0 = (&D_00161B18) + ((*((s32 *) (((u8 *) arg0) + 0x5C))) * 0x254);
                temp_v0 = __fixdfsi(__divdf3(__muldf3(__extendsfdf2(temp_a1((s32) temp_a0, *((f32 *) (&temp_a1)), (*((f32 *) (((u8 *) temp_a0) + 0x80))) - (*((f32 *) (((u8 *) arg0) + 0x80))), (*((f32 *) (((u8 *) temp_a0) + 0x88))) - (*((f32 *) (((u8 *) arg0) + 0x88))))), 0x81E0 << 0x2F), D_0016BDC8));
                *((s32 *) (((u8 *) arg0) + 0xA8)) = temp_v0;
                temp_f21 = ((*((s32 (**)()) 0x100A44))(temp_v0 + 0x4000) * 100.0f) + (*((f32 *) (((u8 *) arg0) + 0x80)));
                temp_f0 = ((*((s32 (**)()) 0x100598))((*((s32 *) (((u8 *) arg0) + 0xA8))) + 0x4000) * 100.0f) + (*((f32 *) (((u8 *) arg0) + 0x88)));
                temp_f21_2 = (temp_f21 * temp_f21) + (temp_f0 * temp_f0);
                temp_f20 = ((*((s32 (**)()) 0x100A44))((*((s32 *) (((u8 *) arg0) + 0xA8))) - 0x4000) * 100.0f) + (*((f32 *) (((u8 *) arg0) + 0x80)));
                temp_f0_2 = ((*((s32 (**)()) 0x100598))((*((s32 *) (((u8 *) arg0) + 0xA8))) - 0x4000) * 100.0f) + (*((f32 *) (((u8 *) arg0) + 0x88)));
                if (temp_f21_2 < ((temp_f20 * temp_f20) + (temp_f0_2 * temp_f0_2))) {
                var_f0 = 20.0f;
            } else {
                var_f0 = -20.0f;
            }
                *((f32 *) (((u8 *) arg0) + 0x114)) = var_f0;
                *((s64 *) (((u8 *) arg0) + 0x108)) = (s64) (*((f32 *) (((u8 *) arg0) + 0x80)));
                *((f32 *) (((u8 *) arg0) + 0x110)) = (f32) (*((f32 *) (((u8 *) arg0) + 0x88)));
                func_00138B18(arg0);
                temp_v1_3 = *((u8 **) (((u8 *) temp_s6) + 0x44));
                *((s32 *) (((u8 *) arg0) + 0x4C)) = 0;
                temp_v0_2 = *((s32 *) (((u8 *) temp_s6) + 0x7C));
                temp_a0_2 = *((s32 *) (((u8 *) temp_v1_3) + 4));
                *((s32 *) (((u8 *) arg0) + 0x30)) = temp_v0_2;
                *((f32 *) (((u8 *) arg0) + 0x38)) = 0.0f;
                *((u8 **) (((u8 *) arg0) + 0x28)) = temp_v1_3;
                *((s32 *) (((u8 *) arg0) + 0x34)) = temp_v0_2;
                *((f32 *) (((u8 *) arg0) + 0x40)) = 0.0f;
                if (temp_a0_2 >= 0) {
                var_f0_2 = (f32) temp_a0_2;
            } else {
                var_f0_2 = 2.0f * ((f32) ((temp_a0_2 & 1) | (((u32) temp_a0_2) >> 1)));
            }
                *((f32 *) (((u8 *) arg0) + 0x44)) = (f32) (var_f0_2 - 1.0f);
                if ((*((s32 *) (((u8 *) arg0) + 0x64))) & 0x100) {
                func_001206A8(arg0, 0, 0x3F800000, 1.0f, 0x3F800000);
                SePlay(0x1B, arg0 + 0x80);
                *((u32 *) (((u8 *) arg0) + 0x54)) = 0U;
                *((f32 *) (((u8 *) arg0) + 0xC)) = 0.0f;
                *((s32 *) (((u8 *) arg0) + 0x50)) = (s32) ((*((s32 *) (((u8 *) arg0) + 0x50))) + 1);
            } else {
                SePlay(0x1A, arg0 + 0x80, 0x3F800000);
                if (((*(((*((s32 *) (((u8 *) arg0) + 0))) * 4) + (&D_00166118))) > 0.0f) && ((((f32) (*((s32 (**)()) 0x101970))()) * 0.000030517578f) <= (*(((*((s32 *) (((u8 *) arg0) + 0))) * 4) + (&D_00166118))))) {
                    temp_a1_2 = *((u8 **) (((u8 *) temp_s6) + 0x60));
                    temp_a0_3 = *((s32 *) (((u8 *) temp_s6) + 0x98));
                    *((s32 *) (((u8 *) arg0) + 0x60)) = (s32) ((*((s32 *) (((u8 *) arg0) + 0x60))) & 0xFFFFFFF7);
                    *((s32 *) (((u8 *) arg0) + 0x30)) = temp_a0_3;
                    temp_v0_3 = *((s32 *) (((u8 *) temp_a1_2) + 4));
                    *((f32 *) (((u8 *) arg0) + 0x38)) = 0.0f;
                    *((u8 **) (((u8 *) arg0) + 0x28)) = temp_a1_2;
                    *((s32 *) (((u8 *) arg0) + 0x34)) = temp_a0_3;
                    *((f32 *) (((u8 *) arg0) + 0x40)) = 0.0f;
                    if (temp_v0_3 >= 0) {
                        var_f1 = (f32) temp_v0_3;
                    } else {
                        var_f1 = 2.0f * ((f32) ((temp_v0_3 & 1) | (((u32) temp_v0_3) >> 1)));
                    }
                    temp_f0_3 = var_f1 - 1.0f;
                    *((s32 *) (((u8 *) arg0) + 0x34)) = 0;
                    *((f32 *) (((u8 *) arg0) + 0x40)) = temp_f0_3;
                    *((f32 *) (((u8 *) arg0) + 0x44)) = temp_f0_3;
                    if ((*((s32 *) (((u8 *) temp_s6) + 0))) == 5) {
                        func_0010C908(arg0, func_0010C130(arg0, 4, 0));
                    }
                }
                *((u32 *) (((u8 *) arg0) + 0x54)) = (u32) ((*((u32 *) (((u8 *) arg0) + 0x54))) + 1);
                block_28:
                temp_a1_3 = *((s32 *) 0x10190C);
                temp_a0_4 = (&D_00161B18) + ((*((s32 *) (((u8 *) arg0) + 0x5C))) * 0x254);
                temp_a0_5 = *((s32 *) (((u8 *) arg0) + 0x4C));
                *((s32 *) (((u8 *) arg0) + 0xA8)) = __fixdfsi(__divdf3(__muldf3(__extendsfdf2(temp_a1_3((s32) temp_a0_4, *((f32 *) (&temp_a1_3)), (*((f32 *) (((u8 *) temp_a0_4) + 0x80))) - (*((f32 *) (((u8 *) arg0) + 0x80))), (*((f32 *) (((u8 *) temp_a0_4) + 0x88))) - (*((f32 *) (((u8 *) arg0) + 0x88))))), 0x81E0 << 0x2F), D_0016BDD0));
                if (temp_a0_5 < 0x10) {
                    if ((temp_a0_5 < 6) && (!(temp_a0_5 & 1))) {
                        func_0012C2D8(2, 0, *((f32 *) (((u8 *) arg0) + 0x80)), *((f32 *) (((u8 *) arg0) + 0x88)));
                    }
                    temp_s0 = (*((s32 *) (((u8 *) arg0) + 0xA8))) + 0x4000;
                    func_0012A5B0(arg0, temp_s0, 3, (*((f32 *) (((u8 *) arg0) + 0x114))) * (1.0f - (*((s32 (**)()) 0x100A44))((*((s32 *) (((u8 *) arg0) + 0x4C))) << 0xA)));
                    temp_a1_4 = *((s32 *) (((u8 *) arg0) + 0x4C));
                    if (temp_a1_4 < 4) {
                        *(((*((s32 *) (((u8 *) arg0) + 0))) * 4) + (&D_00164E98)) = ((f32) (4 - temp_a1_4)) * 0.25f;
                        if (temp_a1_4 == 1) {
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
                    }
                }
                if ((*((u8 **) (((u8 *) arg0) + 0x28))) != (*((u8 **) (((u8 *) temp_s6) + 0x44)))) {
                    if ((KeyListFind(arg0, 1, 0) != 0) || (KeyListFind(arg0, 3, 0) != 0)) {
                        var_s0 = *((s32 *) (((u8 *) arg0) + 0x48));
                        *((s32 *) (((u8 *) arg0) + 0x48)) = 0x85;
                        *((s32 *) (((u8 *) arg0) + 0x58)) = (s32) (*((s32 *) (((u8 *) arg0) + 0x5C)));
                        if (func_0010C748(arg0) != 0) {
                            temp_v0_4 = ((*((s32 *) (((u8 *) arg0) + 0x58))) * 0x254) + (&D_00161B18);
                            var_a1 = temp_v0_4;
                            *((s32 *) (((u8 *) temp_v0_4) + 0x60)) = (s32) ((*((s32 *) (((u8 *) temp_v0_4) + 0x60))) | 1);
                            block_73:
                            func_0011CE28(arg0, var_a1, ((*((s32 *) (((u8 *) arg0) + 0xA8))) - 0x8000) & 0xFFFF);
                        }
                        block_74:
                        *((s32 *) (((u8 *) arg0) + 0x48)) = var_s0;
                        block_75:
                        *((u32 *) (((u8 *) arg0) + 0x54)) = (u32) ((*((u32 *) (((u8 *) arg0) + 0x54))) + 1);
                    }
                } else
                    if ((*((s32 *) (((u8 *) arg0) + 0x4C))) >= 0x20) {
                    block_68:
                    func_0011E418(arg0);
                    default:
                        break;
                }
            }
                return;
            case 1:
                goto block_28;
            case 2:
                if ((*((f32 *) (((u8 *) arg0) + 0x38))) != (*((f32 *) (((u8 *) arg0) + 0x40)))) {
                if (KeyListFind(arg0, 4, 0) != 0) {
                    goto block_68;
                }
            } else {
                goto block_68;
            }
                break;
        }
            break;
        case 1:
            temp_a1_5 = *((u32 *) (((u8 *) arg0) + 0x54));
            switch (temp_a1_5) {
            case 0:
                if ((*((s32 *) (((u8 *) arg0) + 0x4C))) >= 0xF) {
                *((u32 *) (((u8 *) arg0) + 0x54)) = (u32) (temp_a1_5 + 1);
                return;
            }
                break;
            case 1:
                if (((*(((*((s32 *) (((u8 *) arg0) + 0))) * 4) + (&D_00166118))) > 0.0f) && ((((f32) (*((s32 (**)()) 0x101970))(*((s32 *) ((temp_a1_5 * 4) + jtbl_0016BDE0)), temp_a1_5)) * 0.000030517578f) <= (*(((*((s32 *) (((u8 *) arg0) + 0))) * 4) + (&D_00166118))))) {
                temp_v0_5 = *((u8 **) (((u8 *) temp_s6) + 0x6C));
                temp_v1_4 = *((s32 *) (((u8 *) temp_s6) + 0xA4));
                temp_a0_6 = *((s32 *) (((u8 *) temp_v0_5) + 4));
                *((s32 *) (((u8 *) arg0) + 0x30)) = temp_v1_4;
                *((f32 *) (((u8 *) arg0) + 0x38)) = 0.0f;
                *((u8 **) (((u8 *) arg0) + 0x28)) = temp_v0_5;
                *((s32 *) (((u8 *) arg0) + 0x34)) = temp_v1_4;
                *((f32 *) (((u8 *) arg0) + 0x40)) = 0.0f;
                if (temp_a0_6 >= 0) {
                    var_f1_2 = (f32) temp_a0_6;
                } else {
                    var_f1_2 = 2.0f * ((f32) ((temp_a0_6 & 1) | (((u32) temp_a0_6) >> 1)));
                }
                temp_v0_6 = (*((s32 *) (((u8 *) arg0) + 0x5C))) * 0x254;
                temp_f0_4 = var_f1_2 - 1.0f;
                temp_s0_2 = (&D_00161B18) + 0x88;
                temp_s3 = (&D_00161B18) + 0x80;
                var_s5 = 0x13;
                *((f32 *) (((u8 *) arg0) + 0x40)) = temp_f0_4;
                *((f32 *) (((u8 *) arg0) + 0x44)) = temp_f0_4;
                *((s32 *) (((u8 *) arg0) + 0x34)) = 0;
                temp_v1_5 = (*((s32 *) (((u8 *) arg0) + 0x5C))) * 0x254;
                *((s32 *) (((u8 *) arg0) + 0xA8)) = __fixdfsi(__divdf3(__muldf3(__extendsfdf2((*((f32 (**)()) 0x10190C))(temp_a0_6, (*((f32 *) (((s32) temp_v0_6) + ((s32) temp_s3)))) - (*((f32 *) (((u8 *) arg0) + 0x80))), (*((f32 *) (((s32) temp_v0_6) + ((s32) temp_s0_2)))) - (*((f32 *) (((u8 *) arg0) + 0x88))))), 0x81E0 << 0x2F), D_0016BDF8));
                temp_f12 = (*(temp_v1_5 + temp_s0_2)) - (*((f32 *) (((u8 *) arg0) + 0x88)));
                temp_f0_5 = (*(temp_v1_5 + temp_s3)) - (*((f32 *) (((u8 *) arg0) + 0x80)));
                temp_a1_6 = *((s16 *) (((u8 *) (((*((s32 *) (((u8 *) temp_s6) + 0))) * 0x50) + D_00161B00)) + (-0x10)));
                temp_a0_7 = ((*((s32 *) (((u8 *) arg0) + 0x5C))) * 0x254) + (&D_00161B18);
                temp_f21_3 = (*((f32 (**)()) 0x100A4C))((temp_f0_5 * temp_f0_5) + (temp_f12 * temp_f12)) + ((((f32) temp_a1_6) + (*((f32 *) (((u8 *) arg0) + 0x70)))) + (*((f32 *) (((u8 *) temp_a0_7) + 0x70))));
                (*((s32 (**)()) 0x10087C))(temp_a0_7, temp_a1_6, D_00161B00);
                temp_f21_4 = temp_f21_3 * 0.05f;
                do {
                    var_s5 -= 1;
                    temp_f20_2 = (*((f32 (**)()) 0x100A44))(*((s32 *) (((u8 *) arg0) + 0xA8))) * temp_f21_4;
                    func_00129058(arg0, temp_f20_2, (*((f32 (**)()) 0x100598))(*((s32 *) (((u8 *) arg0) + 0xA8))) * temp_f21_4);
                }
                while (var_s5 >= 0);
                (*((s32 (**)()) 0x10080C))();
            } else {
                if (gSpecialBattle < 0x65) {
                    func_0010C988(sp, 1);
                    *((f32 *) (((u8 *) arg0) + 0x8C)) = sp0;
                    *((f32 *) (((u8 *) arg0) + 0x94)) = *((s32 *) (sp + 0x4));
                }
                *((f32 *) (((u8 *) arg0) + 0x80)) = (f32) (*((f32 *) (((u8 *) arg0) + 0x8C)));
                *((f32 *) (((u8 *) arg0) + 0x88)) = (f32) (*((f32 *) (((u8 *) arg0) + 0x94)));
            }
                temp_a1_7 = *((s32 *) 0x10190C);
                temp_a0_8 = (&D_00161B18) + ((*((s32 *) (((u8 *) arg0) + 0x5C))) * 0x254);
                *((s32 *) (((u8 *) arg0) + 0xA8)) = __fixdfsi(__divdf3(__muldf3(__extendsfdf2(temp_a1_7((s32) temp_a0_8, *((f32 *) (&temp_a1_7)), (*((f32 *) (((u8 *) temp_a0_8) + 0x80))) - (*((f32 *) (((u8 *) arg0) + 0x80))), (*((f32 *) (((u8 *) temp_a0_8) + 0x88))) - (*((f32 *) (((u8 *) arg0) + 0x88))))), 0x81E0 << 0x2F), D_0016BE00));
                *((s32 *) (((u8 *) arg0) + 0x4C)) = 0;
                *((u32 *) (((u8 *) arg0) + 0x54)) = (u32) ((*((u32 *) (((u8 *) arg0) + 0x54))) + 1);
            case 2:
                if ((*((s32 *) (((u8 *) arg0) + 0x4C))) >= 2) {
                if ((*((u8 **) (((u8 *) arg0) + 0x28))) != (*((u8 **) (((u8 *) temp_s6) + 0x44)))) {
                    func_0010C908(arg0, 8.0f);
                }
                func_001206A8(arg0, 0, 0x3F800000, 1.0f, 0x3F800000);
                *((s32 *) (((u8 *) arg0) + 0x4C)) = 0;
                goto block_75;
            }
                break;
            case 3:
                func_0012A5B0(arg0, 0, 3, 0.0f);
                temp_a1_8 = *((s32 *) 0x10190C);
                temp_a0_9 = (&D_00161B18) + ((*((s32 *) (((u8 *) arg0) + 0x5C))) * 0x254);
                temp_f0_6 = (*((f32 *) (((u8 *) arg0) + 0xC))) + 0.0625f;
                *((s32 *) (((u8 *) arg0) + 0xA8)) = __fixdfsi(__divdf3(__muldf3(__extendsfdf2(temp_a1_8((s32) temp_a0_9, *((f32 *) (&temp_a1_8)), (*((f32 *) (((u8 *) temp_a0_9) + 0x80))) - (*((f32 *) (((u8 *) arg0) + 0x80))), (*((f32 *) (((u8 *) temp_a0_9) + 0x88))) - (*((f32 *) (((u8 *) arg0) + 0x88))))), 0x81E0 << 0x2F), D_0016BE08));
                *((f32 *) (((u8 *) arg0) + 0xC)) = temp_f0_6;
                if (temp_f0_6 > 1.0f) {
                *((f32 *) (((u8 *) arg0) + 0xC)) = 1.0f;
                if ((*((u8 **) (((u8 *) arg0) + 0x28))) != (*((u8 **) (((u8 *) temp_s6) + 0x44)))) {
                    *((s32 *) (((u8 *) arg0) + 0x60)) = (s32) ((*((s32 *) (((u8 *) arg0) + 0x60))) & 0xFFFFFFF7);
                    *((u32 *) (((u8 *) arg0) + 0x54)) = (u32) ((*((u32 *) (((u8 *) arg0) + 0x54))) + 1);
                } else {
                    goto block_68;
                }
            }
                break;
            case 4:
                temp_a0_10 = *((s32 *) 0x10190C);
                temp_v1_6 = (&D_00161B18) + ((*((s32 *) (((u8 *) arg0) + 0x5C))) * 0x254);
                *((s32 *) (((u8 *) arg0) + 0xA8)) = __fixdfsi(__divdf3(__muldf3(__extendsfdf2(temp_a0_10((s32) temp_a0_10, *((f32 *) (&temp_a1_5)), (*((f32 *) (((u8 *) temp_v1_6) + 0x80))) - (*((f32 *) (((u8 *) arg0) + 0x80))), (*((f32 *) (((u8 *) temp_v1_6) + 0x88))) - (*((f32 *) (((u8 *) arg0) + 0x88))))), 0x81E0 << 0x2F), D_0016BE10));
                if ((KeyListFind(arg0, 1, 0) != 0) || (KeyListFind(arg0, 3, 0) != 0)) {
                var_s0 = *((s32 *) (((u8 *) arg0) + 0x48));
                *((s32 *) (((u8 *) arg0) + 0x48)) = 0x86;
                *((s32 *) (((u8 *) arg0) + 0x58)) = (s32) (*((s32 *) (((u8 *) arg0) + 0x5C)));
                if (func_0010C748(arg0) != 0) {
                    temp_v1_7 = ((*((s32 *) (((u8 *) arg0) + 0x58))) * 0x254) + (&D_00161B18);
                    var_a1 = temp_v1_7;
                    *((s32 *) (((u8 *) temp_v1_7) + 0x60)) = (s32) ((*((s32 *) (((u8 *) temp_v1_7) + 0x60))) | 1);
                    goto block_73;
                }
                goto block_74;
            }
                break;
            case 5:
                if ((*((f32 *) (((u8 *) arg0) + 0x38))) == (*((f32 *) (((u8 *) arg0) + 0x40)))) {
                func_0011E418(arg0, temp_a1_5);
            }
                break;
        }
            break;
    }
}
