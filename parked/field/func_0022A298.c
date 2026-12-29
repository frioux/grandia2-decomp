/* score 8920 - compiling draft, structure and types not yet matched */
#include "common.h"
#include "slots.h"

extern s8 gFieldPlayFramesThisTick;
extern void *gFieldWorkBuffer;
extern void *D_0023B378;
extern void * FieldHeapAlloc();
extern void FieldHeapFree();
extern void GphWipeShardSet();

void GphWipeShatterDraw(u8 *arg0) {
    f32 temp_f0;
    f32 temp_f0_2;
    f32 temp_f0_3;
    f32 temp_f1;
    f32 temp_f1_2;
    f32 temp_f1_3;
    f32 temp_f1_4;
    f32 temp_f1_6;
    f32 temp_f20;
    f32 temp_f20_2;
    f32 temp_f22;
    s32 temp_a0;
    s32 temp_f1_5;
    s32 var_s1_6;
    s32 var_s2;
    s32 var_s2_2;
    s32 var_s2_3;
    s32 var_s2_4;
    s32 var_s2_6;
    s32 var_s5;
    s32 var_s5_2;
    s8 *temp_s0_3;
    s8 *var_a0;
    s8 *var_s0_3;
    s8 temp_v1;
    u8 *temp_s0;
    u8 *temp_s0_2;
    u8 *temp_s1;
    u8 *temp_s7;
    u8 *var_s0;
    u8 *var_s0_2;
    u8 *var_s0_4;
    u8 *var_s1;
    u8 *var_s1_2;
    u8 *var_s1_3;
    u8 *var_s1_4;
    u8 *var_s1_5;
    u8 *var_s2_5;
    u8 *var_s3;
    u8 *var_s4;
    u8 *var_v0;

    temp_v1 = (*(s8 *)((u8 *)(arg0) + 4));
    switch (temp_v1) {                              
    case 0:
        var_s2 = 1;
        *(void **)0x2497D0 = gFieldWorkBuffer;
        (*(f32 *)((u8 *)(gFieldWorkBuffer) + 0)) = 0.0f;
        (*(f32 *)((u8 *)(gFieldWorkBuffer) + 4)) = 0.0f;
        var_s1 = gFieldWorkBuffer + 4 + 4;
        do {
            temp_f0 = (f32) (*(s32 (**)())syRandSlot)();
            (*(s32 *)((u8 *)(var_s1) + 4)) = 0;
            temp_f1 = (f32) var_s2;
            var_s2 += 1;
            (*(f32 *)((u8 *)(var_s1) + 0)) = (f32) ((temp_f1 * 32.0f) + ((temp_f0 * 0.000030517578f * 20.0f) - 10.0f));
            var_s1 += 8;
        } while (var_s2 < 0x14);
        var_s2_2 = 1;
        (*(f32 *)((u8 *)(var_s1) + 0)) = 640.0f;
        (*(s32 *)((u8 *)(var_s1) + 4)) = 0;
        var_s1_2 = var_s1 + 4 + 4;
        var_s0 = var_s1_2 + 4;
        do {
            temp_f22 = (f32) var_s2_2;
            (*(s32 *)((u8 *)(var_s0) + -4)) = 0;
            var_s1_3 = var_s1_2 + 8;
            var_s5 = 1;
            (*(f32 *)((u8 *)(var_s0) + 0)) = (f32) (temp_f22 * 32.0f);
            var_s0_2 = var_s0 + 8;
loop_7:
            temp_f1_2 = (f32) var_s5;
            var_s5 += 1;
            temp_f20 = (temp_f1_2 * 32.0f) + (((f32) (*(s32 (**)())syRandSlot)() * 0.000030517578f * 20.0f) - 10.0f);
            temp_f0_2 = (f32) (*(s32 (**)())syRandSlot)();
            temp_f1_3 = temp_f22 * 32.0f;
            (*(f32 *)((u8 *)(var_s0_2) + -4)) = temp_f20;
            var_s0_2 += 8;
            (*(f32 *)((u8 *)(var_s1_3) + 4)) = (f32) (temp_f1_3 + ((temp_f0_2 * 0.000030517578f * 20.0f) - 10.0f));
            var_s1_3 += 8;
            if (var_s5 < 0x14) {
                goto loop_7;
            }
            (*(f32 *)((u8 *)(var_s0_2) + -4)) = 640.0f;
            var_s2_2 += 1;
            temp_s0 = var_s0_2 + 4;
            var_s1_2 = var_s1_3 + 8;
            (*(f32 *)((u8 *)(temp_s0) + -4)) = temp_f1_3;
            var_s0 = temp_s0 + 4;
        } while (var_s2_2 < 0xF);
        (*(s32 *)((u8 *)(var_s1_3) + 8)) = 0;
        var_s2_3 = 1;
        (*(f32 *)((u8 *)(var_s1_2) + 4)) = 480.0f;
        var_s1_4 = var_s1_2 + 4 + 4;
        do {
            temp_f0_3 = (f32) (*(s32 (**)())syRandSlot)();
            (*(f32 *)((u8 *)(var_s1_4) + 4)) = 480.0f;
            temp_f1_4 = (f32) var_s2_3;
            var_s2_3 += 1;
            (*(f32 *)((u8 *)(var_s1_4) + 0)) = (f32) ((temp_f1_4 * 32.0f) + ((temp_f0_3 * 0.000030517578f * 20.0f) - 10.0f));
            var_s1_4 += 8;
        } while (var_s2_3 < 0x14);
        (*(f32 *)((u8 *)(var_s1_4) + 0)) = 640.0f;
        (*(f32 *)((u8 *)(var_s1_4) + 4)) = 480.0f;
        var_v0 = D_0023B378;
        temp_s7 = *(void **)0x2497D0;
        if (var_v0 == 0) {
            var_v0 = FieldHeapAlloc(0x4980);
            D_0023B378 = var_v0;
        }
        var_s1_5 = var_v0;
        var_s2_4 = 0;
        do {
            temp_a0 = var_s2_4 * 0xA8;
            var_s5_2 = 0x13;
            var_s4 = temp_s7 + (temp_a0 + 8);
            var_s3 = temp_s7 + (temp_a0 + 0xA8);
            var_s2_5 = temp_s7 + temp_a0;
loop_15:
            temp_s0_2 = var_s1_5 + 0x1C;
            GphWipeShardSet(var_s1_5, var_s2_5, var_s3, var_s4);
            var_s1_5 = temp_s0_2 + 0x1C;
            GphWipeShardSet(temp_s0_2, var_s3, var_s4, var_s2_5 + 0xB0);
            var_s4 += 8;
            var_s3 += 8;
            var_s5_2 -= 1;
            var_s2_5 += 8;
            if (var_s5_2 >= 0) {
                goto loop_15;
            }
            var_s2_4 += 1;
        } while (var_s2_4 < 0xF);
        (*(s8 *)((u8 *)(arg0) + 4)) = (s8) ((u8) (*(s8 *)((u8 *)(arg0) + 4)) + 1);
        
    case 1:
        var_a0 = &gFieldPlayFramesThisTick;
        temp_f20_2 = (f32) (*(s8 *)((u8 *)(arg0) + 5));
        if (gFieldPlayFramesThisTick != 0) {
            var_s1_6 = 9;
            if (temp_f20_2 < 60.0f) {
loop_25:
                if (var_s1_6 != 0) {
                    temp_f1_5 = (s32) ((f32) (*(s32 (**)())syRandSlot)(var_a0) * 0.000030517578f * 600.0f);
                    temp_s0_3 = D_0023B378 + (temp_f1_5 * 0x1C);
                    if (*temp_s0_3 & 1) {
                        *temp_s0_3 = 0;
                        var_s1_6 -= 1;
                    }
                    var_a0 = temp_s0_3 + 0x1C;
                    if (var_s1_6 != 0) {
                        var_s0_3 = (temp_f1_5 <= 0x243) ? var_a0 : temp_s0_3;
                        if ((*var_s0_3 & 1) || (var_a0 = (s8 *) (temp_f1_5 < 0xB), var_s0_3 = (var_a0 == 0) ? (var_s0_3 - 0x1C) : var_s0_3, ((*var_s0_3 & 1) != 0))) {
                            *var_s0_3 = 0;
                            var_s1_6 -= 1;
                        }
                        goto loop_25;
                    }
                }
            }
        }
        if (temp_f20_2 >= 60.0f) {
            (*(s8 *)((u8 *)(arg0) + 0)) = 0;
            FieldHeapFree((s32) D_0023B378);
            D_0023B378 = 0;
            (*(s8 *)((u8 *)(arg0) + 4)) = 2;
            return;
        }
    default:
        var_s0_4 = D_0023B378;
        temp_s1 = gFieldWorkBuffer;
        var_s2_6 = 0x257;
        do {
            if ((*(s32 *)((u8 *)(var_s0_4) + 0)) != 0) {
                (*(s32 *)((u8 *)(temp_s1) + 0xC)) = 0xFF000000;
                (*(f32 *)((u8 *)(temp_s1) + 0)) = (f32) (*(f32 *)((u8 *)(var_s0_4) + 4));
                (*(s32 *)((u8 *)(temp_s1) + 0x1C)) = 0xFF000000;
                (*(f32 *)((u8 *)(temp_s1) + 8)) = 0.75f;
                (*(f32 *)((u8 *)(temp_s1) + 4)) = (f32) (*(f32 *)((u8 *)(var_s0_4) + 8));
                (*(s32 *)((u8 *)(temp_s1) + 0x2C)) = 0xFF000000;
                (*(f32 *)((u8 *)(temp_s1) + 0x10)) = (f32) (*(f32 *)((u8 *)(var_s0_4) + 0xC));
                (*(f32 *)((u8 *)(temp_s1) + 0x18)) = 0.75f;
                (*(f32 *)((u8 *)(temp_s1) + 0x14)) = (f32) (*(f32 *)((u8 *)(var_s0_4) + 0x10));
                (*(f32 *)((u8 *)(temp_s1) + 0x20)) = (f32) (*(f32 *)((u8 *)(var_s0_4) + 0x14));
                temp_f1_6 = (*(f32 *)((u8 *)(var_s0_4) + 0x18));
                (*(f32 *)((u8 *)(temp_s1) + 0x28)) = 0.75f;
                var_s0_4 += 0x1C;
                (*(f32 *)((u8 *)(temp_s1) + 0x24)) = temp_f1_6;
                (*(s32 (**)())njDrawPolygonSlot)(temp_s1, 3, 0);
            } else {
                var_s0_4 += 0x1C;
            }
            var_s2_6 -= 1;
        } while (var_s2_6 >= 0);
        return;
    }
}
