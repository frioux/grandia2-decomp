/* Parked: score 4109. m2c's draft made to compile; not worked over yet. */
#include "common.h"
#include "slots.h"

extern s32 __fixunssfsi(f32);
extern s32 D_00161AC0;
extern s32 D_00167E48;
extern s32 D_16F0F8;
extern void * UnitPartPosition(u32, s32);
extern void func_001191E8(void *, void *, f32, f32, f32, f32);

void func_0012E6E8(void *arg0) {
    u8 sp[64];
    s32 (*temp_a2)();
    f32 *var_s6;
    f32 temp_f0;
    f32 temp_f0_2;
    f32 temp_f12;
    f32 temp_f1;
    f32 temp_f1_2;
    f32 temp_f5;
    f32 var_f12;
    s32 *var_s1;
    s32 temp_s0;
    s32 temp_s0_2;
    s32 var_fp;
    void *temp_s0_3;
    void *temp_s3;
    void *temp_s4;

    temp_s3 = ((*(u32 *)((u8 *)(arg0) + 0)) << 5) + &D_16F0F8;
    if (!((*(f32 *)((u8 *)(temp_s3) + 0)) <= 0.0f)) {
        var_fp = 0;
        (*(void (**)())njColorBlendingModeSlot)(0, 8);
        var_s1 = temp_s3 + 0x10;
        (*(void (**)())njColorBlendingModeSlot)(1, 0xA);
        var_s6 = temp_s3 + 8;
        (*(void (**)())njFogDisableSlot)();
        (*(s32 (**)())njSetTextureSlot)(&D_00161AC0);
        (*(void (**)())njQuadTextureStartSlot)(1);
        (*(void (**)())njSetQuadTextureSlot)(0, 0);
        temp_s4 = UnitPartPosition((*(u32 *)((u8 *)(arg0) + 0)), 1);
        do {
            temp_f1 = *var_s6;
            if (temp_f1 > 0.0f) {
                if (temp_f1 >= 1.0f) {
                    temp_s0 = *var_s1 + 0xF;
                    (*(void (**)())njSetQuadTextureSlot)(temp_s0, (__fixunssfsi((*(f32 *)((u8 *)(arg0) + 0xC)) * 4.27819e9f * (*(f32 *)((u8 *)(temp_s3) + 0))) & 0xFF000000) | 0xFFFFFF);
                } else {
                    temp_s0_2 = *var_s1 + 0xF;
                    (*(void (**)())njSetQuadTextureSlot)(temp_s0_2, (__fixunssfsi((*(f32 *)((u8 *)(arg0) + 0xC)) * 4.27819e9f * (*(f32 *)((u8 *)(temp_s3) + 0)) * temp_f1) & 0xFF000000) | 0xFFFFFF);
                }
                func_001191E8(sp, &D_00167E48, (*(f32 *)((u8 *)(temp_s4) + 0)), (*(f32 *)((u8 *)(temp_s4) + 4)), (*(f32 *)((u8 *)(temp_s4) + 8)), 0.29585797f);
            }
            var_fp += 1;
            var_s1 += 4;
            var_s6 += 4;
        } while (var_fp < 2);
        (*(void (**)())njQuadTextureEndSlot)();
        (*(void (**)())njColorBlendingModeSlot)(0, 8);
        temp_a2 = *(s32 *)njColorBlendingModeSlot;
        temp_a2(1, 6, temp_a2);
        (*(s32 (**)())njFogEnableSlot)();
        if ((*(f32 *)((u8 *)(temp_s3) + 4)) > 0.0f) {
            temp_s0_3 = UnitPartPosition((*(u32 *)((u8 *)(arg0) + 0)), 1);
            (*(void (**)())njQuadTextureStartSlot)(1);
            temp_f5 = (*(f32 *)((u8 *)(temp_s3) + 4));
            (*(s32 *)(sp + 0x2C)) = 4;
            (*(s32 *)(sp + 0x28)) = 0;
            if (temp_f5 > 1.5f) {
                temp_f1_2 = ((*(f32 *)((u8 *)(arg0) + 0x70)) * 0.01f) + (*(f32 (**)())njSinSlot)((s32) ((temp_f5 - 1.5f) * 16384.0f));
                var_f12 = (*(f32 *)((u8 *)(arg0) + 0xC)) * 4.27819e9f * (*(f32 *)((u8 *)(temp_s3) + 0)) * (2.5f - (*(f32 *)((u8 *)(temp_s3) + 4)));
                (*(f32 *)(sp + 0x20)) = temp_f1_2;
                (*(f32 *)(sp + 0x24)) = temp_f1_2;
                goto block_13;
            }
            temp_f12 = (*(f32 *)((u8 *)(arg0) + 0xC));
            if (temp_f5 >= 1.0f) {
                temp_f0 = (*(f32 *)((u8 *)(arg0) + 0x70)) * 0.01f;
                var_f12 = temp_f12 * 4.27819e9f * (*(f32 *)((u8 *)(temp_s3) + 0));
                (*(f32 *)(sp + 0x20)) = temp_f0;
                (*(f32 *)(sp + 0x24)) = temp_f0;
block_13:
                (*(void (**)())njSetQuadTextureSlot)(0xE, (__fixunssfsi(var_f12) & 0xFF000000) | 0xFFFFFF);
            } else {
                temp_f0_2 = ((*(f32 *)((u8 *)(arg0) + 0x70)) * 0.01f) + ((1.0f - temp_f5) * 0.5f);
                (*(f32 *)(sp + 0x20)) = temp_f0_2;
                (*(f32 *)(sp + 0x24)) = temp_f0_2;
                (*(void (**)())njSetQuadTextureSlot)(0xE, (__fixunssfsi(temp_f12 * 4.27819e9f * (*(f32 *)((u8 *)(temp_s3) + 0)) * temp_f5) & 0xFF000000) | 0xFFFFFF);
            }
            func_001191E8((sp + 0x20), &D_00167E48, (*(f32 *)((u8 *)(temp_s0_3) + 0)), (*(f32 *)((u8 *)(temp_s0_3) + 4)), (*(f32 *)((u8 *)(temp_s0_3) + 8)), 0.29411763f);
            (*(void (**)())njQuadTextureEndSlot)();
        }
    }
}
