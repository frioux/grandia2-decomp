/* Parked: m2c draft made to compile. */
#include "common.h"
static f32 saved_reg_s5;

extern u8 D_00161AC0;
extern u8 *D_00161AD0;
extern s32 D_00161B18;
extern s32 D_00168090;
extern s32 D_00168110;
extern s32 D_00168130;
extern s32 D_00168150;
extern s32 D_00168170;
extern s32 D_00168190;
extern s32 D_001681B0;
extern s32 D_001681D0;
extern s32 D_001681F0;
extern s32 D_001694F8;
extern s32 D_00169518;
extern s32 D_00169538;
extern s32 D_00169558;
extern s32 D_00169578;
extern s32 D_00169598;
extern s32 D_001695B8;
extern s32 D_001696B8;
extern s32 D_0016A298;
extern s32 D_0016A2B8;
extern s32 D_0016A448;
extern s32 D_0016AF98;
extern u8 * D_00161AD4;
extern s32  func_0010BD78();
extern s32  func_00118B08();
extern s32  func_0013D898();

void func_001419A8(void) {
    u8 sp[288];
    f32 sp40;
    f32 sp44;
    f32 sp48;
    f32 sp4C;
    s32 sp54;
    f32 sp5C;
    f32 sp60;
    f32 sp64;
    s32 sp68;
    s32 sp6C;
    f32 sp80;
    f32 sp84;
    f32 sp88;
    f32 sp8C;
    f32 sp90;
    s32 sp94;
    f32 sp98;
    f32 sp9C;
    f32 spA0;
    f32 spA4;
    f32 spA8;
    s32 spAC;
    f32 spB0;
    f32 spB4;
    f32 spB8;
    f32 spBC;
    f32 spC0;
    s32 spC4;
    f32 spC8;
    f32 spCC;
    f32 spD0;
    f32 spD4;
    f32 spD8;
    s32 spDC;
    f32 spE0;
    f32 spE4;
    f32 spE8;
    f32 spEC;
    f32 spF0;
    s32 spF4;
    f32 spF8;
    f32 spFC;
    f32 sp100;
    f32 sp104;
    f32 sp108;
    s32 sp10C;
    s32 *sp110;
    s32 (*temp_a2)(s32, s32, s32);
    s32 (*temp_a2_2)(s32, s32, s32);
    s32 *var_a1;
    s32 *var_a1_2;
    f32 temp_f0;
    f32 temp_f0_2;
    f32 temp_f0_3;
    f32 temp_f0_4;
    f32 temp_f0_5;
    f32 temp_f0_6;
    f32 temp_f0_7;
    f32 temp_f12;
    f32 temp_f12_2;
    f32 temp_f1;
    f32 temp_f1_2;
    f32 temp_f1_3;
    f32 temp_f1_4;
    f32 var_f12;
    f32 var_f12_2;
    f32 var_f13;
    f32 var_f13_2;
    f32 var_f20;
    s32 *temp_s1;
    s32 *temp_v0;
    s32 temp_s4;
    s32 temp_s5;
    s32 temp_v1;
    s32 temp_v1_2;
    u8 *temp_fp;
    u8 *temp_s3;
    u8 *var_s0;

    temp_v0 = *(s32 **)0x1703F8;
    sp110 = temp_v0;
    if (temp_v0 != 0) {
        temp_v1 = *temp_v0;
        if ((temp_v1 >= 0x10) && (temp_v1 < 0x20)) {
            temp_s1 = sp110 + 0x34;
            func_0013D898(temp_s1);
            temp_fp = (*(u8 **)((u8 *)(sp110) + 0x10));
            temp_s3 = temp_fp + 0x124;
            temp_s4 = ((s32) ((*(f32 *)((u8 *)(temp_s1) + 0x10)) * 255.0f) << 0x18) | 0xFFFFFF;
            (*(s32 (**)())0x100A14)(sp110 + 0x2C);
            (*(s32 (**)())0x100884)(1);
            temp_a2 = *(s32 (**)())0x1009F4;
            temp_a2(0, temp_s4, temp_a2);
            if ((*(s32 *)((u8 *)(temp_fp) + 0)) >= 4) {
                (*(s32 (**)())0x100604)(sp, (*(f32 *)((u8 *)(temp_s1) + 8)) + (*(f32 *)((u8 *)(sp110) + 8)) + 8.0f, 268.0f, 0.625f, 216.0f, 0.0f, -8.0f, 24.0f, 0.0f, 0.0f, 0.84375f, 0.0f, 0.0f, 0.75f);
            }
            (*(s32 (**)())0x1009F4)(1, temp_s4);
            (*(s32 *)(sp + 0x58)) = 0.84375f;
            sp5C = 0.75f;
            (*(s32 *)(sp + 0x50)) = 0;
            sp54 = 0;
            temp_f0 = (*(f32 *)((u8 *)(temp_s1) + 8)) + 224.0f;
            sp48 = temp_f0;
            sp40 = temp_f0 - 216.0f;
            temp_f0_2 = (*(f32 *)((u8 *)(temp_s1) + 0xC)) + 104.0f;
            sp44 = temp_f0_2;
            sp4C = temp_f0_2 + 24.0f;
            (*(s32 (**)())0x100600)(&sp40, 0x3F200000);
            (*(s32 (**)())0x100A14)((s32 *) &D_00161AC0);
            (*(s32 (**)())0x1009F4)(4, temp_s4);
            (*(s32 *)(sp + 0x50)) = (*(s64 *)((u8 *)(&D_0016A448) + 0));
            (*(s32 *)(sp + 0x58)) = (*(s64 *)((u8 *)(&D_0016A448) + 8));
            temp_f1 = (*(f32 *)((u8 *)(temp_s1) + 8)) + 84.0f;
            sp40 = temp_f1;
            temp_f0_3 = (*(f32 *)((u8 *)(temp_s1) + 0xC)) + 0.0f;
            sp48 = temp_f1 + 12.0f;
            sp44 = temp_f0_3;
            sp4C = temp_f0_3 + 24.0f;
            (*(s32 (**)())0x100600)(&sp40, (*(s64 *)((u8 *)(&D_0016A448) + 0)), (*(s64 *)((u8 *)(&D_0016A448) + 8)), 0x3F36DB6E);
            if ((*(s32 *)((u8 *)(temp_fp) + 0)) < 4) {
                var_s0 = &D_0016A448 - 0x170;
                temp_f0_4 = (*(f32 *)((u8 *)(temp_s1) + 0xC)) + 0.0f + 24.0f;
                sp44 = temp_f0_4;
                sp4C = temp_f0_4 + 24.0f;
                (*(s32 (**)())0x100600)(&sp40, 0x3F36DB6E);
                temp_f0_5 = (*(f32 *)((u8 *)(temp_s1) + 0xC)) + 0.0f + 48.0f;
                sp44 = temp_f0_5;
                sp4C = temp_f0_5 + 24.0f;
                (*(s32 (**)())0x100600)(&sp40, 0x3F36DB6E);
                sp40 = (*(f32 *)((u8 *)(temp_s1) + 8)) + 84.0f;
                sp44 = (*(f32 *)((u8 *)(temp_s1) + 0xC)) + 0.0f + 24.0f;
                func_0010BD78((*(s32 *)((u8 *)(temp_s3) + 0x18)), -4, &sp40, var_s0, 0x3F36DB6E);
                sp40 += 12.0f;
                func_0010BD78((*(s32 *)((u8 *)(temp_s3) + 0x14)), 4, &sp40, var_s0, 0x3F36DB6E);
                sp40 = (*(f32 *)((u8 *)(temp_s1) + 8)) + 84.0f;
                sp44 = (*(f32 *)((u8 *)(temp_s1) + 0xC)) + 0.0f + 48.0f;
                func_0010BD78((*(s32 *)((u8 *)(temp_s3) + 0x20)), -4, &sp40, var_s0, 0x3F36DB6E);
                sp40 += 12.0f;
                func_0010BD78((*(s32 *)((u8 *)(temp_s3) + 0x1C)), 4, &sp40, var_s0, 0x3F36DB6E);
            } else {
                var_s0 = &D_0016A448 - 0x170;
            }
            sp40 = (*(f32 *)((u8 *)(temp_s1) + 8)) + 84.0f;
            sp44 = (*(f32 *)((u8 *)(temp_s1) + 0xC)) + 0.0f;
            func_0010BD78((*(s32 *)((u8 *)(temp_s3) + 0x10)), -4, &sp40, var_s0, 0x3F36DB6E);
            sp40 += 12.0f;
            func_0010BD78((*(s32 *)((u8 *)(temp_s3) + 0xC)), 4, &sp40, var_s0, 0x3F36DB6E);
            sp68 = 0;
            sp6C = 0;
            sp60 = 1.0f;
            sp64 = 1.0f;
            (*(s32 (**)())0x1009F4)(3, temp_s4);
            func_00118B08(&sp60, &D_001694F8, ((*(f32 *)((u8 *)(temp_s1) + 8)) + 224.0f) - 80.0f, ((*(f32 *)((u8 *)(temp_s1) + 0xC)) + 104.0f) - 16.0f, 0.625f);
            if (*(((*(s32 *)((u8 *)(temp_fp) + 0x58)) * 0x254) + &D_00161B18) < 4) {
                (*(s32 (**)())0x100A14)((s32 *) D_00161AD4);
                temp_a2_2 = *(s32 *)0x1009F4;
                temp_a2_2(3, temp_s4, temp_a2_2);
                func_00118B08(&sp60, (*(*(s32 **)((u8 *)((((*(s32 *)((u8 *)(temp_fp) + 0x58)) * 0x254) + &D_00161B18)) + 0x120)) << 5) + &D_001695B8, (*(f32 *)((u8 *)(temp_s1) + 8)) + 224.0f, (*(f32 *)((u8 *)(temp_s1) + 0xC)) + 104.0f, 0.625f);
            } else {
                (*(s32 (**)())0x1009F4)(1, temp_s4);
                func_00118B08(&sp60, ((*(s8 *)((u8 *)((*(u8 **)((u8 *)((((*(s32 *)((u8 *)(temp_fp) + 0x58)) * 0x254) + &D_00161B18)) + 0x120))) + 0x78)) << 5) + &D_001696B8, (*(f32 *)((u8 *)(temp_s1) + 8)) + 224.0f, (*(f32 *)((u8 *)(temp_s1) + 0xC)) + 104.0f, 0.625f);
            }
            (*(s32 (**)())0x100A14)((s32 *) D_00161AD4);
            (*(s32 (**)())0x1009F4)(3, temp_s4);
            func_00118B08(&sp60, &D_00168090, (*(f32 *)((u8 *)(temp_s1) + 8)) + 4.0f, (*(f32 *)((u8 *)(temp_s1) + 0xC)) + 8.0f, 0.625f);
            if ((*(s32 *)((u8 *)(temp_fp) + 0)) < 4) {
                func_00118B08(&sp60, &D_00168090 + 0x20, (*(f32 *)((u8 *)(temp_s1) + 8)) + 4.0f, (*(f32 *)((u8 *)(temp_s1) + 0xC)) + 8.0f + 24.0f, 0.625f);
                func_00118B08(&sp60, &D_00168090 + 0x40, (*(f32 *)((u8 *)(temp_s1) + 8)) + 4.0f, (*(f32 *)((u8 *)(temp_s1) + 0xC)) + 8.0f + 48.0f, 0.625f);
            }
            if ((*(s32 *)((u8 *)(temp_s3) + 0xE4)) != 0) {
                (*(s32 (**)())0x1009F4)(1, temp_s4);
                func_00118B08(&sp60, &D_00169518, (*(f32 *)((u8 *)(temp_s1) + 8)) + 152.0f, (*(f32 *)((u8 *)(temp_s1) + 0xC)) + 0.0f, 0.625f);
                (*(s32 (**)())0x1009F4)(3, temp_s4);
                if ((*(s32 *)((u8 *)(temp_s3) + 0xE4)) >= 0) {
                    func_00118B08(&sp60, &D_0016A298, (*(f32 *)((u8 *)(temp_s1) + 8)) + 152.0f + 36.0f, (*(f32 *)((u8 *)(temp_s1) + 0xC)) + 0.0f, 0.625f);
                    func_00118B08(&sp60, ((*(s32 *)((u8 *)(temp_s3) + 0xE4)) << 5) + (&D_0016A298 - 0x1C0), (*(f32 *)((u8 *)(temp_s1) + 8)) + 152.0f + 48.0f, (*(f32 *)((u8 *)(temp_s1) + 0xC)) + 0.0f, 0.625f);
                } else {
                    func_00118B08(&sp60, &D_0016A2B8, (*(f32 *)((u8 *)(temp_s1) + 8)) + 152.0f + 36.0f, (*(f32 *)((u8 *)(temp_s1) + 0xC)) + 0.0f, 0.625f);
                    func_00118B08(&sp60, (&D_0016A2B8 - 0x1E0) - ((*(s32 *)((u8 *)(temp_s3) + 0xE4)) << 5), (*(f32 *)((u8 *)(temp_s1) + 8)) + 152.0f + 48.0f, (*(f32 *)((u8 *)(temp_s1) + 0xC)) + 0.0f, 0.625f);
                }
            }
            if ((*(s32 *)((u8 *)(temp_s3) + 0xE8)) != 0) {
                (*(s32 (**)())0x1009F4)(1, temp_s4);
                func_00118B08(&sp60, &D_00169538, (*(f32 *)((u8 *)(temp_s1) + 8)) + 152.0f + 56.0f, (*(f32 *)((u8 *)(temp_s1) + 0xC)) + 0.0f, 0.625f);
                (*(s32 (**)())0x1009F4)(3, temp_s4);
                if ((*(s32 *)((u8 *)(temp_s3) + 0xE8)) >= 0) {
                    func_00118B08(&sp60, &D_0016A298, (*(f32 *)((u8 *)(temp_s1) + 8)) + 152.0f + 92.0f, (*(f32 *)((u8 *)(temp_s1) + 0xC)) + 0.0f, 0.625f);
                    func_00118B08(&sp60, ((*(s32 *)((u8 *)(temp_s3) + 0xE8)) << 5) + (&D_0016A298 - 0x1C0), (*(f32 *)((u8 *)(temp_s1) + 8)) + 152.0f + 104.0f, (*(f32 *)((u8 *)(temp_s1) + 0xC)) + 0.0f, 0.625f);
                } else {
                    func_00118B08(&sp60, &D_0016A2B8, (*(f32 *)((u8 *)(temp_s1) + 8)) + 152.0f + 92.0f, (*(f32 *)((u8 *)(temp_s1) + 0xC)) + 0.0f, 0.625f);
                    func_00118B08(&sp60, (&D_0016A2B8 - 0x1E0) - ((*(s32 *)((u8 *)(temp_s3) + 0xE8)) << 5), (*(f32 *)((u8 *)(temp_s1) + 8)) + 152.0f + 104.0f, (*(f32 *)((u8 *)(temp_s1) + 0xC)) + 0.0f, 0.625f);
                }
            }
            if ((*(s32 *)((u8 *)(temp_s3) + 0xEC)) != 0) {
                (*(s32 (**)())0x1009F4)(1, temp_s4);
                func_00118B08(&sp60, &D_00169558, (*(f32 *)((u8 *)(temp_s1) + 8)) + 152.0f, (*(f32 *)((u8 *)(temp_s1) + 0xC)) + 0.0f + 32.0f, 0.625f);
                (*(s32 (**)())0x1009F4)(3, temp_s4);
                if ((*(s32 *)((u8 *)(temp_s3) + 0xEC)) >= 0) {
                    func_00118B08(&sp60, &D_0016A298, (*(f32 *)((u8 *)(temp_s1) + 8)) + 152.0f + 36.0f, (*(f32 *)((u8 *)(temp_s1) + 0xC)) + 0.0f + 32.0f, 0.625f);
                    func_00118B08(&sp60, ((*(s32 *)((u8 *)(temp_s3) + 0xEC)) << 5) + (&D_0016A298 - 0x1C0), (*(f32 *)((u8 *)(temp_s1) + 8)) + 152.0f + 48.0f, (*(f32 *)((u8 *)(temp_s1) + 0xC)) + 0.0f + 32.0f, 0.625f);
                } else {
                    func_00118B08(&sp60, &D_0016A2B8, (*(f32 *)((u8 *)(temp_s1) + 8)) + 152.0f + 36.0f, (*(f32 *)((u8 *)(temp_s1) + 0xC)) + 0.0f + 32.0f, 0.625f);
                    func_00118B08(&sp60, (&D_0016A2B8 - 0x1E0) - ((*(s32 *)((u8 *)(temp_s3) + 0xEC)) << 5), (*(f32 *)((u8 *)(temp_s1) + 8)) + 152.0f + 48.0f, (*(f32 *)((u8 *)(temp_s1) + 0xC)) + 0.0f + 32.0f, 0.625f);
                }
            }
            if ((*(s32 *)((u8 *)(temp_s3) + 0xF0)) != 0) {
                (*(s32 (**)())0x1009F4)(1, temp_s4);
                func_00118B08(&sp60, &D_00169578, (*(f32 *)((u8 *)(temp_s1) + 8)) + 152.0f + 56.0f, (*(f32 *)((u8 *)(temp_s1) + 0xC)) + 0.0f + 32.0f, 0.625f);
                (*(s32 (**)())0x1009F4)(3, temp_s4);
                if ((*(s32 *)((u8 *)(temp_s3) + 0xF0)) >= 0) {
                    func_00118B08(&sp60, &D_0016A298, (*(f32 *)((u8 *)(temp_s1) + 8)) + 152.0f + 92.0f, (*(f32 *)((u8 *)(temp_s1) + 0xC)) + 0.0f + 32.0f, 0.625f);
                    func_00118B08(&sp60, ((*(s32 *)((u8 *)(temp_s3) + 0xF0)) << 5) + (&D_0016A298 - 0x1C0), (*(f32 *)((u8 *)(temp_s1) + 8)) + 152.0f + 104.0f, (*(f32 *)((u8 *)(temp_s1) + 0xC)) + 0.0f + 32.0f, 0.625f);
                } else {
                    func_00118B08(&sp60, &D_0016A2B8, (*(f32 *)((u8 *)(temp_s1) + 8)) + 152.0f + 92.0f, (*(f32 *)((u8 *)(temp_s1) + 0xC)) + 0.0f + 32.0f, 0.625f);
                    func_00118B08(&sp60, (&D_0016A2B8 - 0x1E0) - ((*(s32 *)((u8 *)(temp_s3) + 0xF0)) << 5), (*(f32 *)((u8 *)(temp_s1) + 8)) + 152.0f + 104.0f, (*(f32 *)((u8 *)(temp_s1) + 0xC)) + 0.0f + 32.0f, 0.625f);
                }
            }
            var_f20 = 0.0f;
            (*(s32 (**)())0x1009F4)(1, temp_s4);
            temp_v1_2 = (*(s32 *)((u8 *)(temp_s3) + 0x9C));
            if (temp_v1_2 & 0x91) {
                if (temp_v1_2 & 0x80) {
                    var_a1 = &D_00168110;
                    var_f12 = (*(f32 *)((u8 *)(temp_s1) + 8)) + 4.0f + 12.0f;
                    var_f13 = (*(f32 *)((u8 *)(temp_s1) + 0xC)) + 76.0f;
                    goto block_36;
                }
                if (temp_v1_2 & 0x10) {
                    var_a1 = &D_00168150;
                    var_f12 = (*(f32 *)((u8 *)(temp_s1) + 8)) + 4.0f + 12.0f;
                    var_f13 = (*(f32 *)((u8 *)(temp_s1) + 0xC)) + 76.0f;
                    goto block_36;
                }
                if (temp_v1_2 & 1) {
                    var_a1 = &D_00168130;
                    var_f12 = (*(f32 *)((u8 *)(temp_s1) + 8)) + 4.0f + 12.0f;
                    var_f13 = (*(f32 *)((u8 *)(temp_s1) + 0xC)) + 76.0f;
block_36:
                    func_00118B08(&sp60, var_a1, var_f12 + 0.0f, var_f13 + 24.0f, 0.625f);
                }
                var_f20 = 0.0f + 24.0f;
            }
            if ((*(s32 *)((u8 *)(temp_s3) + 0x9C)) & 6) {
                if ((*(s32 *)((u8 *)(temp_s3) + 0x9C)) & 4) {
                    var_a1_2 = &D_00168190;
                    var_f12_2 = (*(f32 *)((u8 *)(temp_s1) + 8)) + 4.0f + 12.0f;
                    var_f13_2 = (*(f32 *)((u8 *)(temp_s1) + 0xC)) + 76.0f;
                    goto block_43;
                }
                if ((*(s32 *)((u8 *)(temp_s3) + 0x9C)) & 2) {
                    var_a1_2 = &D_00168170;
                    var_f12_2 = (*(f32 *)((u8 *)(temp_s1) + 8)) + 4.0f + 12.0f;
                    var_f13_2 = (*(f32 *)((u8 *)(temp_s1) + 0xC)) + 76.0f;
block_43:
                    func_00118B08(&sp60, var_a1_2, var_f12_2 + var_f20, var_f13_2 + 24.0f, 0.625f);
                }
                var_f20 += 24.0f;
            }
            if ((*(s32 *)((u8 *)(temp_s3) + 0x9C)) & 8) {
                temp_f12 = (*(f32 *)((u8 *)(temp_s1) + 8)) + 4.0f + 12.0f + var_f20;
                var_f20 += 24.0f;
                func_00118B08(&sp60, &D_001681B0, temp_f12, (*(f32 *)((u8 *)(temp_s1) + 0xC)) + 76.0f + 24.0f, 0.625f);
            }
            if ((*(s32 *)((u8 *)(temp_s3) + 0x9C)) & 0x20) {
                temp_f12_2 = (*(f32 *)((u8 *)(temp_s1) + 8)) + 4.0f + 12.0f + var_f20;
                var_f20 += 24.0f;
                func_00118B08(&sp60, &D_001681D0, temp_f12_2, (*(f32 *)((u8 *)(temp_s1) + 0xC)) + 76.0f + 24.0f, 0.625f);
            }
            if ((*(s32 *)((u8 *)(temp_s3) + 0x9C)) & 0x40) {
                func_00118B08(&sp60, &D_001681F0, (*(f32 *)((u8 *)(temp_s1) + 8)) + 4.0f + 12.0f + var_f20, (*(f32 *)((u8 *)(temp_s1) + 0xC)) + 76.0f + 24.0f, 0.625f);
            }
            if ((*(s32 *)((u8 *)(temp_fp) + 0)) < 4) {
                (*(s32 (**)())0x1009F4)(2, temp_s4);
                func_00118B08(&sp60, (*(*(s32 **)((u8 *)(temp_fp) + 0x120)) << 5) + &D_0016AF98, (*(f32 *)((u8 *)(temp_s1) + 8)) + (*(f32 *)((u8 *)(sp110) + 8)), 268.0f, 0.625f);
            } else if ((*(s32 *)((u8 *)(temp_s3) + 0x12C)) > 0xFFFF) {
                (*(s32 (**)())0x100A14)((s32 *) &D_00161AC0, &D_00161AC0);
                (*(s32 (**)())0x1009F4)(1, temp_s4);
                func_00118B08(&sp60, &D_00169598, (*(f32 *)((u8 *)(temp_s1) + 8)) + 164.0f, (*(f32 *)((u8 *)(temp_s1) + 0xC)) + 60.0f, 0.625f);
                if ((*(s32 *)((u8 *)(temp_s3) + 0x12C)) > 0x1FFFF) {
                    func_00118B08(&sp60, &D_00169598, (*(f32 *)((u8 *)(temp_s1) + 8)) + 164.0f + 28.0f, (*(f32 *)((u8 *)(temp_s1) + 0xC)) + 60.0f, 0.625f);
                    if ((*(s32 *)((u8 *)(temp_s3) + 0x12C)) > 0x2FFFF) {
                        func_00118B08(&sp60, &D_00169598, (*(f32 *)((u8 *)(temp_s1) + 8)) + 164.0f + 56.0f, (*(f32 *)((u8 *)(temp_s1) + 0xC)) + 60.0f, 0.625f);
                    }
                }
            }
            (*(s32 (**)())0x100880)();
            if ((*(s32 *)((u8 *)(temp_fp) + 0)) < 4) {
                (*(s32 (**)())0x100A14)((s32 *) D_00161AD0);
                spA8 = 1.0f;
                spBC = 0.6f;
                spA4 = 1.0f;
                sp8C = 1.0f;
                spD4 = 0.6f;
                sp104 = 0.0f;
                spEC = 0.0f;
                spF0 = 0.0f;
                spC0 = 0.0f;
                sp90 = 0.0f;
                sp108 = 1.0f;
                spD8 = 1.0f;
                temp_f1_2 = (*(f32 *)((u8 *)(temp_s1) + 8)) + 128.0f;
                sp80 = temp_f1_2;
                sp98 = temp_f1_2;
                temp_f0_6 = (*(f32 *)((u8 *)(temp_s1) + 8)) + 128.0f + 51.2f;
                spB0 = temp_f0_6;
                spC8 = temp_f0_6;
                temp_f1_3 = (*(f32 *)((u8 *)(temp_s1) + 8)) + 128.0f + 128.0f;
                spE0 = temp_f1_3;
                spF8 = temp_f1_3;
                temp_f0_7 = (*(f32 *)((u8 *)(temp_s1) + 0xC)) + 0.0f;
                sp84 = temp_f0_7;
                spE4 = temp_f0_7;
                spB4 = temp_f0_7;
                sp100 = 0.5012531f;
                spE8 = 0.5012531f;
                spD0 = 0.5012531f;
                spB8 = 0.5012531f;
                temp_f1_4 = (*(f32 *)((u8 *)(temp_s1) + 0xC)) + 0.0f + 128.0f;
                sp9C = temp_f1_4;
                spFC = temp_f1_4;
                spCC = temp_f1_4;
                spA0 = 0.5012531f;
                sp94 = 0x808080;
                sp88 = 0.5012531f;
                spAC = 0x808080;
                temp_s5 = ((((((((s32)saved_reg_s5 & ~0xFF) | 0x80) & 0xFFFF00FF) | 0x8000) & 0xFF00FFFF) | 0x800000) & 0xFFFFFF) | ((s32) ((*(f32 *)((u8 *)(temp_s1) + 0x10)) * 192.0f) << 0x18);
                spC4 = temp_s5;
                sp10C = temp_s5;
                spF4 = temp_s5;
                spDC = temp_s5;
                (*(s32 (**)())0x100A24)((*(s32 *)((u8 *)(temp_fp) + 0)));
                (*(s32 (**)())0x10061C)(&sp80, 6, (*(s32 (**)())0x1006F4)(), 1);
            }
        }
    }
}
