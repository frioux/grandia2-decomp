/* Parked: score 18785. m2c's draft made to compile; not worked over yet. */
#include "common.h"
#include "slots.h"

extern s32 __fixunssfsi(f32);
extern s32 btlFrameCount;
extern u8 D_00161AC0;
extern s32 btlUnits;
extern s32 D_00164E98;
extern s32 D_00165DD0;
extern s32 D_00167F90;
extern s32 D_00168070;
extern s32 D_001695B8;
extern s32 D_001696B8;
extern u8 *D_00161AD4;
extern void func_00118B08(void *, void *, f32, f32, f32);
extern void func_00118E78(void *, void *, f32, f32, f32);

void func_00133470(void) {
    u8 sp[64];
    s32 (*temp_a2)();
    s32 *var_a0;
    s32 *var_a1;
    s32 *var_s2;
    s32 *var_s5;
    f32 temp_f0;
    f32 temp_f0_2;
    f32 temp_f0_3;
    f32 temp_f0_4;
    f32 temp_f0_5;
    f32 temp_f0_6;
    f32 temp_f1;
    f32 temp_f1_2;
    f32 temp_f1_3;
    f32 temp_f1_4;
    f32 temp_f1_6;
    f32 temp_f20;
    f32 var_f20;
    f32 var_f21;
    f32 var_f21_2;
    f32 var_f25;
    s32 temp_f1_5;
    s32 temp_f1_7;
    s32 temp_v1;
    s32 var_a0_2;
    s32 var_s0;
    s32 var_s1;
    s32 var_s6;
    s32 var_v1;
    void *temp_s3;
    void *var_v1_2;
    (*((s32 (**)()) njColorBlendingModeSlot))(0, 8);
    (*((s32 (**)()) njColorBlendingModeSlot))(1, 0xA);
    (*((s32 (**)()) njSetTextureSlot))(&D_00161AC0);
    (*((s32 (**)()) njQuadTextureStartSlot))(1, &D_00165DD0);
    (*((s32 (**)()) njSetQuadTextureSlot))(6, 0xFFFFFFFF);
    temp_f1 = ((*((f32 *) (((u8 *) (&D_00165DD0)) + 0x14))) + 408.0f) - 14.0f;
    temp_f0 = ((f32) ((-(btlFrameCount * 2)) & 0xFF)) * 0.00390625f;
    (*((s32 (**)()) njDrawQuadTextureSlot))(sp, (s32 *) 0x3EC4EC4F, 312.0f, temp_f1, 612.0f, temp_f1 + 7.0f, temp_f0, 0.75390625f, temp_f0 + 4.0f, 0.9921875f);
    temp_f0_2 = ((*((f32 *) (((u8 *) (&D_00165DD0)) + 0x14))) + 408.0f) + 7.0f;
    (*((s32 (**)()) njDrawQuadTextureSlot))(sp, (s32 *) 0x3EC4EC4F, temp_f0_2, temp_f0_2 + 7.0f);
    temp_f1_2 = ((*((f32 *) (((u8 *) (&D_00165DD0)) + 0x14))) + 408.0f) - 6.0f;
    temp_f0_3 = ((f32) ((btlFrameCount * (-5)) & 0xFF)) * 0.00390625f;
    (*((s32 (**)()) njDrawQuadTextureSlot))(sp, &btlFrameCount, 0.3846154f, 512.0f, temp_f1_2, 612.0f, temp_f1_2 + 12.0f, temp_f0_3, 0.50390625f, temp_f0_3 + 2.0f, 0.7421875f);
    (*((s32 (**)()) njQuadTextureEndSlot))();
    (*((s32 (**)()) njColorBlendingModeSlot))(0, 8);
    temp_a2 = *((s32 (**)()) njColorBlendingModeSlot);
    temp_a2(1, 6, temp_a2);
    (*((s32 (**)()) njQuadTextureStartSlot))(1);
    (*((s32 (**)()) njSetQuadTextureSlot))(5, 0xFFFFFFFF);
    *((f32 *) (sp + 0x24)) = 1.0f;
    *((s32 *) (sp + 0x30)) = 0xFFFFFFFF;
    *((f32 *) (sp + 0x20)) = 1.0f;
    *((s32 *) (sp + 0x28)) = 0;
    *((s32 *) (sp + 0x2C)) = 0;
    func_00118B08(sp + 0x20, &D_00167F90, 312.0f, (*((f32 *) (((u8 *) (&D_00165DD0)) + 0x14))) + 408.0f, 0.3861004f);
    temp_s3 = (&D_00167F90) - 0x60;
    func_00118B08(sp + 0x20, (&D_00167F90) + 0x20, 312.0f, (*((f32 *) (((u8 *) (&D_00165DD0)) + 0x14))) + 408.0f, 0.3861004f);
    func_00118B08(sp + 0x20, (&D_00167F90) + 0x40, 312.0f, (*((f32 *) (((u8 *) (&D_00165DD0)) + 0x14))) + 408.0f, 0.3861004f);
    func_00118B08(sp + 0x20, (&D_00167F90) + 0x60, 312.0f, (*((f32 *) (((u8 *) (&D_00165DD0)) + 0x14))) + 408.0f, 0.3861004f);
    func_00118B08(sp + 0x20, (&D_00167F90) + 0x80, 312.0f, (*((f32 *) (((u8 *) (&D_00165DD0)) + 0x14))) + 408.0f, 0.3861004f);
    func_00118B08(sp + 0x20, (&D_00167F90) + 0xA0, 312.0f, (*((f32 *) (((u8 *) (&D_00165DD0)) + 0x14))) + 408.0f, 0.3861004f);
    func_00118B08(sp + 0x20, (&D_00167F90) + 0xC0, 312.0f, (*((f32 *) (((u8 *) (&D_00165DD0)) + 0x14))) + 408.0f, 0.3861004f);
    func_00118B08(sp + 0x20, temp_s3, 496.0f, (*((f32 *) (((u8 *) (&D_00165DD0)) + 0x14))) + 408.0f, 0.3875969f);
    func_00118B08(sp + 0x20, (&D_00167F90) - 0x40, 596.0f, (*((f32 *) (((u8 *) (&D_00165DD0)) + 0x14))) + 408.0f, 0.3875969f);
    func_00118B08(sp + 0x20, (&D_00167F90) - 0x20, 312.0f, (*((f32 *) (((u8 *) (&D_00165DD0)) + 0x14))) + 408.0f, 0.3875969f);
    if ((*((f32 *) (((u8 *) (&D_00165DD0)) + 0))) > 0.0f) {
        (*((s32 (**)()) njQuadTextureEndSlot))();
        (*((s32 (**)()) njTextureFilterModeSlot))(1);
        (*((s32 (**)()) njQuadTextureStartSlot))(1);
        (*((s32 (**)()) njSetQuadTextureSlot))(5, 0xFFFFFFFF);
        temp_f0_4 = (((*((f32 *) (((u8 *) (&D_00165DD0)) + 0))) * (*((f32 *) (((u8 *) (&D_00165DD0)) + 0)))) * 4.0f) + 1.0f;
        *((f32 *) (sp + 0x20)) = temp_f0_4;
        *((f32 *) (sp + 0x24)) = temp_f0_4;
        (*((s32 (**)()) njSetQuadTextureColorSlot))(__fixunssfsi((*((f32 *) (((u8 *) (&D_00165DD0)) + 0))) * 3.2212255e9f) | 0xFFFFFF);
        func_00118B08(sp + 0x20, temp_s3, 496.0f, (*((f32 *) (((u8 *) (&D_00165DD0)) + 0x14))) + 408.0f, 0.4166667f);
        temp_f0_5 = (((*((f32 *) (((u8 *) (&D_00165DD0)) + 0))) * (*((f32 *) (((u8 *) (&D_00165DD0)) + 0)))) * 6.0f) + 1.0f;
        *((f32 *) (sp + 0x20)) = temp_f0_5;
        *((f32 *) (sp + 0x24)) = temp_f0_5;
        (*((s32 (**)()) njSetQuadTextureColorSlot))(__fixunssfsi((*((f32 *) (((u8 *) (&D_00165DD0)) + 0))) * 1.6106127e9f) | 0xFFFFFF);
        func_00118B08(sp + 0x20, temp_s3, 496.0f, (*((f32 *) (((u8 *) (&D_00165DD0)) + 0x14))) + 408.0f, 0.4201681f);
        (*((s32 (**)()) njSetQuadTextureColorSlot))(0xFFFFFFFF);
        *((f32 *) (sp + 0x20)) = 1.0f;
        *((f32 *) (sp + 0x24)) = 1.0f;
        (*((s32 (**)()) njQuadTextureEndSlot))();
        (*((s32 (**)()) njTextureFilterModeSlot))(0);
        (*((s32 (**)()) njQuadTextureStartSlot))(1);
    }
    var_s2 = &btlUnits;
    var_s0 = 0;
    do {
        var_s6 = var_s0 + 1;
        if ((*((s32 *) (((u8 *) var_s2) + 0x48))) >= 0x40) {
            temp_v1 = *((s32 *) (((u8 *) var_s2) + 0xC0));
            var_f25 = 1.0f;
            var_f20 = *((f32 *) (((u8 *) var_s2) + 0xC4));
            switch (temp_v1) {
                case 0:
                    if (var_f20 < 0.0f) {
                    var_f20 = 0.0f;
                }
                    break;
                case 1:
                    if (var_f20 < 0.0f) {
                    var_f25 = (var_f20 * 0.015625f) + 1.0f;
                } else
                    if (var_f20 > 300.0f) {
                    var_f25 = 1.0f - ((var_f20 - 300.0f) * 0.015625f);
                }
                    break;
                case 2:
                    if (var_f20 < 200.0f) {
                    var_f20 = 200.0f;
                }
                    break;
            }
            (*((s32 (**)()) njSetQuadTextureSlot))(5, __fixunssfsi(var_f25 * 4.27819e9f) | 0xFFFFFF);
            temp_f20 = var_f20 + 312.0f;
            if (var_s0 < 4) {
                var_f21 = -2.56f;
                if (var_s0 == (*((s32 *) (((u8 *) (&D_00165DD0)) + 4)))) {
                    var_f21 = -2.3999999f;
                    var_a1 = (s32 *) 0x170000;
                    goto block_23;
                }
                var_a0 = &btlUnits;
                var_a1 = &D_00168070;
                if (var_s0 == (*((s32 *) (((u8 *) ((&btlUnits) + ((*((s32 *) (((u8 *) (&D_00165DD0)) + 4))) * 0x254))) + 0x58)))) {
                    var_f21 = -2.3799999f;
                    block_23:
                    var_s1 = var_s0 * 4;
                    var_s6 = var_s0 + 1;
                    var_s5 = var_s2 + 0x254;
                } else {
                    var_s1 = var_s0 * 4;
                    var_s6 = var_s0 + 1;
                    var_s5 = var_s2 + 0x254;
                    var_v1 = 3;
                    do {
                        if (((*((s32 *) (((u8 *) var_a0) + 0x48))) >= 0x40) && ((*((f32 *) (((u8 *) var_a0) + 0xC4))) < (*((f32 *) (((u8 *) var_s2) + 0xC4))))) {
                            var_f21 += 0.02f;
                        }
                        var_v1 -= 1;
                        var_a0 += 0x254;
                    }
                    while (var_v1 >= 0);
                }
                func_00118B08(sp + 0x20, var_a1, temp_f20, (*((f32 *) (((u8 *) (&D_00165DD0)) + 0x14))) + 408.0f, (-1.0f) / (var_f21 - 0.01f));
                (*((s32 (**)()) njSetTextureSlot))(D_00161AD4);
                (*((s32 (**)()) njSetQuadTextureSlot))(3, __fixunssfsi(var_f25 * 4.27819e9f) | 0xFFFFFF);
                if (var_s0 == (*((s32 *) (((u8 *) (&D_00165DD0)) + 4)))) {
                    temp_f1_3 = 1.25f - ((*((f32 (**)()) njCosSlot))(btlFrameCount << 0xA, &D_00164E98) * 0.25f);
                    *((f32 *) (sp + 0x20)) = temp_f1_3;
                    *((f32 *) (sp + 0x24)) = temp_f1_3;
                }
                temp_f1_4 = *(var_s1 + (&D_00164E98));
                if (!(temp_f1_4 > 0.0f)) {
                    if ((*((s32 *) (((u8 *) (&D_00165DD0)) + 4))) < 4) {
                        if ((((s32) (*((s32 *) (((u8 *) (&D_00165DD0)) + 8)))) >> var_s0) & 1) {
                            temp_f0_6 = fabsf((*((f32 (**)()) njSinSlot))(btlFrameCount << 0xA, &D_00164E98));
                            *((s8 *) (sp + 0x34)) = 0;
                            *((s8 *) (sp + 0x35)) = 0;
                            *((s8 *) (sp + 0x36)) = (s8) ((s32) (temp_f0_6 * 240.0f));
                            goto block_38;
                        }
                        goto block_40;
                    }
                    block_40:
                    func_00118B08(sp + 0x20, ((*((s32 *) (((u8 *) (*((void **) (((u8 *) var_s2) + 0x120)))) + 0))) << 5) + (&D_001695B8), temp_f20 - 26.0f, ((*((f32 *) (((u8 *) (&D_00165DD0)) + 0x14))) + 408.0f) + 16.0f, (-1.0f) / var_f21);
                } else {
                    temp_f1_5 = (s32) (temp_f1_4 * 255.0f);
                    *((s8 *) (sp + 0x36)) = (s8) temp_f1_5;
                    *((s8 *) (sp + 0x34)) = (s8) temp_f1_5;
                    *((s8 *) (sp + 0x35)) = (s8) temp_f1_5;
                    block_38:
                    (*((s32 (**)()) njQuadTextureEndSlot))();
                    func_00118E78(sp + 0x20, ((*((s32 *) (((u8 *) (*((void **) (((u8 *) var_s2) + 0x120)))) + 0))) << 5) + (&D_001695B8), temp_f20 - 26.0f, ((*((f32 *) (((u8 *) (&D_00165DD0)) + 0x14))) + 408.0f) + 16.0f, (-1.0f) / var_f21);
                    (*((s32 (**)()) njQuadTextureStartSlot))(1);
                }
                *((f32 *) (sp + 0x20)) = 1.0f;
                *((f32 *) (sp + 0x24)) = 1.0f;
                (*((s32 (**)()) njSetTextureSlot))(&D_00161AC0);
            } else {
                var_f21_2 = -2.56f;
                var_v1_2 = (&btlUnits) + 0x950;
                if (var_s0 == (*((s32 *) (((u8 *) ((&btlUnits) + ((*((s32 *) (((u8 *) (&D_00165DD0)) + 4))) * 0x254))) + 0x58)))) {
                    var_f21_2 = -2.3799999f;
                }
                var_s6 = var_s0 + 1;
                var_s5 = var_s2 + 0x254;
                var_a0_2 = 7;
                do {
                    if (((*((s32 *) (((u8 *) var_v1_2) + 0x48))) >= 0x40) && ((*((f32 *) (((u8 *) var_v1_2) + 0xC4))) < (*((f32 *) (((u8 *) var_s2) + 0xC4))))) {
                        var_f21_2 += 0.02f;
                    }
                    var_a0_2 -= 1;
                    var_v1_2 += 0x254;
                }
                while (var_a0_2 >= 0);
                *((s32 *) (sp + 0x2C)) = 2;
                func_00118B08(sp + 0x20, &D_00168070, temp_f20, ((*((f32 *) (((u8 *) (&D_00165DD0)) + 0x14))) + 408.0f) - 40.0f, (-1.0f) / (var_f21_2 - 0.01f));
                *((s32 *) (sp + 0x2C)) = 0;
                (*((s32 (**)()) njSetQuadTextureSlot))(1, __fixunssfsi(var_f25 * 4.27819e9f) | 0xFFFFFF);
                temp_f1_6 = *((var_s0 * 4) + (&D_00164E98));
                if (temp_f1_6 > 0.0f) {
                    temp_f1_7 = (s32) (temp_f1_6 * 255.0f);
                    *((s8 *) (sp + 0x36)) = (s8) temp_f1_7;
                    *((s8 *) (sp + 0x34)) = (s8) temp_f1_7;
                    *((s8 *) (sp + 0x35)) = (s8) temp_f1_7;
                    (*((s32 (**)()) njQuadTextureEndSlot))();
                    func_00118E78(sp + 0x20, ((*((s8 *) (((u8 *) (*((void **) (((u8 *) var_s2) + 0x120)))) + 0x78))) << 5) + (&D_001696B8), temp_f20 - 26.0f, ((*((f32 *) (((u8 *) (&D_00165DD0)) + 0x14))) + 408.0f) - 40.0f, (-1.0f) / var_f21_2);
                    (*((s32 (**)()) njQuadTextureStartSlot))(1);
                } else {
                    func_00118B08(sp + 0x20, ((*((s8 *) (((u8 *) (*((void **) (((u8 *) var_s2) + 0x120)))) + 0x78))) << 5) + (&D_001696B8), temp_f20 - 26.0f, ((*((f32 *) (((u8 *) (&D_00165DD0)) + 0x14))) + 408.0f) - 40.0f, (-1.0f) / var_f21_2);
                }
            }
        } else {
            var_s5 = var_s2 + 0x254;
        }
        var_s0 = var_s6;
        var_s2 = var_s5;
    }
    while (var_s0 < 0xC);
    *((s32 *) (((u8 *) (&D_00165DD0)) + 8)) = 0;
    (*((s32 (**)()) njQuadTextureEndSlot))();
}
