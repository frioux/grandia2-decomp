/* Parked: score 24835. m2c's draft made to compile; not worked over yet. */
#include "common.h"
#include "slots.h"

extern s32 __fixunssfsi();
extern s32 D_00161AB8;
extern s32 D_00161B18;
extern char D_00164B50[];
extern f32 D_00164E58[];
extern f32 D_001655E8[];
extern void * UnitPartPosition();

void func_00125100(void) {
    s32 sp24;
    s32 sp3C;
    s32 sp54;
    s32 sp6C;
    u8 sp[128];
    f32 sp0;                                        
    s32 sp14;                                       
    s32 sp2C;                                       
    s32 sp44;                                       
    s32 sp5C;                                       
    s32 *var_s2_2;
    s32 *var_s3;
    s32 *var_s3_2;
    f32 temp_f0;
    f32 temp_f1;
    f32 temp_f1_2;
    f32 temp_f1_3;
    f32 temp_f1_4;
    f32 temp_f1_5;
    f32 temp_f1_6;
    f32 temp_f1_7;
    f32 temp_f20;
    f32 temp_f20_2;
    f32 temp_f21;
    f32 temp_f21_2;
    f32 temp_f21_3;
    f32 temp_f21_4;
    f32 temp_f22;
    f32 temp_f22_2;
    f32 temp_f2;
    f32 temp_f2_2;
    f32 temp_f2_3;
    f32 temp_f3;
    f32 temp_f4;
    f32 temp_f4_2;
    f32 temp_f5;
    f32 temp_f5_2;
    f32 temp_f6;
    f32 temp_f6_2;
    f32 var_f0;
    f32 var_f0_2;
    f32 var_f22;
    f32 var_f22_2;
    f32 var_f23;
    f32 var_f24;
    f32 var_f25;
    f32 var_f25_2;
    f32 var_f26;
    f32 var_f27;
    f32 var_f28;
    f32 var_f29;
    s32 temp_v1;
    s32 temp_v1_2;
    s32 temp_v1_3;
    s32 temp_v1_4;
    s32 var_v0;
    u32 var_s1;
    u32 var_s2;
    void *temp_a1;
    void *temp_a1_2;
    void *temp_s0;
    void *temp_v0;
    void *var_s0;
    void *var_s0_2;

    (*(s32 (**)())njSetTextureSlot)(&D_00161AB8);
    (*(s32 (**)())njSetTextureNumSlot)(0);
    (*(void (**)())njDrawTexture3DExStartSlot)(1);
    if (*(f32 *)0x16D760 != 0.0f) {
        (*(f32 *)(sp + 0x28)) = 1.0f;
        (*(f32 *)(sp + 0x40)) = 0.0f;
        sp14 = (*(s32 *)((u8 *)(s32)(D_001655E8) + 0x40)) + (*(s32 *)((u8 *)(s32)(D_001655E8) + 0x44)) + (*(s32 *)((u8 *)(s32)(D_001655E8) + 0x48));
        var_s3 = &D_00161B18;
        sp24 = 0;
        (*(f32 *)(sp + 0x10)) = 0.0f;
        var_s2 = 0;
        (*(f32 *)(sp + 0xC)) = 0.0f;
        (*(f32 *)(sp + 0x58)) = 1.0f;
        sp54 = 0x3F800000;
        sp3C = 0x3F800000;
        do {
            if (((*(s32 *)((u8 *)(s32)(var_s3) + 0x48)) >= 2) && (temp_v1 = (*(s32 *)((u8 *)(s32)(var_s3) + 8)), ((temp_v1 & 4) != 0)) && ((*(f32 *)((u8 *)(s32)(var_s3) + 0xC)) > 0.0f) && (temp_v1 & 1)) {
                temp_a1 = *(void **)0x16D75C;
                temp_s0 = UnitPartPosition(var_s2, 0);
                temp_a1_2 = temp_a1 + 4;
                (*(f32 *)(sp + 0x70)) = (*(f32 *)((u8 *)(s32)(var_s3) + 0x80)) - (*(f32 *)((u8 *)(s32)(temp_a1) + 0));
                (*(f32 *)(sp + 0x74)) = (*(f32 *)((u8 *)(s32)(var_s3) + 0x84)) - (*(f32 *)((u8 *)(s32)(temp_a1) + 4));
                (*(f32 *)(sp + 0x78)) = (*(f32 *)((u8 *)(s32)(var_s3) + 0x88)) - (*(f32 *)((u8 *)(s32)(temp_a1_2) + 4));
                (*(void (**)())njUnitVectorSlot)((sp + 0x70), temp_a1_2);
                temp_f3 = *(s32 *)0x16D760;
                temp_f2 = (((*(f32 *)(sp + 0x70)) - (*(f32 *)((u8 *)(s32)(D_00164B50) + 0x3C))) * temp_f3) + (*(f32 *)((u8 *)(s32)(D_00164B50) + 0x3C));
                temp_f1 = (((*(f32 *)(sp + 0x78)) - (*(f32 *)((u8 *)(s32)(D_00164B50) + 0x44))) * temp_f3) + (*(f32 *)((u8 *)(s32)(D_00164B50) + 0x44));
                (*(f32 *)(sp + 0x70)) = temp_f2;
                (*(f32 *)(sp + 0x78)) = temp_f1;
                temp_f0 = (((*(f32 *)(sp + 0x74)) - (*(f32 *)((u8 *)(s32)(D_00164B50) + 0x40))) * temp_f3) + (*(f32 *)((u8 *)(s32)(D_00164B50) + 0x40));
                (*(f32 *)(sp + 0x74)) = temp_f0;
                (*(f32 *)((u8 *)(s32)(D_00164E58) + 0x18)) = (f32) (-temp_f1 / temp_f0);
                (*(f32 *)((u8 *)(s32)(D_00164E58) + 0x10)) = (f32) (-temp_f2 / temp_f0);
                (*(s32 (**)())njUnitVectorSlot)((sp + 0x70));
                if (!((*(f32 *)(sp + 0x74)) <= -0.999f)) {
                    var_f26 = -(*(f32 (**)())njSqrtSlot)(1.0f - ((*(f32 *)(sp + 0x74)) * (*(f32 *)(sp + 0x74))));
                    temp_f22 = fabsf((*(f32 *)(sp + 0x74)));
                    (*(f32 *)(sp + 0x74)) = 0.0f;
                    (*(s32 (**)())njUnitVectorSlot)((sp + 0x70));
                    var_f25 = temp_f22 * (*(f32 *)(sp + 0x70));
                    var_f23 = -(*(f32 *)(sp + 0x70));
                    var_f24 = (*(f32 *)(sp + 0x78));
                    var_f22 = temp_f22 * (*(f32 *)(sp + 0x78));
                } else {
                    var_f23 = 0.0f;
                    var_f22 = 1.0f;
                    var_f25 = 0.0f;
                    var_f26 = 0.0f;
                    var_f24 = 1.0f;
                }
                (*(s32 (**)())njPushMatrixExSlot)();
                (*(void (**)())njMultiMatrixSlot)(0, D_00164E58);
                if (temp_s0 != 0) {
                    var_s2 += 1;
                    var_s0 = temp_s0 + 0x10;
                    do {
                        temp_f21 = (*(f32 *)((u8 *)(s32)(var_s0) + 0xC));
                        sp14 &= 0xFFFFFF;
                        if ((temp_f21 <= 0.0f) || (temp_f1_2 = (*(f32 *)((u8 *)(s32)(var_s0) + 4)), (temp_f1_2 > 300.0f)) || (temp_f1_2 < 0.0f)) {
                            if (temp_f21 < 0.0f) {
                                var_s0 = 0;
                            }
                        } else {
                            if ((*(s32 *)((u8 *)(s32)(D_001655E8) + 0x3C)) >= 0) {
                                var_f0 = (f32) (*(s32 *)((u8 *)(s32)(D_001655E8) + 0x3C));
                            } else {
                                var_f0 = 2.0f * (f32) (((*(s32 *)((u8 *)(s32)(D_001655E8) + 0x3C)) & 1) | ((u32) (*(s32 *)((u8 *)(s32)(D_001655E8) + 0x3C)) >> 1));
                            }
                            temp_f20 = 300.0f - temp_f1_2;
                            temp_v1_2 = sp14 + (__fixunssfsi(var_f0 * (*(f32 *)((u8 *)(s32)(var_s3) + 0xC)) * temp_f20 * 0.0033333334f) & 0xFF000000);
                            sp2C = temp_v1_2;
                            sp14 = temp_v1_2;
                            temp_f21_2 = temp_f21 * (2.0f - (temp_f20 * 0.0033333334f));
                            sp5C = temp_v1_2;
                            sp44 = temp_v1_2;
                            temp_f1_3 = temp_f21_2 * var_f25;
                            temp_f2_2 = temp_f21_2 * var_f24;
                            temp_f4 = temp_f21_2 * var_f22;
                            temp_f5 = temp_f21_2 * var_f23;
                            temp_f6 = temp_f21_2 * var_f26;
                            sp0 = (*(f32 *)((u8 *)(s32)(var_s0) + 0)) - temp_f1_3;
                            (*(f32 *)(sp + 0x48)) = (*(f32 *)((u8 *)(s32)(var_s0) + 0)) + temp_f1_3;
                            (*(f32 *)(sp + 0x18)) = (*(f32 *)((u8 *)(s32)(var_s0) + 0)) - temp_f2_2;
                            (*(f32 *)(sp + 0x30)) = (*(f32 *)((u8 *)(s32)(var_s0) + 0)) + temp_f2_2;
                            (*(f32 *)(sp + 0x8)) = (*(f32 *)((u8 *)(s32)(var_s0) + 8)) - temp_f4;
                            (*(f32 *)(sp + 0x50)) = (*(f32 *)((u8 *)(s32)(var_s0) + 8)) + temp_f4;
                            (*(f32 *)(sp + 0x20)) = (*(f32 *)((u8 *)(s32)(var_s0) + 8)) - temp_f5;
                            (*(f32 *)(sp + 0x38)) = (*(f32 *)((u8 *)(s32)(var_s0) + 8)) + temp_f5;
                            temp_f1_4 = (*(f32 *)((u8 *)(s32)(var_s0) + 4));
                            (*(f32 *)(sp + 0x1C)) = temp_f1_4;
                            (*(f32 *)(sp + 0x34)) = temp_f1_4;
                            (*(f32 *)(sp + 0x4)) = (*(f32 *)((u8 *)(s32)(var_s0) + 4)) + temp_f6;
                            (*(f32 *)(sp + 0x4C)) = (*(f32 *)((u8 *)(s32)(var_s0) + 4)) - temp_f6;
                            (*(s32 (**)())njDrawTexture3DExSetDataSlot)(sp, 4);
                        }
                        var_s0 += 0x10;
                    } while (var_s0 != 0);
                } else {
                    var_s2 += 1;
                }
                var_s3 += 0x254;
                (*(s32 (**)())njPopMatrixExSlot)();
            } else {
                var_s2 += 1;
                var_s3 += 0x254;
            }
        } while ((s32) var_s2 < 0xC);
        (*(f32 *)((u8 *)(s32)(D_00164E58) + 0x18)) = (f32) (-(*(f32 *)((u8 *)(s32)(D_00164B50) + 0x44)) / (*(f32 *)((u8 *)(s32)(D_00164B50) + 0x40)));
        (*(f32 *)((u8 *)(s32)(D_00164E58) + 0x10)) = (f32) (-(*(f32 *)((u8 *)(s32)(D_00164B50) + 0x3C)) / (*(f32 *)((u8 *)(s32)(D_00164B50) + 0x40)));
    } else {
        (*(s32 (**)())njPushMatrixExSlot)();
        (*(s32 (**)())njMultiMatrixSlot)(0, D_00164E58);
        sp0 = ((s64) ((*(f32 *)((u8 *)(s32)(D_00164B50) + 0x3C))));
        (*(f32 *)(sp + 0x8)) = (*(f32 *)((u8 *)(s32)(D_00164B50) + 0x44));
        (*(s32 (**)())njUnitVectorSlot)(sp);
        var_f25_2 = 0.0f;
        if ((*(f32 *)(sp + 0x4)) <= -0.999f) {
            var_f22_2 = 1.0f;
            var_f28 = 0.0f;
            var_f29 = 0.0f;
            var_f27 = 1.0f;
        } else {
            var_f29 = -(*(s32 (**)())njSqrtSlot)(1.0f - ((*(f32 *)(sp + 0x4)) * (*(f32 *)(sp + 0x4))));
            temp_f22_2 = fabsf((*(f32 *)(sp + 0x4)));
            (*(f32 *)(sp + 0x4)) = 0.0f;
            (*(s32 (**)())njUnitVectorSlot)(sp);
            var_f28 = temp_f22_2 * (*(f32 *)(sp + 0x0));
            var_f25_2 = -(*(f32 *)(sp + 0x0));
            var_f27 = (*(f32 *)(sp + 0x8));
            var_f22_2 = temp_f22_2 * (*(f32 *)(sp + 0x8));
        }
        var_s3_2 = &D_00161B18;
        (*(f32 *)(sp + 0x38)) = 1.0f;
        (*(f32 *)(sp + 0x50)) = 0.0f;
        sp24 = (*(s32 *)((u8 *)(s32)(D_001655E8) + 0x40)) + (*(s32 *)((u8 *)(s32)(D_001655E8) + 0x44)) + (*(s32 *)((u8 *)(s32)(D_001655E8) + 0x48));
        var_s1 = 0;
        (*(f32 *)(sp + 0x34)) = 0.0f;
        (*(f32 *)(sp + 0x20)) = 0.0f;
        (*(f32 *)(sp + 0x1C)) = 0.0f;
        (*(f32 *)(sp + 0x68)) = 1.0f;
        (*(f32 *)(sp + 0x64)) = 1.0f;
        (*(f32 *)(sp + 0x4C)) = 1.0f;
        var_v0 = (*(s32 *)((u8 *)(s32)(&D_00161B18) + 0x48));
loop_7:
        if ((var_v0 >= 2) && (temp_v1_3 = (*(s32 *)((u8 *)(s32)(var_s3_2) + 8)), ((temp_v1_3 & 4) != 0)) && ((*(f32 *)((u8 *)(s32)(var_s3_2) + 0xC)) > 0.0f) && (temp_v1_3 & 1) && (temp_v0 = UnitPartPosition(var_s1, 0), var_s2_2 = var_s3_2 + 0x254, (temp_v0 != 0))) {
            var_s1 += 1;
            var_s0_2 = temp_v0 + 0x10;
            do {
                temp_f21_3 = (*(f32 *)((u8 *)(s32)(var_s0_2) + 0xC));
                sp24 &= 0xFFFFFF;
                if ((temp_f21_3 <= 0.0f) || (temp_f1_5 = (*(f32 *)((u8 *)(s32)(var_s0_2) + 4)), (temp_f1_5 > 300.0f)) || (temp_f1_5 < 0.0f)) {
                    if (temp_f21_3 < 0.0f) {
                        var_s0_2 = 0;
                    }
                } else {
                    if ((*(s32 *)((u8 *)(s32)(D_001655E8) + 0x3C)) >= 0) {
                        var_f0_2 = (f32) (*(s32 *)((u8 *)(s32)(D_001655E8) + 0x3C));
                    } else {
                        var_f0_2 = 2.0f * (f32) (((*(s32 *)((u8 *)(s32)(D_001655E8) + 0x3C)) & 1) | ((u32) (*(s32 *)((u8 *)(s32)(D_001655E8) + 0x3C)) >> 1));
                    }
                    temp_f20_2 = 300.0f - temp_f1_5;
                    temp_v1_4 = sp24 + (__fixunssfsi(var_f0_2 * (*(f32 *)((u8 *)(s32)(var_s3_2) + 0xC)) * temp_f20_2 * 0.0033333334f) & 0xFF000000);
                    sp3C = temp_v1_4;
                    sp24 = temp_v1_4;
                    temp_f21_4 = temp_f21_3 * (2.0f - (temp_f20_2 * 0.0033333334f));
                    sp6C = temp_v1_4;
                    sp54 = temp_v1_4;
                    temp_f1_6 = temp_f21_4 * var_f28;
                    temp_f2_3 = temp_f21_4 * var_f27;
                    temp_f4_2 = temp_f21_4 * var_f22_2;
                    temp_f5_2 = temp_f21_4 * var_f25_2;
                    temp_f6_2 = temp_f21_4 * var_f29;
                    (*(f32 *)(sp + 0x10)) = (*(f32 *)((u8 *)(s32)(var_s0_2) + 0)) - temp_f1_6;
                    (*(f32 *)(sp + 0x58)) = (*(f32 *)((u8 *)(s32)(var_s0_2) + 0)) + temp_f1_6;
                    (*(f32 *)(sp + 0x28)) = (*(f32 *)((u8 *)(s32)(var_s0_2) + 0)) - temp_f2_3;
                    (*(f32 *)(sp + 0x40)) = (*(f32 *)((u8 *)(s32)(var_s0_2) + 0)) + temp_f2_3;
                    (*(f32 *)(sp + 0x18)) = (*(f32 *)((u8 *)(s32)(var_s0_2) + 8)) - temp_f4_2;
                    (*(f32 *)(sp + 0x60)) = (*(f32 *)((u8 *)(s32)(var_s0_2) + 8)) + temp_f4_2;
                    (*(f32 *)(sp + 0x30)) = (*(f32 *)((u8 *)(s32)(var_s0_2) + 8)) - temp_f5_2;
                    (*(f32 *)(sp + 0x48)) = (*(f32 *)((u8 *)(s32)(var_s0_2) + 8)) + temp_f5_2;
                    temp_f1_7 = (*(f32 *)((u8 *)(s32)(var_s0_2) + 4));
                    sp2C = temp_f1_7;
                    sp44 = temp_f1_7;
                    sp14 = (*(f32 *)((u8 *)(s32)(var_s0_2) + 4)) + temp_f6_2;
                    sp5C = (*(f32 *)((u8 *)(s32)(var_s0_2) + 4)) - temp_f6_2;
                    (*(s32 (**)())njDrawTexture3DExSetDataSlot)((sp + 0x10), 4);
                }
                var_s0_2 += 0x10;
            } while (var_s0_2 != 0);
        } else {
            var_s1 += 1;
            var_s2_2 = var_s3_2 + 0x254;
        }
        var_s3_2 = var_s2_2;
        if ((s32) var_s1 < 0xC) {
            var_v0 = (*(s32 *)((u8 *)(s32)(var_s3_2) + 0x48));
            goto loop_7;
        }
        (*(s32 (**)())njPopMatrixExSlot)();
    }
    (*(s32 (**)())njDrawTexture3DExEndSlot)();
}
