/* Parked: score 64488. m2c's draft made to compile; not worked over yet. */
#include "common.h"
#include "slots.h"

extern f32 D_16F940(s32, s32 *, s32);
extern s32 __adddf3(s32, s32);
extern s32 __extendsfdf2(f32, f32);
extern s32 __fixunssfsi();
extern f32 __truncdfsf2(s32);
extern s32 UtilHsvToRgb();
extern void func_0010BD78();
extern void func_00118B08();
extern void func_00135F80();
extern s32 btlFrameCount;
extern s32 D_00161AC0;
extern s32 D_00161AD0;
extern s32 D_00161AD4;
extern s32 btlUnits;
extern s32 D_00164F70;
extern s32 D_001656DC;
extern s32 D_00168090;
extern s32 D_001680F0;
extern s32 D_00168110;
extern s32 D_0016A2D8;
extern s32 D_0016A618;
extern s32 D_16F670;

void IpGaugeDraw(void) {
    s32 sp70;
    u8 sp[160];
    f32 sp20;                                       
    f32 sp24;                                       
    s32 sp28;
    s32 sp2C;
    s64 sp40;
    f32 sp48;                                       
    s32 sp4C;
    s64 sp50;
    f32 sp58;                                       
    s32 sp5C;
    s64 sp60;
    f32 sp68;
    s32 sp6C;
    f32 sp78;
    s32 sp7C;
    s32 sp80;
    s32 (**sp84)();
    s32 (**sp88)();
    s32 (**sp8C)();
    f32 *sp90;
    s32 sp94;
    s32 sp98;
    s32 *var_fp;
    s32 *var_fp_2;
    s32 *var_s6;
    f32 (*temp_a1)();
    f32 (*temp_a1_2)();
    f32 *var_s5;
    f32 temp_f0;
    f32 temp_f0_2;
    f32 temp_f0_3;
    f32 temp_f0_4;
    f32 temp_f1;
    f32 temp_f1_2;
    f32 temp_f1_3;
    f32 temp_f1_4;
    f32 temp_f1_5;
    f32 temp_f20;
    f32 temp_f20_2;
    f32 temp_f20_3;
    f32 temp_f20_4;
    f32 temp_f20_5;
    f32 temp_f20_6;
    f32 temp_f21;
    f32 temp_f21_2;
    f32 temp_f2;
    f32 var_f0;
    f32 var_f20;
    f32 var_f20_2;
    f32 var_f22;
    f32 var_f23;
    s32 *var_s1;
    s32 *var_s2;
    s32 *var_s3;
    s32 *var_s3_2;
    s32 *var_s7;
    s32 *var_s7_2;
    s32 temp_a0;
    s32 temp_f0_5;
    s32 temp_s0;
    s32 temp_v0;
    s32 temp_v0_2;
    s32 temp_v1;
    s32 var_a1;
    s32 var_s0;
    s32 var_s0_2;
    s32 var_s0_3;
    s32 var_s0_4;
    s32 var_s0_5;
    s32 var_s4;
    s32 var_v0;
    s32 var_v0_2;

    (*(s32 (**)())njQuadTextureStartSlot)(1);
    sp84 = (s32 (**)())func_00251F68Slot;
    sp88 = (s32 (**)())func_00251F68Slot;
    sp8C = (s32 (**)())func_00251F68Slot;
    var_a1 = 0x100A14;
    sp90 = (sp + 0x20);
    var_s3 = &D_16F670;
    var_fp = &btlUnits;
    sp80 = 0;
    sp84 = (s32 (**)())njSetQuadTextureSlot;
    sp88 = (s32 (**)())njDrawQuadTextureSlot;
    sp8C = (s32 (**)())njSetTextureSlot;
    do {
        if ((*(s32 *)((u8 *)(s32)(var_fp) + 0x48)) >= 2) {
            if ((*(s32 *)((u8 *)(s32)(var_s3) + 0)) >= 0x10) {
                if ((*(s32 *)((u8 *)(s32)(var_s3) + 4)) == 1) {
                    (*(s32 (**)())njSetTextureSlot)(&D_00161AC0, var_a1);
                    temp_v1 = (*(s32 *)((u8 *)(s32)(var_fp) + 0x134));
                    temp_a0 = (*(s32 *)((u8 *)(s32)(var_fp) + 0x130));
                    if (temp_v1 >= temp_a0) {
                        if (!(btlFrameCount & 4)) {
                            (*(s32 (**)())njSetQuadTextureSlot)(4, 0xFF80FFB0);
                        } else {
                            (*(s32 (**)())njSetQuadTextureSlot)(4, 0xFFA0F0E7);
                        }
                    } else if (temp_v1 <= 0) {
                        (*(s32 (**)())njSetQuadTextureSlot)(4, 0xFFA00000);
                    } else {
                        temp_f2 = (f32) temp_a0;
                        temp_f1 = (f32) temp_v1;
                        if (temp_f1 < (temp_f2 * 0.1f)) {
                            if (!(btlFrameCount & 0x10)) {
                                (*(s32 (**)())njSetQuadTextureSlot)(4, 0xFFF02000);
                            } else {
                                (*(s32 (**)())njSetQuadTextureSlot)(4, 0xFFA00000);
                            }
                        } else if (temp_f1 < (temp_f2 * 0.25f)) {
                            (*(s32 (**)())njSetQuadTextureSlot)(4, 0xFFF07008);
                        } else if (temp_f1 < (temp_f2 * 0.5f)) {
                            (*(s32 (**)())njSetQuadTextureSlot)(4, 0xFFFFE830);
                        } else {
                            (*(s32 (**)())njSetQuadTextureSlot)(4, 0xFFFFFFFF);
                        }
                    }
                    func_0010BD78((*(s32 *)((u8 *)(s32)(var_fp) + 0x134)), -4, sp, &D_0016A2D8, 0x3ECCCCCD, __truncdfsf2(__adddf3(__extendsfdf2((*(f32 *)((u8 *)(s32)(var_s3) + 0x14)) + (*(f32 *)((u8 *)(s32)(var_s3) + 0x24)), (*(f32 *)((u8 *)(s32)(var_s3) + 0x10)) + (*(f32 *)((u8 *)(s32)(var_s3) + 0x20)) + 140.0f), 0)));
                    (*sp84)(6, 0xC0FFFFFF);
                    temp_f20 = (f32) ((btlFrameCount * 4) & 0x1FF) * 0.00390625f;
                    temp_f21 = temp_f20 - 1.0f;
                    temp_f1_2 = (*(f32 *)((u8 *)(s32)(var_s3) + 0x10)) + (*(f32 *)((u8 *)(s32)(var_s3) + 0x20)) + 52.0f + 88.0f;
                    temp_f0 = (*(f32 *)((u8 *)(s32)(var_s3) + 0x14)) + (*(f32 *)((u8 *)(s32)(var_s3) + 0x24)) + 27.5f;
                    (*sp88)(sp, sp88, 0.390625f, temp_f1_2, temp_f0, temp_f1_2 - ((*(f32 *)((u8 *)(s32)(var_s3) + 0x28)) * 88.0f), temp_f0 - 4.0f, temp_f20, 0.1171875f, temp_f20 - (*(f32 *)((u8 *)(s32)(var_s3) + 0x28)), 0.03515625f);
                    (*sp88)(sp, (s32 (**)())0x3EC80000, (*(f32 *)((u8 *)(s32)(var_s3) + 0x10)) + (*(f32 *)((u8 *)(s32)(var_s3) + 0x20)) + 52.0f, temp_f21, 0.4921875f, 0.41015625f);
                    temp_f1_3 = (*(f32 *)((u8 *)(s32)(var_s3) + 0x10)) + (*(f32 *)((u8 *)(s32)(var_s3) + 0x20)) + 52.0f + 88.0f;
                    temp_f0_2 = (*(f32 *)((u8 *)(s32)(var_s3) + 0x14)) + (*(f32 *)((u8 *)(s32)(var_s3) + 0x24)) + 39.5f;
                    (*sp88)(sp, (s32 (**)())0x3EC80000, temp_f1_3, temp_f0_2, temp_f1_3 - ((*(f32 *)((u8 *)(s32)(var_s3) + 0x2C)) * 88.0f), temp_f0_2 - 4.0f, temp_f20, 0.2421875f, temp_f20 - (*(f32 *)((u8 *)(s32)(var_s3) + 0x2C)), 0.16015625f);
                    (*sp88)(sp, (s32 (**)())0x3EC80000, (*(f32 *)((u8 *)(s32)(var_s3) + 0x10)) + (*(f32 *)((u8 *)(s32)(var_s3) + 0x20)) + 52.0f, temp_f21, 0.4921875f, 0.41015625f);
                    temp_f1_4 = (*(f32 *)((u8 *)(s32)(var_s3) + 0x10)) + (*(f32 *)((u8 *)(s32)(var_s3) + 0x20)) + 52.0f + 88.0f;
                    temp_f0_3 = (*(f32 *)((u8 *)(s32)(var_s3) + 0x14)) + (*(f32 *)((u8 *)(s32)(var_s3) + 0x24)) + 51.5f;
                    (*sp88)(sp, sp88, 0.390625f, temp_f1_4, temp_f0_3, temp_f1_4 - ((*(f32 *)((u8 *)(s32)(var_s3) + 0x30)) * 88.0f), temp_f0_3 - 4.0f, temp_f20, 0.3671875f, temp_f20 - (*(f32 *)((u8 *)(s32)(var_s3) + 0x30)), 0.28515625f);
                    (*sp88)(sp, (s32 (**)())0x3EC80000, (*(f32 *)((u8 *)(s32)(var_s3) + 0x10)) + (*(f32 *)((u8 *)(s32)(var_s3) + 0x20)) + 52.0f, temp_f21, 0.4921875f, 0.41015625f);
                    (*sp8C)(D_00161AD0);
                    (*sp84)(sp80 + 4, 0xFFFFFFFF, sp80);
                    temp_f1_5 = ((*(f32 *)((u8 *)(s32)(var_s3) + 0x10)) + (*(f32 *)((u8 *)(s32)(var_s3) + 0x20)) + 0.0f) - 4.0f;
                    temp_f0_4 = ((*(f32 *)((u8 *)(s32)(var_s3) + 0x14)) + (*(f32 *)((u8 *)(s32)(var_s3) + 0x24)) + 4.0f) - 4.0f;
                    (*sp88)(sp, (s32 (**)())0x3EC6731A, temp_f1_5, temp_f0_4, temp_f1_5 + 48.0f + 8.0f, temp_f0_4 + 48.0f + 8.0f, 0.0625f, 0.0625f, 0.93359375f, 0.93359375f);
                    (*sp8C)(D_00161AD4);
                    sp24 = 1.0f;
                    sp20 = 1.0f;
                    sp28 = 0;
                    sp2C = 0;
                    if (((D_00164F70 & 0x1F000000) == 0x10000000) && ((*(s32 *)((u8 *)(s32)(var_fp) + 0x1E8)) != 0)) {
                        (*(s32 (**)())njSetQuadTextureSlot)(2, 0xFFFFFFFF);
                        sp20 = 0.5f;
                        sp24 = 0.5f;
                        var_s5 = sp90;
                        func_00118B08(var_s5, ((*(s32 *)((u8 *)(s32)(var_fp) + 0x1E8)) << 5) + &D_0016A618, (*(f32 *)((u8 *)(s32)(var_s3) + 0x10)) + (*(f32 *)((u8 *)(s32)(var_s3) + 0x20)) + 80.0f, (*(f32 *)((u8 *)(s32)(var_s3) + 0x14)) + (*(f32 *)((u8 *)(s32)(var_s3) + 0x24)) + 52.0f, 0.3875969f);
                        sp20 = 1.0f;
                        sp24 = 1.0f;
                    } else {
                        var_s5 = (sp + 0x20);
                    }
                    (*(s32 (**)())njSetQuadTextureSlot)(3, 0xFFFFFFFF);
                    var_fp += 0x254;
                    sp98 = sp80 + 1;
                    var_s4 = 0;
                    var_s7 = var_s3 + 0xB4;
                    var_s2 = var_s3 + 0x34;
                    var_s1 = var_s3 + 0x40;
                    func_00118B08(var_s5, &D_00168090, ((f32) (s32) (&D_00168090)), (*(f32 *)((u8 *)(s32)(var_s3) + 0x10)) + (*(f32 *)((u8 *)(s32)(var_s3) + 0x20)) + 56.0f, (*(f32 *)((u8 *)(s32)(var_s3) + 0x14)) + (*(f32 *)((u8 *)(s32)(var_s3) + 0x24)) + 8.0f, 0x3ECB2CB3);
                    var_s6 = &D_00168110;
                    do {
                        temp_s0 = var_s4 * 0x10;
                        if (*var_s2 != 0) {
                            temp_f0_5 = *var_s1;
                            sp20 = temp_f0_5;
                            sp24 = temp_f0_5;
                            (*(s32 (**)())njSetQuadTextureSlot)(1, (__fixunssfsi((*(f32 *)((u8 *)(s32)((var_s3 + temp_s0)) + 0x38)) * 4.27819e9f) & 0xFF000000) | 0xFFFFFF);
                            func_00118B08(var_s5, var_s6, (*(f32 *)((u8 *)(s32)(var_s3) + 0x10)) + (*(f32 *)((u8 *)(s32)(var_s3) + 0x20)) + 12.0f + (*(f32 *)((u8 *)(s32)((var_s3 + temp_s0)) + 0x3C)), ((*(f32 *)((u8 *)(s32)(var_s3) + 0x14)) + (*(f32 *)((u8 *)(s32)(var_s3) + 0x24)) + 72.0f) - ((((f32) (*var_s1)) - 1.0f) * 8.0f), -1.0f / (((f32) var_s4 * 0.02f) + -2.52f));
                        }
                        var_s4 += 1;
                        var_s6 += 0x20;
                        var_s2 += 0x10;
                        var_s1 += 0x10;
                    } while (var_s4 < 8);
                    sp20 = 1.0f;
                    sp24 = 1.0f;
                    (*(s32 (**)())njSetTextureSlot)(&D_00161AC0);
                    (*(s32 (**)())njSetQuadTextureSlot)(4, 0xFFFFFFFF);
                    func_00118B08(var_s5, &D_001680F0, (*(f32 *)((u8 *)(s32)(var_s3) + 0x10)) + (*(f32 *)((u8 *)(s32)(var_s3) + 0x20)) + 52.0f, (*(f32 *)((u8 *)(s32)(var_s3) + 0x14)) + (*(f32 *)((u8 *)(s32)(var_s3) + 0x24)) + 27.5f, 0.39370078f);
                    func_00118B08(var_s5, &D_001680F0, (*(f32 *)((u8 *)(s32)(var_s3) + 0x10)) + (*(f32 *)((u8 *)(s32)(var_s3) + 0x20)) + 52.0f, (*(f32 *)((u8 *)(s32)(var_s3) + 0x14)) + (*(f32 *)((u8 *)(s32)(var_s3) + 0x24)) + 39.5f, 0.39370078f);
                    func_00118B08(var_s5, &D_001680F0, (*(f32 *)((u8 *)(s32)(var_s3) + 0x10)) + (*(f32 *)((u8 *)(s32)(var_s3) + 0x20)) + 52.0f, (*(f32 *)((u8 *)(s32)(var_s3) + 0x14)) + (*(f32 *)((u8 *)(s32)(var_s3) + 0x24)) + 51.5f, 0.39370078f);
                } else {
                    var_s7 = var_s3 + 0xB4;
                    var_fp += 0x254;
                    sp98 = sp80 + 1;
                }
            } else {
                var_s7 = var_s3 + 0xB4;
                var_fp += 0x254;
                sp98 = sp80 + 1;
            }
        } else {
            var_s7 = var_s3 + 0xB4;
            var_fp += 0x254;
            sp98 = sp80 + 1;
        }
        var_a1 = sp98;
        var_s3 = var_s7;
        sp80 = var_a1;
    } while (var_a1 < 4);
    (*(s32 (**)())njQuadTextureEndSlot)();
    if (D_001656DC == 0) {
        var_s3_2 = &D_16F670;
        var_fp_2 = &btlUnits;
        (*(s32 (**)())njColorBlendingModeSlot)(0, 8, &D_16F670, &btlUnits);
        sp80 = 0;
        (*(s32 (**)())njColorBlendingModeSlot)(1, 0xA);
        do {
            if ((*(s32 *)((u8 *)(s32)(var_fp_2) + 0x48)) >= 2) {
                if (*var_s3_2 >= 0x10) {
                    if (*(s16 *)(*(s32 **)((u8 *)(s32)(var_fp_2) + 0x120)) == 3) {
                        sp48 = 0.3846154f;
                        sp78 = 0.3846154f;
                        sp68 = 0.3846154f;
                        sp58 = 0.3846154f;
                        if ((*(s32 *)((u8 *)(s32)(D_16F940) + -0x6C0)) != 1) {
                            if ((*(s32 *)((u8 *)(s32)(D_16F940) + -0x6C0)) < 2) {
                                if ((*(s32 *)((u8 *)(s32)(D_16F940) + -0x6C0)) != 0) {
                                    var_s7_2 = var_s3_2 + 0xB4;
                                    var_fp_2 += 0x254;
                                    sp98 = sp80 + 1;
                                } else {
                                    var_fp_2 += 0x254;
                                    var_s0 = 0;
                                    sp98 = sp80 + 1;
                                    var_s7_2 = var_s3_2 + 0xB4;
                                    do {
                                        var_f22 = (*(f32 *)((u8 *)(s32)(D_16F940) + 4)) + ((f32) var_s0 * 4.0f);
                                        if (var_f22 > 8.0f) {
                                            var_f22 -= 8.0f;
                                        }
                                        sp94 = var_s0 + 1;
                                        var_f23 = 3.0f;
                                        temp_v0 = UtilHsvToRgb((s32) ((((0.9f - ((*(f32 *)((u8 *)(s32)(D_16F940) + 8)) * 0.8f)) + ((*(f32 (**)())njSinSlot)(btlFrameCount << 8, D_16F940) * 0.1f)) * 45056.0f) + 1024.0f), 0x3F800000, 0x3F400000);
                                        sp6C = temp_v0;
                                        sp7C = temp_v0;
                                        func_00135F80(&sp60, var_s3_2, var_f22, (*(f32 *)((u8 *)(s32)(D_16F940) + 8)) * 0.6f);
loop_49:
                                        sp40 = sp60;
                                        sp48 = (s64) sp68;
                                        sp50 = sp70;
                                        sp58 = (s64) sp78;
                                        var_f0 = (*(f32 (**)())njFractionSlot)(sp60, (s64) sp68, var_f22);
                                        if (var_f0 == 0.0f) {
                                            var_f0 = 1.0f;
                                        }
                                        if (var_f23 <= var_f0) {
                                            var_f0 = var_f23;
                                        }
                                        var_f22 -= var_f0;
                                        var_f23 -= var_f0;
                                        if (var_f22 < 0.0f) {
                                            var_f22 += 8.0f;
                                        }
                                        temp_f21_2 = var_f23 / 3.0f;
                                        temp_f20_2 = temp_f21_2 * 4.27819e9f;
                                        sp6C = (sp6C & 0xFFFFFF) | (__fixunssfsi(temp_f20_2) & 0xFF000000);
                                        sp7C = (sp7C & 0xFFFFFF) | (__fixunssfsi(temp_f20_2 * temp_f21_2 * temp_f21_2 * temp_f21_2) & 0xFF000000);
                                        func_00135F80(&sp60, var_s3_2, var_f22, (*(f32 *)((u8 *)(s32)(D_16F940) + 8)) * 0.6f);
                                        (*(s32 (**)())njDrawPolygonSlot)(&sp40, 4, 1);
                                        var_s0 = sp94;
                                        if (var_f23 > 0.0f) {
                                            goto loop_49;
                                        }
                                    } while (var_s0 < 2);
                                }
                            } else if ((*(s32 *)((u8 *)(s32)(D_16F940) + -0x6C0)) < 4) {
                                sp7C = 0xFF0000;
                                sp5C = 0xFF0000;
                                if ((*(s32 *)((u8 *)(s32)(D_16F940) + -0x6C0)) == 2) {
                                    temp_a1 = *(s32 *)njSinSlot;
                                    var_f20 = 2.0f * temp_a1((btlFrameCount & 0x7F) * 0xA0, *temp_a1, sp80) * (*(f32 *)((u8 *)(s32)(D_16F940) + 8));
                                    var_v0 = ((0x80 - (btlFrameCount & 0x7F)) * 0x01FE0000) & 0xFF000000;
                                } else {
                                    temp_f20_3 = 1.0f - (*(f32 *)((u8 *)(s32)(D_16F940) + 8));
                                    var_f20 = (temp_f20_3 * temp_f20_3 * 10.0f) + 2.0f;
                                    var_v0 = __fixunssfsi(4e-45f, sp80, sp80, (*(f32 *)((u8 *)(s32)(D_16F940) + 8)) * 4.27819e9f) & 0xFF000000;
                                }
                                temp_v0_2 = var_v0 + 0xFF0000;
                                sp4C = temp_v0_2;
                                sp6C = temp_v0_2;
                                sp98 = sp80 + 1;
                                func_00135F80(&sp60, var_s3_2, 7.0f, var_f20);
                                var_fp_2 += 0x254;
                                var_s0_2 = 0;
                                var_s7_2 = var_s3_2 + 0xB4;
                                do {
                                    sp40 = sp60;
                                    sp48 = (s64) sp68;
                                    sp50 = sp70;
                                    sp58 = (s64) sp78;
                                    func_00135F80(&sp60, var_s3_2, (f32) var_s0_2, var_f20);
                                    var_s0_2 += 1;
                                    (*(s32 (**)())njDrawPolygonSlot)(&sp40, 4, 1);
                                } while (var_s0_2 < 8);
                                if ((*(s32 *)((u8 *)(s32)(D_16F940) + -0x6C0)) == 2) {
                                    temp_a1_2 = *(s32 *)njSinSlot;
                                    var_f20_2 = 2.0f * temp_a1_2(((btlFrameCount + 0x30) & 0x7F) * 0xA0, temp_a1_2) * (*(f32 *)((u8 *)(s32)(D_16F940) + 8));
                                    var_v0_2 = (((0x80 - ((btlFrameCount + 0x30) & 0x7F)) * 0x01FE0000) & 0xFF000000) + 0xFF0000;
                                } else {
                                    temp_f20_4 = 1.0f - (*(f32 *)((u8 *)(s32)(D_16F940) + 8));
                                    var_f20_2 = (temp_f20_4 * temp_f20_4 * temp_f20_4 * temp_f20_4 * 8.0f) + 1.0f;
                                    var_v0_2 = (__fixunssfsi((*(f32 *)((u8 *)(s32)(D_16F940) + 8)) * 4.27819e9f) & 0xFF000000) + 0xFF0000;
                                }
                                sp4C = var_v0_2;
                                sp6C = var_v0_2;
                                func_00135F80(&sp60, var_s3_2, 7.0f, var_f20_2);
                                var_s0_3 = 0;
                                do {
                                    sp40 = sp60;
                                    sp48 = (s64) sp68;
                                    sp50 = sp70;
                                    sp58 = (s64) sp78;
                                    func_00135F80(&sp60, var_s3_2, (*(f32 *)(sp + 0x70)), ((f32) ((s64) sp78)), (f32) var_s0_3, var_f20_2);
                                    var_s0_3 += 1;
                                    (*(s32 (**)())njDrawPolygonSlot)(&sp40, 4, 1);
                                } while (var_s0_3 < 8);
                            } else {
                                var_s7_2 = var_s3_2 + 0xB4;
                                var_fp_2 += 0x254;
                                sp98 = sp80 + 1;
                            }
                        } else {
                            temp_f20_5 = (*(f32 *)((u8 *)(s32)(D_16F940) + 8)) * (*(f32 *)((u8 *)(s32)(D_16F940) + 8)) * 12.0f;
                            sp5C = 0xFFFFFF;
                            sp4C = 0xC0FFFF00;
                            sp7C = 0xFFFFFF;
                            sp6C = 0xC0FFFF00;
                            func_00135F80(&sp60, var_s3_2, (*(f32 *)&sp80), 7.0f, temp_f20_5);
                            var_fp_2 += 0x254;
                            var_s0_4 = 0;
                            var_s7_2 = var_s3_2 + 0xB4;
                            sp98 = sp80 + 1;
                            do {
                                sp40 = sp60;
                                sp48 = (s64) sp68;
                                sp50 = sp70;
                                sp58 = (s64) sp78;
                                func_00135F80(&sp60, var_s3_2, ((f32) ((s64) sp78)), (f32) var_s0_4, temp_f20_5);
                                var_s0_4 += 1;
                                (*(s32 (**)())njDrawPolygonSlot)(&sp40, 4, 1);
                            } while (var_s0_4 < 8);
                            var_s0_5 = 0;
                            temp_f20_6 = (*(f32 *)((u8 *)(s32)(D_16F940) + 8)) * (*(f32 *)((u8 *)(s32)(D_16F940) + 8)) * (*(f32 *)((u8 *)(s32)(D_16F940) + 8)) * (*(f32 *)((u8 *)(s32)(D_16F940) + 8)) * 12.0f;
                            func_00135F80(&sp60, var_s3_2, 7.0f, temp_f20_6);
                            do {
                                sp40 = sp60;
                                sp48 = (s64) sp68;
                                sp50 = sp70;
                                sp58 = (s64) sp78;
                                func_00135F80(&sp60, var_s3_2, (f32) var_s0_5, temp_f20_6);
                                var_s0_5 += 1;
                                (*(s32 (**)())njDrawPolygonSlot)(&sp40, 4, 1);
                            } while (var_s0_5 < 8);
                        }
                    } else {
                        var_s7_2 = var_s3_2 + 0xB4;
                        var_fp_2 += 0x254;
                        sp98 = sp80 + 1;
                    }
                } else {
                    var_s7_2 = var_s3_2 + 0xB4;
                    var_fp_2 += 0x254;
                    sp98 = sp80 + 1;
                }
            } else {
                var_s7_2 = var_s3_2 + 0xB4;
                var_fp_2 += 0x254;
                sp98 = sp80 + 1;
            }
            sp80 = sp98;
            var_s3_2 = var_s7_2;
        } while (sp98 < 4);
        (*(s32 (**)())njColorBlendingModeSlot)(0, 8);
        (*(s32 (**)())njColorBlendingModeSlot)(1, 6);
    }
}
