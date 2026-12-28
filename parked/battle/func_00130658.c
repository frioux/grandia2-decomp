/* Parked: score 15400. m2c's draft made to compile; not worked over yet. */
#include "common.h"
#include "slots.h"

extern void BattleFree(s32);
extern s32 __divdf3(s32, s64);
extern s32 __extendsfdf2(f32);
extern s32 __fixdfsi(s32);
extern s32 __muldf3(s32, s64);
extern s32 func_0010F410(s32);
extern s64 D_00167E90;
extern s64 D_00167E98;
extern s64 D_00167EA0;
extern s64 D_00167EA8;
extern s32 D_16F2E8;

void func_00130658(void) {
    s32 saved_reg_s4;
    u8 sp[48];
    f32 sp10;
    s32 sp14;
    f32 sp18;
    s32 sp20;
    s32 sp24;
    f32 *sp28;
    s32 (*temp_a2_2)(s32, s32, s32);
    s32 (*temp_a3_2)(s32, f32 *, void *, f32);
    f32 (*temp_a0)(s32, f32);
    f32 (*temp_a0_2)(s32, f32, f32);
    f32 (*temp_a0_3)(s32, f32);
    f32 *var_a0;
    f32 temp_f0;
    f32 temp_f0_2;
    f32 temp_f12;
    f32 temp_f12_2;
    f32 temp_f20;
    f32 temp_f5;
    s32 temp_s0;
    s32 temp_s0_3;
    s32 temp_s0_4;
    s32 temp_s3_2;
    s32 temp_s7;
    s32 temp_t1;
    s32 temp_t2;
    s32 temp_v0_6;
    s32 temp_v1;
    s32 temp_v1_2;
    s32 var_a0_2;
    s32 var_a1;
    s32 var_fp;
    s32 var_s2;
    s32 var_s2_2;
    s32 var_s3;
    s32 var_s4;
    s32 var_s5;
    s32 var_s6;
    s32 var_v1;
    u32 temp_s3;
    u8 temp_a0_4;
    u8 temp_a1;
    u8 temp_a3;
    u8 temp_t1_2;
    void *temp_a2;
    void *temp_s0_2;
    void *temp_s0_5;
    void *temp_s1;
    void *temp_v0;
    void *temp_v0_2;
    void *temp_v0_3;
    void *temp_v0_4;
    void *temp_v0_5;
    void *var_v0;

    var_s4 = saved_reg_s4;
    var_s5 = 0;
    sp28 = &sp10;
    do {
        temp_s1 = *(s32 *)((var_s5 * 4) + &D_16F2E8);
        if (temp_s1 != 0) {
            sp20 = 0;
            var_fp = 0;
            temp_s7 = func_0010F410(((*(s32 *)((u8 *)(s32)(temp_s1) + 0x1C)) + 1) << 5);
            (*(s32 (**)())njPushMatrixExSlot)();
            (*(void (**)())njUnitMatrixSlot)(0);
            temp_a0 = *(f32 (**)())njSqrtSlot;
            temp_v0 = ((*(s32 *)((u8 *)(s32)(temp_s1) + 0x10)) * 0x18) + (*(s32 *)((u8 *)(s32)(temp_s1) + 0xC));
            temp_f0 = (*(f32 *)((u8 *)(s32)(temp_v0) + 0x14));
            temp_f12 = (*(f32 *)((u8 *)(s32)(temp_v0) + 0xC));
            if (temp_a0(temp_a0, (temp_f12 * temp_f12) + (temp_f0 * temp_f0)) >= 1.0f) {
                temp_a0_2 = *(f32 (**)())atan2fSlot;
                temp_v0_2 = ((*(s32 *)((u8 *)(s32)(temp_s1) + 0x10)) * 0x18) + (*(s32 *)((u8 *)(s32)(temp_s1) + 0xC));
                sp20 = __fixdfsi(__divdf3(__muldf3(__extendsfdf2(temp_a0_2(temp_a0_2, (*(f32 *)((u8 *)(s32)(temp_v0_2) + 0xC)), (*(f32 *)((u8 *)(s32)(temp_v0_2) + 0x14)))), 0x81E0 << 0x2F), D_00167E90));
            }
            (*(void (**)())njRotateYSlot)(0, sp20);
            temp_a0_3 = *(f32 (**)())acosfSlot;
            (*(s32 (**)())njRotateXSlot)(0, __fixdfsi(__divdf3(__muldf3(__extendsfdf2(temp_a0_3(temp_a0_3, (*(f32 *)((u8 *)(s32)((((*(s32 *)((u8 *)(s32)(temp_s1) + 0x10)) * 0x18) + (*(s32 *)((u8 *)(s32)(temp_s1) + 0xC)))) + 0x10)))), 0x81E0 << 0x2F), D_00167E98)));
            temp_s3 = (*(u32 *)((u8 *)(s32)(temp_s1) + 0x28));
            var_a0 = (*(f32 **)((u8 *)(s32)(temp_s1) + 4));
            temp_t1 = (*(s32 *)((u8 *)(s32)(temp_s1) + 0x1C));
            var_s2 = temp_t1;
            temp_s3_2 = (temp_s3 & 0xFFFFFF) | ((s32) ((f32) (temp_s3 >> 0x18) * *var_a0) << 0x18);
            if (temp_t1 >= 0) {
                sp24 = var_s5 + 1;
loop_8:
                temp_s0 = var_s2 << 0x10;
                temp_s0_2 = temp_s7 + (var_s2 << 5);
                temp_a2 = temp_s0_2;
                var_s2 -= 1;
                (*(s32 (**)())njCalcPointSlot)(0, sp, temp_a2, (f32) (*(s32 *)((u8 *)(s32)(temp_s1) + 0x20)) * (*(f32 (**)())njCosSlot)(temp_s0 / (s32) (*(s32 *)((u8 *)(s32)(temp_s1) + 0x1C)), (f32) (*(s32 *)((u8 *)(s32)(temp_s1) + 0x20)) * (*(f32 (**)())njSinSlot)(temp_s0 / (*(s32 *)((u8 *)(s32)(temp_s1) + 0x1C)))));
                var_a0 = (f32 *) ((*(s32 *)((u8 *)(s32)(temp_s1) + 0x10)) * 0x18);
                (*(s32 *)((u8 *)(s32)(temp_s0_2) + 0xC)) = temp_s3_2;
                temp_v0_3 = (*(s32 *)((u8 *)(s32)(temp_s1) + 0xC)) + var_a0;
                (*(f32 *)((u8 *)(s32)(temp_s0_2) + 0)) = (f32) ((*(f32 *)((u8 *)(s32)(temp_s0_2) + 0)) + (*(f32 *)((u8 *)(s32)(temp_v0_3) + 0)));
                (*(f32 *)((u8 *)(s32)(temp_s0_2) + 4)) = (f32) ((*(f32 *)((u8 *)(s32)(temp_s0_2) + 4)) + (*(f32 *)((u8 *)(s32)(temp_v0_3) + 4)));
                (*(f32 *)((u8 *)(s32)(temp_s0_2) + 8)) = (f32) ((*(f32 *)((u8 *)(s32)(temp_s0_2) + 8)) + (*(f32 *)((u8 *)(s32)((temp_v0_3 + 4)) + 4)));
                if (var_s2 >= 0) {
                    goto loop_8;
                }
            } else {
                sp24 = var_s5 + 1;
            }
            var_s6 = 1;
            (*(s32 (**)())njPopMatrixExSlot)(var_a0);
            if ((*(s32 *)((u8 *)(s32)(temp_s1) + 0x18)) > 1) {
                do {
                    (*(s32 (**)())njPushMatrixExSlot)();
                    (*(void (**)())njUnitMatrixSlot)(0);
                    var_v1 = (*(s32 *)((u8 *)(s32)(temp_s1) + 0x10)) - var_s6;
                    if (var_v1 < 0) {
                        var_v1 += (*(s32 *)((u8 *)(s32)(temp_s1) + 0x14));
                    }
                    temp_s0_3 = var_v1 * 0x18;
                    temp_v0_4 = temp_s0_3 + (*(s32 *)((u8 *)(s32)(temp_s1) + 0xC));
                    temp_f0_2 = (*(f32 *)((u8 *)(s32)(temp_v0_4) + 0x14));
                    temp_f12_2 = (*(f32 *)((u8 *)(s32)(temp_v0_4) + 0xC));
                    if ((*(s32 (**)())njSqrtSlot)(((((temp_f12_2 * temp_f12_2) + (temp_f0_2 * temp_f0_2))))) >= 1.0f) {
                        temp_v0_5 = temp_s0_3 + (*(s32 *)((u8 *)(s32)(temp_s1) + 0xC));
                        temp_v0_6 = __fixdfsi(__divdf3(__muldf3(__extendsfdf2((*(s32 (**)())atan2fSlot)((*(f32 (**)())((u8 *)(s32)(temp_v0_5) + 0xC)), (*(f32 *)((u8 *)(s32)(temp_v0_5) + 0x14)))), 0x81E0 << 0x2F), D_00167EA0));
                        temp_v1 = ((temp_v0_6 - sp20) + 0x4000) & 0xFFFF;
                        sp20 = temp_v0_6;
                        var_fp = (temp_v1 > 0x7FFF) ? (var_fp ^ 0x8000) : var_fp;
                    }
                    (*(s32 (**)())njRotateYSlot)(0, sp20);
                    temp_a2_2 = *(s32 *)njRotateXSlot;
                    temp_a2_2(0, __fixdfsi(__divdf3(__muldf3(__extendsfdf2((*(s32 (**)())acosfSlot)((*(f32 (**)())((u8 *)(s32)((temp_s0_3 + (*(s32 *)((u8 *)(s32)(temp_s1) + 0xC)))) + 0x10)))), 0x81E0 << 0x2F), D_00167EA8)), temp_a2_2);
                    temp_a0_4 = (*(u8 *)(s32)((u8 *)(s32)(temp_s1) + 0x2B));
                    temp_a1 = (*(u8 *)(s32)((u8 *)(s32)(temp_s1) + 0x2A));
                    temp_a3 = (*(u8 *)(s32)((u8 *)(s32)(temp_s1) + 0x29));
                    temp_f5 = (f32) var_s6 / (f32) ((*(s32 *)((u8 *)(s32)(temp_s1) + 0x18)) - 1);
                    temp_t1_2 = (u8) (*(u32 *)((u8 *)(s32)(temp_s1) + 0x28));
                    temp_t2 = (*(s32 *)((u8 *)(s32)(temp_s1) + 0x20));
                    var_a1 = 0xFFFF00FF;
                    var_s2_2 = (*(s32 *)((u8 *)(s32)(temp_s1) + 0x1C));
                    sp14 = 0;
                    var_a0_2 = (s32) ((((f32) ((*(u8 *)(s32)((u8 *)(s32)(temp_s1) + 0x2F)) - temp_a0_4) * temp_f5) + (f32) temp_a0_4) * *(s32 *)(*(f32 **)((u8 *)(s32)(temp_s1) + 4))) << 0x18;
                    var_s4 = (((((var_s4 & 0xFFFFFF & 0xFFFF) | var_a0_2 | (((s32) (((f32) ((*(u8 *)(s32)((u8 *)(s32)(temp_s1) + 0x2E)) - temp_a1) * temp_f5) + (f32) temp_a1) & 0xFF) << 0x10)) & 0xFFFF00FF) | (((s32) (((f32) ((*(u8 *)(s32)((u8 *)(s32)(temp_s1) + 0x2D)) - temp_a3) * temp_f5) + (f32) temp_a3) & 0xFF) << 8)) & ~0xFF) | ((s32) (((f32) ((*(u8 *)(s32)((u8 *)(s32)(temp_s1) + 0x2C)) - temp_t1_2) * temp_f5) + (f32) temp_t1_2) & 0xFF);
                    temp_f20 = ((f32) ((*(s32 *)((u8 *)(s32)(temp_s1) + 0x24)) - temp_t2) * temp_f5) + (f32) temp_t2;
                    if (var_s2_2 >= 0) {
                        var_s3 = var_s6 + 1;
loop_19:
                        temp_s0_4 = var_s2_2 << 0x10;
                        sp10 = temp_f20 * (*(s32 (**)())njSinSlot)((temp_s0_4 / (*(s32 *)((u8 *)(s32)(temp_s1) + 0x1C))) + var_fp, var_a1);
                        temp_s0_5 = temp_s7 + (var_s2_2 << 5) + ((var_s6 & 1) * 0x10);
                        temp_a3_2 = *(s32 *)njCalcPointSlot;
                        sp18 = temp_f20 * (*(s32 (**)())njCosSlot)((temp_s0_4 / (s32) (*(s32 *)((u8 *)(s32)(temp_s1) + 0x1C))) + var_fp);
                        temp_a3_2(0, sp28, temp_s0_5, (*(f32 *)&temp_a3_2));
                        var_s2_2 -= 1;
                        var_a1 = (*(s32 *)((u8 *)(s32)(temp_s1) + 0xC));
                        temp_v1_2 = (*(s32 *)((u8 *)(s32)(temp_s1) + 0x10)) - var_s6;
                        var_a0_2 = temp_v1_2 * 0x18;
                        var_v0 = var_a0_2 + var_a1;
                        if (temp_v1_2 < 0) {
                            var_v0 = ((temp_v1_2 + (*(s32 *)((u8 *)(s32)(temp_s1) + 0x14))) * 0x18) + var_a1;
                        }
                        (*(s32 *)((u8 *)(s32)(temp_s0_5) + 0xC)) = var_s4;
                        (*(f32 *)((u8 *)(s32)(temp_s0_5) + 0)) = (f32) ((*(f32 *)((u8 *)(s32)(temp_s0_5) + 0)) + (*(f32 *)((u8 *)(s32)(var_v0) + 0)));
                        (*(f32 *)((u8 *)(s32)(temp_s0_5) + 4)) = (f32) ((*(f32 *)((u8 *)(s32)(temp_s0_5) + 4)) + (*(f32 *)((u8 *)(s32)(var_v0) + 4)));
                        (*(f32 *)((u8 *)(s32)(temp_s0_5) + 8)) = (f32) ((*(f32 *)((u8 *)(s32)(temp_s0_5) + 8)) + (*(f32 *)((u8 *)(s32)((var_v0 + 4)) + 4)));
                        if (var_s2_2 >= 0) {
                            goto loop_19;
                        }
                    } else {
                        var_s3 = var_s6 + 1;
                    }
                    var_s6 = var_s3;
                    (*(s32 (**)())njPopMatrixExSlot)((f32 *) var_a0_2, var_a1);
                    (*(void (**)())njDrawPolygon3DExSetDataSlot)(temp_s7, ((*(s32 *)((u8 *)(s32)(temp_s1) + 0x1C)) + 1) * 2);
                } while (var_s6 < (*(s32 *)((u8 *)(s32)(temp_s1) + 0x18)));
            }
            BattleFree(temp_s7);
        } else {
            sp24 = var_s5 + 1;
        }
        var_s5 = sp24;
    } while (var_s5 < 0x10);
}
