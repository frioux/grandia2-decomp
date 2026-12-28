/* Parked: score 60357. m2c draft made to compile (levers only), not yet worked on by hand. */
#include "common.h"

extern u8 D_00161AC0;
extern u8 *D_00161AD0;
extern s32 D_00161B18;
extern s32 D_00161C40;
extern s32 D_00161C4C;
extern s32 D_00164F50;
extern s32 D_00165DA8;
extern s32 D_00165DC8;
extern s32 D_001684E0;
extern s32 D_0016AC18;
extern s32 D_0016ADA8;
extern s32 D_0016AE18;
extern s32 D_0016AE78;
extern s32 D_0016AEB8;
extern s32 D_0016AED8;
extern s32 D_0016AEF8;
extern s32 D_0016AF18;
extern s32 D_0016AF98;
extern s32 D_0016B098;
extern u8 *gItems;
extern u8 * D_00161AD4;
extern char D_00165680[];
extern u8 D_00165E40[];
extern s32 func_0010BAF0();
extern s32  func_0010BD78();
extern s32  func_00118B08();
extern s32  func_0013D898();

void func_00148CB8(void) {
    u8 sp[128];
    f32 sp4;
    f32 sp8;
    f32 spC;
    s32 sp10;
    s32 sp14;
    f32 sp18;
    f32 sp1C;
    f32 sp20;
    f32 sp24;
    f32 sp28;
    f32 sp2C;
    s64 sp30;
    s64 sp38;
    f32 sp40;
    f32 sp44;
    s32 sp48;
    s32 sp4C;
    s32 *temp_s0_3;
    s32 *temp_s0_4;
    f32 temp_f0;
    f32 temp_f0_2;
    f32 temp_f0_3;
    f32 temp_f0_4;
    f32 temp_f0_5;
    f32 temp_f0_6;
    f32 temp_f0_7;
    f32 temp_f1;
    f32 temp_f20;
    f32 temp_f20_10;
    f32 temp_f20_2;
    f32 temp_f20_3;
    f32 temp_f20_4;
    f32 temp_f20_5;
    f32 temp_f20_6;
    f32 temp_f20_7;
    f32 temp_f20_8;
    f32 temp_f20_9;
    f32 temp_f21;
    f32 temp_f21_2;
    f32 temp_f21_3;
    f32 temp_f21_4;
    f32 temp_f21_5;
    f32 temp_f21_6;
    f32 temp_f21_7;
    f32 temp_f21_8;
    f32 temp_f21_9;
    f32 temp_f22;
    f32 temp_f22_2;
    f32 temp_f22_3;
    f32 temp_f22_4;
    f32 temp_f23;
    f32 temp_f23_2;
    f32 temp_f23_3;
    f32 temp_f23_4;
    f32 temp_f23_5;
    f32 temp_f23_6;
    f32 temp_f24;
    f32 temp_f24_2;
    f32 temp_f24_3;
    f32 temp_f24_4;
    f32 temp_f25;
    f32 temp_f25_2;
    f32 temp_f25_3;
    f32 temp_f26;
    f32 temp_f27;
    f32 var_f0;
    f32 var_f0_2;
    f32 var_f20;
    s32 *temp_s0_6;
    s32 *var_s0;
    s32 temp_a0;
    s32 temp_a0_2;
    s32 temp_a0_3;
    s32 temp_s0;
    s32 temp_s0_5;
    s32 temp_s2_2;
    s32 temp_v0;
    s32 temp_v1;
    s32 temp_v1_2;
    s32 temp_v1_3;
    s32 var_a0;
    s32 var_a0_2;
    s32 var_s0_2;
    s32 var_s1_3;
    s32 var_s2;
    s32 var_s3;
    s32 var_s3_2;
    s32 var_s3_3;
    s32 var_s5;
    s32 var_s5_2;
    s32 var_v0;
    s32 var_v0_2;
    s8 *temp_s0_2;
    s8 *temp_s0_7;
    s8 *temp_s1;
    s8 *temp_s1_2;
    s8 *temp_s2;
    s8 *temp_s3_2;
    u8 *temp_a1;
    u8 *temp_a1_2;
    u8 *temp_s2_3;
    u8 *temp_s3;
    u8 *temp_s4;
    u8 *var_s1;
    u8 *var_s1_2;

    temp_s4 = *(void **)0x1708FC;
    if (temp_s4 != 0) {
        temp_v1 = (*(s32 *)((u8 *)(temp_s4) + 0));
        if ((temp_v1 >= 2) && (temp_v1 < 0x10)) {
            func_0013D898(temp_s4 + 0x50);
            func_0013D898(temp_s4 + 0x7C);
            func_0013D898(temp_s4 + 0xA8);
            var_s2 = 0;
            (*(s32 (**)())0x100884)(1);
            (*(s32 (**)())0x100A14)(temp_s4 + 0x170);
            sp18 = 0.84375f;
            sp1C = 0.75f;
            sp10 = 0;
            sp14 = 0;
            temp_f23 = (*(f32 *)((u8 *)(temp_s4) + 0x5C));
            temp_f21 = (*(f32 *)((u8 *)(temp_s4) + 0x58));
            (*(s32 (**)())0x1009F4)(8, 0xFFFFFFFF);
            temp_f24 = temp_f21 + 136.0f;
            temp_f0 = temp_f23 + 0.0f;
            temp_f27 = temp_f24 + 216.0f;
            sp4 = temp_f0;
            sp8 = temp_f27;
            spC = temp_f0 + 24.0f;
            (*(s32 (**)())0x100600)(sp, (s32 *)0x3F241A41, temp_f24);
            (*(s32 (**)())0x1009F4)(9, 0xFFFFFFFF);
            temp_f21_2 = temp_f21 + 112.0f;
            temp_f0_2 = temp_f23 + 32.0f;
            temp_f25 = temp_f21_2 + 216.0f;
            temp_f20 = temp_f0_2 + 24.0f;
            sp4 = temp_f0_2;
            sp8 = temp_f25;
            spC = temp_f20;
            (*(s32 (**)())0x100600)(sp, (s32 *)0x3F241A41, temp_f21_2);
            (*(s32 (**)())0x1009F4)(0xA, 0xFFFFFFFF);
            sp8 = temp_f25;
            spC = temp_f20 + 24.0f;
            sp4 = temp_f20;
            (*(s32 (**)())0x100600)(sp, (s32 *)0x3F241A41, temp_f21_2);
            (*(s32 (**)())0x1009F4)(0xB, 0xFFFFFFFF);
            temp_f23_2 = temp_f23 + 80.0f;
            sp8 = temp_f27;
            sp4 = temp_f23_2;
            spC = temp_f23_2 + 24.0f;
            (*(s32 (**)())0x100600)(sp, (s32 *)0x3F241A41, temp_f24);
            temp_f24_2 = (*(f32 *)((u8 *)(temp_s4) + 0x84));
            temp_f0_3 = (*(f32 *)((u8 *)(temp_s4) + 0x88)) + 48.0f;
            sp4 = temp_f0_3;
            spC = temp_f0_3 + 24.0f;
            if ((*(s32 *)((u8 *)(D_00165680) + 0x10)) != 0) {
loop_5:
                temp_s0 = var_s2 * 2;
                temp_f20_2 = temp_f24_2 + 32.0f;
                sp8 = temp_f20_2 + 216.0f;
                (*(s32 (**)())0x1009F4)(temp_s0, 0xFFFFFFFF, temp_f20_2);
                (*(s32 (**)())0x100600)(sp, (s32 *)0x3F241A41);
                temp_a0 = temp_s0 + 1;
                temp_s0_2 = D_00165680 + 0x10;
                var_s2 += 1;
                if ((*((temp_a0 * 8) + temp_s0_2) != 0) && (temp_f1 = temp_f20_2 + 272.0f, sp8 = temp_f1 + 216.0f, (*(s32 (**)())0x1009F4)(temp_a0, 0xFFFFFFFF, temp_f1), (*(s32 (**)())0x100600)(sp, (s32 *)0x3F241A41), sp4 += 32.0f, spC += 32.0f, ((var_s2 < 4) != 0))) {
                    if (*((var_s2 * 0x10) + temp_s0_2) == 0) {

                    } else {
                        goto loop_5;
                    }
                }
            }
            temp_f22 = (*(f32 *)((u8 *)(temp_s4) + 0xB4));
            temp_f21_3 = (*(f32 *)((u8 *)(temp_s4) + 0xB0));
            (*(s32 (**)())0x1009F4)(0xC, 0xFFFFFFFF);
            temp_f21_4 = temp_f21_3 + 4.0f;
            temp_f0_4 = temp_f22 + 152.0f;
            temp_f20_3 = temp_f21_4 + 216.0f;
            sp4 = temp_f0_4;
            sp8 = temp_f20_3;
            spC = temp_f0_4 + 24.0f;
            var_s3 = 0;
            (*(s32 (**)())0x100600)(sp, (s32 *)0x3F241A41, temp_f21_4);
            (*(s32 (**)())0x1009F4)(8, 0xFFFFFFFF);
            temp_f22_2 = temp_f22 + 124.0f;
            sp8 = temp_f20_3;
            sp4 = temp_f22_2;
            spC = temp_f22_2 + 24.0f;
            (*(s32 (**)())0x100600)(sp, (s32 *)0x3F241A41, temp_f21_4);
            (*(s32 (**)())0x1009F4)(9, 0xFFFFFFFF);
            temp_f0_5 = (*(f32 *)((u8 *)(temp_s4) + 0x1C));
            sp8 = 272.0f;
            sp4 = temp_f0_5;
            spC = temp_f0_5 + 24.0f;
            (*(s32 (**)())0x100600)(sp, (s32 *)0x3F241A41, 56.0f);
            (*(s32 (**)())0x1009F4)(0xA, 0xFFFFFFFF);
            temp_f0_6 = (*(f32 *)((u8 *)(temp_s4) + 0x1C)) + 28.0f;
            sp8 = 272.0f;
            sp4 = temp_f0_6;
            spC = temp_f0_6 + 24.0f;
            (*(s32 (**)())0x100600)(sp, (s32 *)0x3F241A41, 56.0f);
            (*(s32 (**)())0x1009F4)(0xB, 0xFFFFFFFF);
            temp_f0_7 = (*(f32 *)((u8 *)(temp_s4) + 0x1C));
            sp8 = 568.0f;
            sp4 = temp_f0_7;
            spC = temp_f0_7 + 24.0f;
            (*(s32 (**)())0x100600)(sp, (s32 *)0x3F241A41, 352.0f);
            (*(s32 (**)())0x100A14)(&D_00161AC0);
            (*(s32 (**)())0x1009F4)(4, 0xFFFFFFFF);
            temp_f21_5 = (*(f32 *)((u8 *)(temp_s4) + 0x58));
            temp_f23_3 = (*(f32 *)((u8 *)(temp_s4) + 0x5C));
            temp_f22_3 = temp_f21_5 + 136.0f + 212.0f;
            sp20 = temp_f22_3;
            sp24 = temp_f23_3 + 0.0f;
            func_0010BD78((*(s32 *)((u8 *)(temp_s4) + 0x20)), -7, &sp20, &D_0016AC18, 0x3F241A41);
            temp_f20_4 = temp_f23_3 + 32.0f;
            temp_f21_6 = temp_f21_5 + 112.0f + 236.0f;
            sp24 = temp_f20_4;
            sp20 = temp_f21_6;
            func_0010BD78((*(s32 *)((u8 *)(temp_s4) + 0x28)), -5, &sp20, &D_0016AC18, 0x3F241A41);
            sp20 = temp_f21_6;
            sp24 = temp_f20_4 + 24.0f;
            func_0010BD78((*(s32 *)((u8 *)(temp_s4) + 0x2C)), -5, &sp20, &D_0016AC18, 0x3F241A41);
            sp20 = temp_f22_3;
            sp24 = temp_f23_3 + 80.0f;
            func_0010BD78((*(s32 *)((u8 *)(temp_s4) + 0x24)), -7, &sp20, &D_0016AC18, 0x3F241A41);
            temp_f23_4 = (*(f32 *)((u8 *)(temp_s4) + 0x84));
            sp24 = (*(f32 *)((u8 *)(temp_s4) + 0x88)) + 48.0f;
            if ((*(s32 *)((u8 *)(D_00165680) + 0x10)) != 0) {
                var_a0 = 0;
loop_13:
                temp_s2 = D_00165680 + 0x10;
                temp_s1 = &temp_s2[var_a0];
                var_v0 = var_s3 * 0x10;
                if (*temp_s1 >= 2) {
                    sp30 = (*(s64 *)((u8 *)(&D_0016ADA8) + 0));
                    sp38 = (*(s64 *)((u8 *)(&D_0016ADA8) + 8));
                    temp_s0_3 = &D_0016ADA8 - 0x190;
                    temp_f20_5 = temp_f23_4 + 32.0f + 196.0f;
                    sp20 = temp_f20_5;
                    sp28 = temp_f20_5 + (*(f32 *)((u8 *)(temp_s0_3) + 0x180));
                    sp2C = sp24 + (*(f32 *)((u8 *)(temp_s0_3) + 0x184));
                    (*(s32 (**)())0x100600)(&sp20, &D_0016ADA8, ((f32) ((*(s64 *)((u8 *)(&D_0016ADA8) + 0)))), 0x3F241A41);
                    sp20 = temp_f20_5 + (*(f32 *)((u8 *)(temp_s0_3) + 0x188));
                    func_0010BD78(*temp_s1, 2, &sp20, temp_s0_3, 0x3F241A41);
                    var_v0 = var_s3 * 0x10;
                }
                temp_s1_2 = &temp_s2[var_v0 | 8];
                temp_v0 = *temp_s1_2;
                if (temp_v0 != 0) {
                    if (temp_v0 >= 2) {
                        sp30 = (*(s64 *)((u8 *)(&D_0016ADA8) + 0));
                        sp38 = (*(s64 *)((u8 *)(&D_0016ADA8) + 8));
                        temp_s0_4 = &D_0016ADA8 - 0x190;
                        temp_f20_6 = temp_f23_4 + 32.0f + 196.0f + 272.0f;
                        sp20 = temp_f20_6;
                        sp2C = sp24 + (*(f32 *)((u8 *)(temp_s0_4) + 0x184));
                        sp28 = temp_f20_6 + (*(f32 *)((u8 *)(temp_s0_4) + 0x180));
                        (*(s32 (**)())0x100600)(&sp20, &D_0016ADA8, ((f32) ((*(s64 *)((u8 *)(&D_0016ADA8) + 0)))), 0x3F241A41);
                        sp20 = temp_f20_6 + 12.0f;
                        func_0010BD78(*temp_s1_2, 2, &sp20, temp_s0_4, 0x3F241A41);
                        sp24 += 32.0f;
                    }
                    var_s3 += 1;
                    if (var_s3 < 4) {
                        var_a0 = var_s3 * 0x10;
                        if (*(var_a0 + temp_s2) != 0) {
                            goto loop_13;
                        }
                    }
                }
            }
            temp_f20_7 = (*(f32 *)((u8 *)(temp_s4) + 0xB4));
            var_s1 = &D_00161B18 + 0x12C;
            var_s3_2 = 0;
            var_s0 = temp_s4 + 0x30;
            sp20 = (*(f32 *)((u8 *)(temp_s4) + 0xB0)) + 104.0f + 92.0f;
            do {
                if ((*(s32 *)((u8 *)(var_s1) + -0xE4)) > 0) {
                    sp24 = temp_f20_7 + 124.0f;
                    func_0010BD78((*(s32 *)((u8 *)(var_s1) + 0)), -7, &sp20, &D_0016AC18, 0x3F241A41);
                    sp24 = temp_f20_7 + 152.0f;
                    func_0010BD78(*var_s0, -7, &sp20, &D_0016AC18, 0x3F241A41);
                    sp20 += 112.0f;
                }
                var_s3_2 += 1;
                var_s1 += 0x254;
                var_s0 += 4;
            } while (var_s3_2 < 4);
            sp20 = 276.0f;
            sp24 = (*(f32 *)((u8 *)(temp_s4) + 0x1C));
            var_s5 = 0;
            func_0010BD78((*(s32 *)((u8 *)(&D_00164F50) + 8)), -5, &sp20, &D_0016AC18, 0x3F241A41);
            sp20 = 276.0f;
            sp24 = (*(f32 *)((u8 *)(temp_s4) + 0x1C)) + 28.0f;
            func_0010BD78((*(s32 *)((u8 *)(&D_00164F50) + 0xC)), -5, &sp20, &D_0016AC18, 0x3F241A41);
            sp20 = 548.0f;
            sp24 = (*(f32 *)((u8 *)(temp_s4) + 0x1C));
            func_0010BD78((*(s32 *)((u8 *)(&D_00164F50) + 4)), -7, &sp20, &D_0016AC18, 0x3F241A41);
            (*(s32 (**)())0x100A14)(D_00165E40);
            sp48 = 0;
            sp4C = 0;
            sp44 = 1.0f;
            sp40 = 1.0f;
            (*(s32 (**)())0x1009F4)(4, 0xFFFFFFFF);
            temp_f25_2 = (*(f32 *)((u8 *)(temp_s4) + 0xB0));
            temp_f24_3 = (*(f32 *)((u8 *)(temp_s4) + 0xB4));
            func_00118B08(&sp40, &D_0016AED8, (*(f32 *)((u8 *)(temp_s4) + 0x18)), 192.0f, 0.6410256f);
            do {
                temp_s0_5 = var_s5 * 0x254;
                if ((*(s32 *)((u8 *)((&D_00161B18 + temp_s0_5)) + 0x48)) > 0) {
                    temp_f23_5 = (f32) var_s5;
                    (*(s32 (**)())0x100A14)(D_00161AD4, &D_00161AD4);
                    (*(s32 (**)())0x1009F4)(2, 0xFFFFFFFF);
                    func_00118B08(&sp40, (*(*(s32 **)((u8 *)((&D_00161B18 + temp_s0_5)) + 0x120)) << 5) + &D_0016AF98, temp_f25_2 + 104.0f + (temp_f23_5 * 112.0f), (temp_f24_3 + 24.0f) - 24.0f, 0.6410256f);
                    temp_s2_2 = var_s5 * 4;
                    if (*(temp_s0_5 + &D_00161C4C) <= 0) {
                        var_s1_2 = temp_s4 + 0x40;
                        (*(s32 (**)())0x100A14)(D_00161AD0);
                        (*(s32 (**)())0x1009F4)(var_s5, 0xFF808080);
                    } else {
                        var_s1_2 = temp_s4 + 0x40;
                        if (*(var_s1_2 + temp_s2_2) > 0) {
                            (*(s32 (**)())0x100A14)(D_00165E40, (u8 **) D_00165E40, &D_00161AD0);
                        } else {
                            (*(s32 (**)())0x100A14)(D_00161AD0);
                        }
                        (*(s32 (**)())0x1009F4)(var_s5, 0xFFFFFFFF);
                    }
                    temp_f21_7 = temp_f25_2 + 104.0f;
                    temp_f22_4 = temp_f23_5 * 112.0f;
                    temp_f20_8 = temp_f24_3 + 24.0f;
                    temp_s0_6 = var_s1_2 + temp_s2_2;
                    func_00118B08(&sp40, &D_0016AF98, temp_f21_7 + temp_f22_4, temp_f20_8, 0.6410256f);
                    (*(s32 (**)())0x100A14)(D_00165E40);
                    (*(s32 (**)())0x1009F4)(4, 0xFFFFFFFF);
                    func_00118B08(&sp40, &D_0016AEF8, temp_f21_7 + 4.0f + temp_f22_4, temp_f20_8 + 80.0f, 0.64935064f);
                    temp_v1_2 = *temp_s0_6;
                    if (temp_v1_2 > 0) {
                        if (temp_v1_2 < 0x20) {
                            (*(s32 (**)())0x1009F8)(((s32) ((f32) temp_v1_2 * 0.03125f * 255.0f) << 0x18) | 0xFFFFFF);
                        }
                        temp_a1 = &D_0016AEF8 + 0x20;
                        if (*temp_s0_6 < 0x30) {
                            func_00118B08(&sp40, temp_a1, temp_f21_7 + 48.0f + temp_f22_4, ((temp_f24_3 + 152.0f + 24.0f) - 48.0f) + (f32) *temp_s0_6, 0.6666666f);
                        } else {
                            temp_a0_2 = *temp_s0_6;
                            sp40 = (*(f32 (**)())0x100A44)((0x40 - *temp_s0_6) << 0xA, temp_a1);
                            if (temp_a0_2 >= 0x38) {
                                var_f0 = 0.3f;
                            } else {
                                var_f0 = ((1.0f - (*(s32 (**)())0x100A44)((temp_a0_2 - 0x30) << 0xB)) * 0.7f) + 0.3f;
                            }
                            sp44 = var_f0;
                            func_00118B08(&sp40, &D_0016AF18, temp_f25_2 + 104.0f + 48.0f + (temp_f23_5 * 112.0f), temp_f24_3 + 152.0f + 24.0f, 0.6666666f);
                        }
                    }
                    (*(s32 (**)())0x100A14)(&D_00161AC0);
                    (*(s32 (**)())0x1009F4)(0, 0xFFF0D020);
                    var_s0_2 = func_0010BAF0(*(&D_00161C40 + (var_s5 * 0x254)), ((s32 *)(sp + 0x60)));
                    temp_v1_3 = *(var_s1_2 + temp_s2_2);
                    if (temp_v1_3 >= 0x31) {
                        var_f0_2 = 2.0f;
                        goto block_47;
                    }
                    if (temp_v1_3 < 0x11) {
                        sp44 = 1.0f;
                        sp40 = 1.0f;
                    } else {
                        var_f0_2 = (*(s32 (**)())0x100A44)((temp_v1_3 - 0x10) << 9) + 1.0f;
block_47:
                        sp40 = var_f0_2;
                        sp44 = var_f0_2;
                    }
                    var_f20 = (temp_f25_2 + 104.0f + (temp_f23_5 * 112.0f) + 92.0f) - ((f32) (8 - var_s0_2) * 14.0f * sp40);
                    if (var_s0_2 < 8) {
                        var_s1_3 = var_s5 + 1;
                        do {
                            temp_a1_2 = ((((s32 *)(sp + 0x60)))[var_s0_2] << 5) + &D_001684E0;
                            var_s0_2 += 1;
                            func_00118B08(&sp40, temp_a1_2, var_f20, (temp_f24_3 + 24.0f + 72.0f + 24.0f) - (sp44 * 12.0f), 0.65789473f);
                            var_f20 += sp40 * 14.0f;
                        } while (var_s0_2 < 8);
                    } else {
                        var_s1_3 = var_s5 + 1;
                    }
                    sp44 = 1.0f;
                    sp40 = 1.0f;
                } else {
                    var_s1_3 = var_s5 + 1;
                }
                var_s5 = var_s1_3;
            } while (var_s5 < 4);
            temp_f25_3 = (*(f32 *)((u8 *)(temp_s4) + 0x58));
            temp_f26 = (*(f32 *)((u8 *)(temp_s4) + 0x5C));
            (*(s32 (**)())0x100A14)(D_00165E40, (u8 **) D_00165E40);
            (*(s32 (**)())0x1009F4)(4, 0xFFFFFFFF);
            var_s3_3 = 0;
            func_00118B08(&sp40, &D_0016AE78, temp_f25_3 + 136.0f + 212.0f + 4.0f, temp_f26 + 0.0f, 0.6410256f);
            func_00118B08(&sp40, &D_0016AE78 + 0x20, (*(f32 *)((u8 *)(temp_s4) + 0x10)), 52.0f, 0.6410256f);
            (*(s32 (**)())0x100A14)(&D_00161AC0);
            (*(s32 (**)())0x1009F4)(1, 0xFFFFFFFF);
            if (D_00165DC8 > 0) {
                var_v0_2 = 0 < 6;
                do {
                    if (var_v0_2 != 0) {
                        func_00118B08(&sp40, (*((var_s3_3 * 4) + &D_00165DA8) << 5) + &D_0016AF18, temp_f25_3 + 136.0f + 212.0f + 4.0f + 36.0f + ((f32) var_s3_3 * 24.0f), temp_f26 + 80.0f, 0.6410256f);
                    } else {
                        func_00118B08(&sp40, (*((var_s3_3 * 4) + &D_00165DA8) << 5) + &D_0016AF18, temp_f25_3 + 136.0f + 212.0f + 4.0f + 36.0f + ((f32) (var_s3_3 - 6) * 24.0f), (temp_f26 + 80.0f) - 24.0f, 0.6410256f);
                    }
                    var_s3_3 += 1;
                    var_v0_2 = var_s3_3 < 6;
                } while (var_s3_3 < D_00165DC8);
            }
            (*(s32 (**)())0x100A14)(D_00161AD4);
            (*(s32 (**)())0x1009F4)(3, 0xFFFFFFFF);
            temp_s2_3 = &D_0016AE18 + 0x20;
            temp_s3 = &D_0016AE18 + 0x40;
            temp_f21_8 = temp_f26 + 32.0f;
            var_s5_2 = 0;
            temp_f20_9 = temp_f25_3 + 112.0f + 236.0f + 4.0f;
            func_00118B08(&sp40, &D_0016AE18, temp_f20_9, temp_f21_8, 0.6410256f);
            func_00118B08(&sp40, temp_s2_3, temp_f20_9, temp_f21_8 + 24.0f, 0.6410256f);
            func_00118B08(&sp40, temp_s3, temp_f25_3 + 136.0f + 212.0f + 4.0f, temp_f26 + 80.0f, 0.6410256f);
            func_00118B08(&sp40, &D_0016AE18, 280.0f, (*(f32 *)((u8 *)(temp_s4) + 0x1C)), 0.6410256f);
            func_00118B08(&sp40, temp_s2_3, 280.0f, (*(f32 *)((u8 *)(temp_s4) + 0x1C)) + 28.0f, 0.6410256f);
            func_00118B08(&sp40, temp_s3, 552.0f, (*(f32 *)((u8 *)(temp_s4) + 0x1C)), 0.6410256f);
            temp_f24_4 = (*(f32 *)((u8 *)(temp_s4) + 0x84));
            temp_f23_6 = (*(f32 *)((u8 *)(temp_s4) + 0x88));
            (*(s32 (**)())0x1009F4)(4, 0xFFFFFFFF);
            var_a0_2 = 0;
            if ((*(s32 *)((u8 *)(D_00165680) + 0x10)) != 0) {
loop_65:
                temp_s0_7 = D_00165680 + 0x14;
                temp_s3_2 = D_00165680 + 0x10;
                temp_f21_9 = (temp_f24_4 + 32.0f) - 24.0f;
                temp_f20_10 = temp_f23_6 + 48.0f + ((f32) var_s5_2 * 32.0f);
                func_00118B08(&sp40, ((*(s8 *)((u8 *)(((temp_s0_7[var_a0_2] * 0x50) + gItems)) + 0x3E)) << 5) + &D_0016B098, temp_f21_9, temp_f20_10, 0.6410256f);
                temp_a0_3 = (var_s5_2 * 0x10) | 8;
                if (temp_s3_2[temp_a0_3] != 0) {
                    var_s5_2 += 1;
                    func_00118B08(&sp40, ((*(s8 *)((u8 *)(((temp_s0_7[temp_a0_3] * 0x50) + gItems)) + 0x3E)) << 5) + &D_0016B098, temp_f21_9 + 272.0f, temp_f20_10, 0.6410256f);
                    if (var_s5_2 < 4) {
                        var_a0_2 = var_s5_2 * 0x10;
                        if (*(var_a0_2 + temp_s3_2) != 0) {
                            goto loop_65;
                        }
                    }
                }
            }
            (*(s32 (**)())0x100A14)(D_00165E40);
            (*(s32 (**)())0x1009F4)(4, 0xFFFFFFFF);
            func_00118B08(&sp40, &D_0016AEB8, (*(f32 *)((u8 *)(temp_s4) + 0x14)), 192.0f, 0.6410256f);
            (*(s32 (**)())0x100880)();
        }
    }
}
