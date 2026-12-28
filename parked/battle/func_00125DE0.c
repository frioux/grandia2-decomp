/* Parked: score 17190. m2c's draft made to compile; not worked over yet. */
#include "common.h"
#include "slots.h"

extern s32 __divdf3(s32, s64);
extern s32 __extendsfdf2(f32);
extern s32 __fixdfsi(s32);
extern s32 __muldf3(s32, s64);
extern s32 btlCameraShot;
extern s32 D_00165778;
extern s64 D_00167A38;
extern s64 D_00167A40;
extern s64 D_00167A48;

void func_00125DE0(void *arg0) {
    u8 sp[48];
    f32 (*temp_a1)();
    f32 (*temp_a1_2)();
    f32 temp_f0;
    f32 temp_f12;
    f32 temp_f12_2;
    f32 temp_f1;
    f32 temp_f20;
    f32 temp_f20_2;
    f32 temp_f3;
    f32 var_f0;
    f32 var_f0_2;
    f32 var_f0_3;
    f32 var_f1;
    s32 temp_s0;
    s32 temp_v0;
    s32 temp_v0_2;
    s64 temp_s1;
    s64 temp_s1_2;
    s64 temp_s2;
    s64 temp_s2_2;
    s64 temp_s5;
    s64 temp_s6;
    void *temp_a0;
    void *temp_a0_2;
    void *temp_s0_2;
    void *temp_s0_3;
    void *temp_v0_3;
    void *temp_v0_4;
    void *temp_v1;
    void *temp_v1_2;
    void *temp_v1_3;
    void *temp_v1_4;

    temp_v0 = (*(s32 *)((u8 *)(s32)((*(void **)((u8 *)(s32)(&D_00165778) + 4))) + 4)) - 1;
    if (temp_v0 >= 0) {
        var_f1 = (f32) temp_v0;
    } else {
        var_f1 = 2.0f * (f32) ((temp_v0 & 1) | ((u32) temp_v0 >> 1));
    }
    if (var_f1 <= (*(f32 *)((u8 *)(s32)(&D_00165778) + 0xC))) {
        temp_v0_2 = (*(s32 *)((u8 *)(s32)((*(void **)((u8 *)(s32)(&D_00165778) + 4))) + 4)) - 1;
        if (temp_v0_2 >= 0) {
            var_f0 = (f32) temp_v0_2;
        } else {
            var_f0 = 2.0f * (f32) ((temp_v0_2 & 1) | ((u32) temp_v0_2 >> 1));
        }
        (*(f32 *)((u8 *)(s32)(&D_00165778) + 0xC)) = var_f0;
    }
    ((s32 (*)())*(s32 *)func_00256EC0_2Slot)((*(s32 *)((u8 *)(s32)(&D_00165778) + 0)), (*(void **)((u8 *)(s32)(&D_00165778) + 4)), (*(f32 *)((u8 *)(s32)(&D_00165778) + 0xC)));
    if ((*(s32 *)((u8 *)(s32)(&D_00165778) + 0x30)) == 0) {
        temp_v1 = *(void **)0x1020A4;
        temp_a1 = (f32 (*)())*(s32 *)acosfSlot;
        temp_f3 = (*(f32 *)((u8 *)(s32)(temp_v1) + 4));
        (*(s32 *)((u8 *)(s32)(&btlCameraShot) + 0)) = 0x1000;
        (*(f32 *)((u8 *)(s32)(arg0) + 0x44)) = temp_f3;
        temp_s6 = 0x81E0 << 0x2F;
        temp_s5 = D_00167A38;
        (*(f32 *)((u8 *)(s32)(arg0) + 0x44)) = (f32) (temp_f3 + (((*(f32 *)((u8 *)(s32)(&D_00165778) + 0x1C)) * -(*(f32 *)((u8 *)(s32)(temp_v1) + 0x10))) + (*(f32 *)((u8 *)(s32)(&D_00165778) + 0x14))));
        (*(s32 *)((u8 *)(s32)(arg0) + 0x4C)) = __fixdfsi(__divdf3(__muldf3(__extendsfdf2(temp_a1(&btlCameraShot, temp_a1, -(*(f32 *)((u8 *)(s32)(temp_v1) + 0x10)))), temp_s6), temp_s5));
        temp_v0_3 = *(void **)0x1020A4;
        temp_f0 = (*(f32 *)((u8 *)(s32)(temp_v0_3) + 8));
        temp_f12 = (*(f32 *)((u8 *)(s32)(temp_v0_3) + 0));
        (*(s32 *)((u8 *)(s32)(arg0) + 0x54)) = (s32) (((*(s32 *)((u8 *)(s32)(temp_v0_3) + 0x18)) + (*(s32 *)((u8 *)(s32)(&D_00165778) + 0x2C))) & 0xFFFF);
        temp_v1_2 = *(void **)0x1020A4;
        temp_f20 = ((f32 (*)())*(s32 *)njSqrtSlot)((*(s32 *)((u8 *)(s32)(&D_00165778) + 0x2C)), (temp_f12 * temp_f12) + (temp_f0 * temp_f0));
        temp_f12_2 = (*(f32 *)((u8 *)(s32)(*(void **)0x1020A4) + 0x10));
        temp_s0 = __fixdfsi(__divdf3(__muldf3(__extendsfdf2(((f32 (*)())*(s32 *)atan2fSlot)((*(f32 *)((u8 *)(s32)(temp_v1_2) + 0)), (*(f32 *)((u8 *)(s32)(temp_v1_2) + 8)))), temp_s6), temp_s5)) + (*(s32 *)((u8 *)(s32)(&D_00165778) + 0x28)) + 0x8000;
        temp_f20_2 = temp_f20 + ((*(f32 *)((u8 *)(s32)(&D_00165778) + 0x1C)) * ((f32 (*)())*(s32 *)njSqrtSlot)((*(s32 *)((u8 *)(s32)(&D_00165778) + 0x28)), 1.0f - (temp_f12_2 * temp_f12_2)));
        (*(f32 *)((u8 *)(s32)(arg0) + 0x40)) = (f32) ((((f32 (*)())*(s32 *)njSinSlot)(temp_s0) * temp_f20_2) + (*(f32 *)((u8 *)(s32)(&D_00165778) + 0x10)));
        temp_v0_4 = *(void **)0x1020A4;
        (*(f32 *)((u8 *)(s32)(arg0) + 0x48)) = (f32) ((((f32 (*)())*(s32 *)njCosSlot)(temp_s0) * temp_f20_2) + (*(f32 *)((u8 *)(s32)(&D_00165778) + 0x18)));
        (*(s32 *)((u8 *)(s32)(arg0) + 0x50)) = (s32) ((__fixdfsi(__divdf3(__muldf3(__extendsfdf2(((f32 (*)())*(s32 *)atan2fSlot)((*(f32 *)((u8 *)(s32)(temp_v0_4) + 0xC)), (*(f32 *)((u8 *)(s32)(temp_v0_4) + 0x14)))), temp_s6), temp_s5)) + (*(s32 *)((u8 *)(s32)(&D_00165778) + 0x28)) + 0x8000) & 0xFFFF);
        temp_f1 = fabsf(((f32 (*)())*(s32 *)njSinSlot)((*(s32 *)((u8 *)(s32)(arg0) + 0x4C))));
        if (temp_f1 < 0.01f) {
            var_f0_2 = (*(f32 *)((u8 *)(s32)(arg0) + 0x44)) / (*(f32 *)((u8 *)(s32)(&btlCameraShot) + 0x40));
        } else {
            var_f0_2 = (temp_f20_2 / temp_f1) / (*(f32 *)((u8 *)(s32)(&btlCameraShot) + 0x40));
        }
        goto block_19;
    }
    if ((*(s32 *)((u8 *)(s32)(&D_00165778) + 0x30)) == 1) {
        (*(s32 *)((u8 *)(s32)(&btlCameraShot) + 0)) = 0;
        temp_s1 = 0x81E0 << 0x2F;
        temp_s2 = D_00167A40;
        temp_a0 = *(s32 *)0x1020A4;
        (*(s32 *)((u8 *)(s32)(arg0) + 0x4C)) = (s32) ((__fixdfsi(__divdf3(__muldf3(__extendsfdf2(((s32 (*)())*(s32 *)acosfSlot)(((s32) (-(*(f32 *)((u8 *)(s32)(*(s32 *)0x1020A4) + 0x10)))))), temp_s1), temp_s2)) + (*(s32 *)((u8 *)(s32)(&D_00165778) + 0x24))) & 0xFFFF);
        temp_s0_2 = *(s32 *)0x1020A4;
        var_f0_3 = (*(f32 *)((u8 *)(s32)(&D_00165778) + 0x20));
        (*(s32 *)((u8 *)(s32)(arg0) + 0x50)) = (s32) ((__fixdfsi(__divdf3(__muldf3(__extendsfdf2(((s32 (*)())*(s32 *)atan2fSlot)((*(f32 *)&temp_a0), -(*(f32 *)((u8 *)(s32)(temp_a0) + 0xC)), -(*(f32 *)((u8 *)(s32)(temp_a0) + 0x14)))), temp_s1), temp_s2)) + (*(s32 *)((u8 *)(s32)(&D_00165778) + 0x28))) & 0xFFFF);
        (*(s32 *)((u8 *)(s32)(arg0) + 0x54)) = (s32) (((*(s32 *)((u8 *)(s32)(temp_s0_2) + 0x18)) + (*(s32 *)((u8 *)(s32)(&D_00165778) + 0x2C))) & 0xFFFF);
        if (!(var_f0_3 > 0.0f)) {
            (*(f32 *)(sp + 0x10)) = (*(f32 *)((u8 *)(s32)(temp_s0_2) + 0));
            (*(f32 *)(sp + 0x14)) = (*(f32 *)((u8 *)(s32)(temp_s0_2) + 4));
            (*(f32 *)(sp + 0x18)) = (*(f32 *)((u8 *)(s32)(temp_s0_2) + 8));
            var_f0_3 = ((f32 (*)())*(s32 *)njDistanceP2PSlot)(sp, (sp + 0x10), 0.0f, 0.0f, 0.0f);
        }
        temp_v1_3 = *(s32 *)0x1020A4;
        (*(f32 *)(sp + 0x20)) = (*(f32 *)((u8 *)(s32)(temp_v1_3) + 0)) + (var_f0_3 * (*(f32 *)((u8 *)(s32)(temp_v1_3) + 0xC)));
        (*(f32 *)(sp + 0x24)) = (*(f32 *)((u8 *)(s32)(temp_v1_3) + 4)) + (var_f0_3 * (*(f32 *)((u8 *)(s32)(temp_v1_3) + 0x10)));
        (*(f32 *)(sp + 0x28)) = (*(f32 *)((u8 *)(s32)(temp_v1_3) + 8)) + (var_f0_3 * (*(f32 *)((u8 *)(s32)(temp_v1_3) + 0x14)));
        ((s32 (*)())*(s32 *)njPushMatrixExSlot)();
        ((void (*)())*(s32 *)njUnitMatrixSlot)(0);
        ((s32 (*)())*(s32 *)njRotateYSlot)(0, (*(s32 *)((u8 *)(s32)(arg0) + 0x50)));
        ((s32 (*)())*(s32 *)njCalcPointSlot)(0, (sp + 0x20), arg0 + 0x34);
        ((s32 (*)())*(s32 *)njPopMatrixExSlot)();
        (*(f32 *)((u8 *)(s32)(arg0) + 0x34)) = (f32) ((*(f32 *)((u8 *)(s32)(arg0) + 0x34)) + (*(f32 *)((u8 *)(s32)(&D_00165778) + 0x10)));
        (*(f32 *)((u8 *)(s32)(arg0) + 0x38)) = (f32) ((*(f32 *)((u8 *)(s32)(arg0) + 0x38)) + (*(f32 *)((u8 *)(s32)(&D_00165778) + 0x14)));
        (*(f32 *)((u8 *)(s32)(arg0) + 0x3C)) = (f32) ((*(f32 *)((u8 *)(s32)(arg0) + 0x3C)) + (*(f32 *)((u8 *)(s32)(&D_00165778) + 0x18)));
        var_f0_2 = (var_f0_3 / (*(f32 *)((u8 *)(s32)(&btlCameraShot) + 0x40))) + (*(f32 *)((u8 *)(s32)(&D_00165778) + 0x1C));
        goto block_19;
    }
    temp_v1_4 = *(s32 *)0x1020A4;
    temp_a1_2 = *(s32 *)acosfSlot;
    (*(s32 *)((u8 *)(s32)(&btlCameraShot) + 0)) = 0x1000;
    temp_s1_2 = 0x81E0 << 0x2F;
    temp_s2_2 = D_00167A48;
    (*(f32 *)((u8 *)(s32)(arg0) + 0x40)) = (f32) ((*(f32 *)((u8 *)(s32)(temp_v1_4) + 0)) + (*(f32 *)((u8 *)(s32)(&D_00165778) + 0x10)));
    (*(f32 *)((u8 *)(s32)(arg0) + 0x44)) = (f32) ((*(f32 *)((u8 *)(s32)(temp_v1_4) + 4)) + (*(f32 *)((u8 *)(s32)(&D_00165778) + 0x14)));
    (*(f32 *)((u8 *)(s32)(arg0) + 0x48)) = (f32) ((*(f32 *)((u8 *)(s32)(temp_v1_4) + 8)) + (*(f32 *)((u8 *)(s32)(&D_00165778) + 0x18)));
    temp_a0_2 = *(s32 *)0x1020A4;
    (*(s32 *)((u8 *)(s32)(arg0) + 0x4C)) = (s32) ((__fixdfsi(__divdf3(__muldf3(__extendsfdf2(temp_a1_2(&btlCameraShot, temp_a1_2, (*(f32 *)((u8 *)(s32)(temp_v1_4) + 0x10)))), temp_s1_2), temp_s2_2)) + (*(s32 *)((u8 *)(s32)(&D_00165778) + 0x24))) & 0xFFFF);
    temp_s0_3 = *(s32 *)0x1020A4;
    (*(s32 *)((u8 *)(s32)(arg0) + 0x50)) = (s32) ((__fixdfsi(__divdf3(__muldf3(__extendsfdf2(((s32 (*)())*(s32 *)atan2fSlot)((*(f32 *)&temp_a0_2), (*(f32 *)((u8 *)(s32)(temp_a0_2) + 0xC)), (*(f32 *)((u8 *)(s32)(temp_a0_2) + 0x14)))), temp_s1_2), temp_s2_2)) + (*(s32 *)((u8 *)(s32)(&D_00165778) + 0x28))) & 0xFFFF);
    (*(s32 *)((u8 *)(s32)(arg0) + 0x54)) = (s32) (((*(s32 *)((u8 *)(s32)(temp_s0_3) + 0x18)) + (*(s32 *)((u8 *)(s32)(&D_00165778) + 0x2C))) & 0xFFFF);
    if ((*(f32 *)((u8 *)(s32)(&D_00165778) + 0x20)) > 0.0f) {
        (*(f32 *)((u8 *)(s32)(arg0) + 0x58)) = (f32) (*(f32 *)((u8 *)(s32)(&D_00165778) + 0x20));
    } else {
        (*(f32 *)(sp + 0x10)) = (*(f32 *)((u8 *)(s32)(temp_s0_3) + 0));
        (*(f32 *)(sp + 0x14)) = (*(f32 *)((u8 *)(s32)(temp_s0_3) + 4));
        (*(f32 *)(sp + 0x18)) = (*(f32 *)((u8 *)(s32)(temp_s0_3) + 8));
        var_f0_2 = ((s32 (*)())*(s32 *)njDistanceP2PSlot)(sp, (sp + 0x10), 0.0f, 0.0f, 0.0f);
block_19:
        (*(f32 *)((u8 *)(s32)(arg0) + 0x58)) = var_f0_2;
    }
    (*(f32 *)((u8 *)(s32)(&D_00165778) + 0xC)) = (f32) ((*(f32 *)((u8 *)(s32)(&D_00165778) + 0xC)) + (*(f32 *)((u8 *)(s32)(&D_00165778) + 8)));
}
