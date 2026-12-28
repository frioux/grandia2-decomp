/* Parked: score 3375. m2c's draft made to compile; not worked over yet. */
#include "common.h"
#include "slots.h"

extern s32 __fixunssfsi(f32);
extern s32 D_00161AC0;
extern s32 D_00165D50;
extern s32 D_16E9D8;
extern void * UnitPartPosition(u32, s32);
extern void func_001191E8(void *, void *, f32, f32, f32, f32);

void func_0012D358(void *arg0) {
    u8 sp[32];
    s32 (*temp_a2)();
    f32 temp_f0;
    f32 temp_f1;
    f32 temp_f1_2;
    f32 temp_f3;
    f32 temp_f6;
    f32 var_f0;
    f32 var_f12;
    f32 var_f20;
    s32 var_s0;
    s32 var_s0_2;
    void *temp_s1;
    void *temp_s3;

    temp_s3 = ((*(u32 *)((u8 *)(arg0) + 0)) * 0x10) + &D_16E9D8;
    if (!((*(f32 *)((u8 *)(arg0) + 0xC)) <= 0.0f)) {
        if (!((*(f32 *)((u8 *)(temp_s3) + 8)) < 0.2f)) {
            (*(void (**)())njFogDisableSlot)();
            (*(void (**)())njColorBlendingModeSlot)(0, 8);
            (*(void (**)())njColorBlendingModeSlot)(1, 0xA);
            (*(void (**)())njSetTextureSlot)(&D_00161AC0);
            (*(void (**)())njQuadTextureStartSlot)(1);
            temp_f1 = (*(f32 *)((u8 *)(temp_s3) + 8));
            if (temp_f1 < 0.4f) {
                var_f0 = (temp_f1 - 0.2f) * 5.0f;
                var_f12 = (*(f32 *)((u8 *)(arg0) + 0xC)) * 4.27819e9f;
                goto block_6;
            }
            temp_f0 = (*(f32 *)((u8 *)(arg0) + 0xC));
            if (temp_f1 > 0.8f) {
                var_f12 = (1.0f - temp_f1) * 5.0f;
                var_f0 = temp_f0 * 4.27819e9f;
block_6:
                (*(void (**)())njSetQuadTextureSlot)(0x11, (__fixunssfsi(var_f0 * var_f12) & 0xFF000000) | 0xFFFFFF);
            } else {
                (*(void (**)())njSetQuadTextureSlot)(0x11, (__fixunssfsi(temp_f0 * 4.27819e9f) & 0xFF000000) | 0xFFFFFF);
            }
            temp_s1 = UnitPartPosition((*(u32 *)((u8 *)(arg0) + 0)), 1);
            (*(s32 *)(sp + 0xC)) = 0;
            if ((s32) (*(u32 *)((u8 *)(arg0) + 0)) < 4) {
                (*(f32 *)((u8 *)(&D_00165D50) + 0x18)) = 0.49609375f;
                (*(s32 *)((u8 *)(&D_00165D50) + 0x10)) = 0;
            } else {
                (*(s32 *)((u8 *)(&D_00165D50) + 0x10)) = 0x3F000000;
                (*(f32 *)((u8 *)(&D_00165D50) + 0x18)) = 0.99609375f;
            }
            temp_f6 = (*(f32 *)((u8 *)(temp_s3) + 8));
            if (!(temp_f6 < 0.9f)) {
                var_f20 = (1.0f - (*(f32 (**)())njSinSlot)((s32) ((temp_f6 - 0.9f) * 10.0f * 16384.0f))) * 20.0f;
            } else {
                temp_f3 = temp_f6 * 1.1111112f;
                var_f20 = ((((*(f32 *)((u8 *)(arg0) + 0x70)) * 0.5f) + 150.0f) * (1.0f - (temp_f3 * temp_f3 * temp_f3))) + 20.0f;
            }
            if ((*(f32 *)((u8 *)(temp_s3) + 8)) < 0.85f) {
                (*(f32 *)((u8 *)(&D_00165D50) + 4)) = (f32) ((((*(f32 *)((u8 *)(arg0) + 0x70)) * 0.5f) + 150.0f + 20.0f) - var_f20);
            } else {
                (*(f32 *)((u8 *)(&D_00165D50) + 4)) = (f32) (((((*(f32 *)((u8 *)(arg0) + 0x70)) * 0.5f) + 150.0f + 20.0f) - var_f20) * (*(f32 (**)())njCosSlot)((s32) (2.0f * ((*(f32 *)((u8 *)(temp_s3) + 8)) - 0.85f) * 16384.0f)));
            }
            var_s0 = 6;
            (*(s32 *)(sp + 0x8)) = 0;
            (*(f32 *)((u8 *)(&D_00165D50) + 0xC)) = (f32) ((*(f32 *)((u8 *)(&D_00165D50) + 4)) + var_f20 + ((*(f32 *)((u8 *)(arg0) + 0x70)) * 0.2f));
            do {
                var_s0 -= 1;
                func_001191E8(sp, &D_00165D50, (*(f32 *)((u8 *)(temp_s1) + 0)), (*(f32 *)((u8 *)(temp_s1) + 4)), (*(f32 *)((u8 *)(temp_s1) + 8)), 0.0f);
                (*(s32 *)(sp + 0x8)) += 0x2492;
            } while (var_s0 >= 0);
            (*(s32 *)(sp + 0x8)) = 0x1249;
            var_s0_2 = 6;
            temp_f1_2 = (*(f32 *)((u8 *)(&D_00165D50) + 4)) * 0.7f;
            (*(f32 *)((u8 *)(&D_00165D50) + 4)) = temp_f1_2;
            (*(f32 *)((u8 *)(&D_00165D50) + 0xC)) = (f32) (temp_f1_2 + var_f20 + ((*(f32 *)((u8 *)(arg0) + 0x70)) * 0.2f));
            do {
                var_s0_2 -= 1;
                func_001191E8(sp, &D_00165D50, (*(f32 *)((u8 *)(temp_s1) + 0)), (*(f32 *)((u8 *)(temp_s1) + 4)), (*(f32 *)((u8 *)(temp_s1) + 8)), 0.0f);
                (*(s32 *)(sp + 0x8)) += 0x2492;
            } while (var_s0_2 >= 0);
            (*(void (**)())njQuadTextureEndSlot)();
            (*(void (**)())njColorBlendingModeSlot)(0, 8);
            temp_a2 = *(s32 *)njColorBlendingModeSlot;
            temp_a2(1, 6, temp_a2);
            (*(s32 (**)())njFogEnableSlot)();
        }
    }
}
