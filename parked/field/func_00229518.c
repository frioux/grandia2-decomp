/* score 9596 - near miss, registers or instruction order differ */
#pragma nosched
#include "common.h"
#include "slots.h"

extern s32 gFieldDisplay;
extern void *gFieldWorkBuffer;
extern void *gParticleEmitterList;
extern f32 D_00239E14;
extern void MtxTransformFull();
extern s32 FogIsOn();

void ParticleDrawQuads(void) {
    u8 sp[48];
    f32 sp0;
    f32 sp4;
    f32 sp8;
    f32 spC;
    f32 sp10;
    f32 sp14;
    f32 sp18;
    f32 sp1C;
    s32 sp20;
    s32 sp24;
    f32 sp28;
    f32 sp2C;
    s32 (*temp_a2)(s32, s32, s32);
    f32 temp_f0;
    f32 temp_f0_2;
    f32 temp_f1;
    f32 temp_f1_2;
    f32 temp_f1_3;
    f32 temp_f1_4;
    f32 temp_f20;
    f32 temp_f20_2;
    f32 temp_f20_3;
    f32 temp_f22;
    f32 temp_f23;
    f32 temp_f24;
    f32 temp_f25;
    f32 temp_f26;
    f32 temp_f2;
    f32 temp_f3;
    f32 temp_f3_2;
    f32 temp_f3_3;
    f32 temp_f3_4;
    f32 temp_f4;
    f32 temp_f4_2;
    f32 temp_f4_3;
    f32 temp_f5;
    f32 temp_f6;
    f32 temp_f6_2;
    f32 temp_f6_3;
    f32 temp_f7;
    f32 temp_f7_2;
    f32 temp_f7_3;
    f32 temp_f8;
    f32 temp_f8_2;
    f32 var_f0;
    f32 var_f2;
    f32 var_f2_2;
    s32 temp_a0_2;
    s32 temp_s6;
    s32 var_a1;
    s32 var_s1;
    s32 var_s1_2;
    s32 var_s1_3;
    s32 var_s3;
    s32 var_s3_2;
    s32 var_s3_3;
    s32 var_s4;
    s32 var_v0;
    s32 var_v0_2;
    s32 var_v0_3;
    u16 temp_a0;
    u16 temp_v1;
    u8 *temp_s0;
    u8 *temp_s0_2;
    u8 *temp_s0_3;
    u8 *temp_s2;
    u8 *temp_v0;
    u8 *temp_v0_2;
    u8 *temp_v0_3;
    temp_s6 = *((s32 *) (((u8 *) gParticleEmitterList) + 0));
    temp_f25 = *((f32 *) (((u8 *) (&gFieldDisplay)) + 0x14));
    temp_f24 = *((f32 *) (((u8 *) (&gFieldDisplay)) + 0x2C));
    temp_f23 = *((f32 *) (((u8 *) (&gFieldDisplay)) + 4));
    temp_f22 = *((f32 *) (((u8 *) (&gFieldDisplay)) + 0x10));
    temp_f26 = D_00239E14;
    sp2C = 1.0f;
    sp20 = 0;
    sp24 = 0;
    sp28 = 1.0f;
    if (FogIsOn() != 0) {
        (*((s32 (**)()) njFogDisableSlot))();
    }
    var_s1 = 0;
    (*((s32 (**)()) njTextureClampSlot))(1);
    (*((s32 (**)()) njTextureClampSlot))(2);
    if (temp_s6 > 0) {
        do {
            temp_s2 = (*((s32 *) (((u8 *) gParticleEmitterList) + 4))) + (var_s1 * 0xC0);
            temp_v1 = *((u16 *) (((u8 *) temp_s2) + 4));
            if (temp_v1 & 0x10) {
                if (temp_v1 & 4) {
                    (*((s32 (**)()) njColorBlendingModeSlot))(1, 0xA);
                } else {
                    (*((s32 (**)()) njColorBlendingModeSlot))(1, 6);
                }
                temp_a0 = *((u16 *) (((u8 *) temp_s2) + 0xC));
                var_a1 = 0;
                var_s3 = 0;
                if ((temp_a0 << 0x10) > 0) {
                    temp_s0 = *((u8 **) (((u8 *) temp_s2) + 0xBC));
                    var_s4 = var_s1 + 1;
                    if ((*temp_s0) & 1) {
                        var_a1 = 1;
                    } else {
                        var_v0 = temp_a0 << 0x10;
                        loop_12:
                        var_s3 += 1;
                        if (var_s3 < (var_v0 >> 0x10)) {
                            var_v0 = temp_a0 << 0x10;
                            if ((*((var_s3 * 0x24) + temp_s0)) & 1) {
                                var_a1 = 1;
                            } else {
                                goto loop_12;
                            }
                        }
                    }
                } else {
                    var_s4 = var_s1 + 1;
                }
                if (var_a1 != 0) {
                    var_s3_2 = 0;
                    (*((s32 (**)()) njQuadTextureStartSlot))(1, var_a1);
                    if (((s16) (*((u16 *) (((u8 *) temp_s2) + 0xC)))) > 0) {
                        var_s1_2 = 0;
                        do {
                            temp_s0_2 = (*((u8 **) (((u8 *) temp_s2) + 0xBC))) + var_s1_2;
                            var_v0_2 = (*((u16 *) (((u8 *) temp_s2) + 0xC))) << 0x10;
                            if ((*((u8 *) (((u8 *) temp_s0_2) + 0))) & 1) {
                                temp_f4 = *((f32 *) (((u8 *) temp_s0_2) + 0x20));
                                temp_f3 = (f32) (*((s16 *) (((u8 *) temp_s2) + 0x10)));
                                temp_f20 = *((f32 *) (((u8 *) temp_s0_2) + 0x1C));
                                var_f2 = *((f32 *) (((u8 *) temp_s2) + 0x5C));
                                if (temp_f4 <= temp_f3) {
                                    temp_f1 = *((f32 *) (((u8 *) temp_s2) + 0x64));
                                    var_f2 = temp_f1 + (temp_f4 * ((var_f2 - temp_f1) / temp_f3));
                                }
                                temp_a2 = *((s32 (**)()) njSetQuadTextureGSlot);
                                temp_a2((*((s32 *) (((u8 *) temp_s2) + 0x70))) + (*((s8 *) (((u8 *) temp_s0_2) + 2))), (((s32) (var_f2 * 255.0f)) << 0x18) | 0xFFFFFF, temp_a2);
                                temp_f3_2 = *((f32 *) (((u8 *) temp_s0_2) + 0x20));
                                temp_f2 = (f32) (*((s16 *) (((u8 *) temp_s2) + 0xE)));
                                var_f0 = 1.0f;
                                temp_f8 = *((f32 *) (((u8 *) temp_s0_2) + 0xC));
                                if (temp_f3_2 <= temp_f2) {
                                    temp_f1_2 = *((f32 *) (((u8 *) temp_s2) + 0x60));
                                    var_f0 = temp_f1_2;
                                    var_f0 += temp_f3_2 * ((1.0f - temp_f1_2) / temp_f2);
                                }
                                temp_f6 = *((f32 *) (((u8 *) temp_s0_2) + 4));
                                temp_f7 = *((f32 *) (((u8 *) temp_s0_2) + 8));
                                sp0 = temp_f6;
                                sp4 = temp_f7;
                                sp8 = temp_f8;
                                spC = 1.0f;
                                MtxTransformFull((s32) sp, (s32) sp);
                                temp_f5 = 1.0f / temp_f8;
                                temp_f0 = (temp_f5 * temp_f23) * temp_f26;
                                temp_f20_2 = (temp_f20 * var_f0) * temp_f0;
                                temp_f6_2 = (temp_f0 * temp_f6) + temp_f22;
                                temp_f7_2 = ((temp_f0 * temp_f24) * temp_f7) + temp_f25;
                                sp18 = temp_f6_2 + temp_f20_2;
                                sp10 = temp_f6_2 - temp_f20_2;
                                sp1C = temp_f7_2 + temp_f20_2;
                                sp14 = temp_f7_2 - temp_f20_2;
                                (*((s32 (**)()) func_002585F8Slot))(&sp10, temp_f5);
                                (*((s32 (**)()) njQuadTextureEndSlot))();
                                var_v0_2 = (*((u16 *) (((u8 *) temp_s2) + 0xC))) << 0x10;
                            }
                            var_s3_2 += 1;
                            var_s1_2 += 0x24;
                        }
                        while (var_s3_2 < (var_v0_2 >> 0x10));
                    }
                    (*((s32 (**)()) njQuadTextureEndSlot))(*((u16 *) (((u8 *) temp_s2) + 0xC)));
                    if ((*((u16 *) (((u8 *) temp_s2) + 4))) & 8) {
                        var_s3_3 = 0;
                        (*((s32 (**)()) njColorBlendingModeSlot))(1, 6);
                        (*((s32 (**)()) njSetTextureNumGSlot))(0x31020);
                        (*((s32 (**)()) njDrawTexture3DExStartSlot))(1);
                        if (((s16) (*((u16 *) (((u8 *) temp_s2) + 0xC)))) > 0) {
                            var_s1_3 = 0;
                            do {
                                temp_s0_3 = (*((u8 **) (((u8 *) temp_s2) + 0xBC))) + var_s1_3;
                                var_v0_3 = (*((u16 *) (((u8 *) temp_s2) + 0xC))) << 0x10;
                                if ((*((u8 *) (((u8 *) temp_s0_3) + 0))) & 1) {
                                    temp_f4_2 = *((f32 *) (((u8 *) temp_s0_3) + 0x20));
                                    temp_f3_3 = (f32) (*((s16 *) (((u8 *) temp_s2) + 0x10)));
                                    temp_f20_3 = *((f32 *) (((u8 *) temp_s0_3) + 0x1C));
                                    var_f2_2 = *((f32 *) (((u8 *) temp_s2) + 0x5C));
                                    if (temp_f4_2 <= temp_f3_3) {
                                        temp_f1_3 = *((f32 *) (((u8 *) temp_s2) + 0x64));
                                        var_f2_2 = temp_f1_3 + (temp_f4_2 * ((var_f2_2 - temp_f1_3) / temp_f3_3));
                                    }
                                    temp_f8_2 = *((f32 *) (((u8 *) temp_s0_3) + 0xC));
                                    temp_f6_3 = *((f32 *) (((u8 *) temp_s0_3) + 4));
                                    temp_f4_3 = temp_f8_2 - temp_f20_3;
                                    temp_f3_4 = temp_f6_3 - temp_f20_3;
                                    temp_f7_3 = (*((f32 *) (((u8 *) temp_s2) + 0x3C))) + (*((f32 *) (((u8 *) temp_s2) + 0x68)));
                                    temp_f1_4 = temp_f8_2 + temp_f20_3;
                                    *((f32 *) (((u8 *) gFieldWorkBuffer) + 0)) = temp_f3_4;
                                    temp_a0_2 = (((s32) (var_f2_2 * 128.0f)) << 0x18) + 0xFFFFFF;
                                    *((f32 *) (((u8 *) gFieldWorkBuffer) + 4)) = temp_f7_3;
                                    *((s32 *) (((u8 *) gFieldWorkBuffer) + 0x14)) = temp_a0_2;
                                    temp_f0_2 = temp_f6_3 + temp_f20_3;
                                    *((f32 *) (((u8 *) gFieldWorkBuffer) + 8)) = temp_f4_3;
                                    *((s32 *) (((u8 *) gFieldWorkBuffer) + 0xC)) = 0;
                                    *((s32 *) (((u8 *) gFieldWorkBuffer) + 0x10)) = 0;
                                    temp_v0 = gFieldWorkBuffer + 0x18;
                                    *((s32 *) (((u8 *) temp_v0) + 0x14)) = temp_a0_2;
                                    *((f32 *) (((u8 *) gFieldWorkBuffer) + 0x18)) = temp_f3_4;
                                    *((f32 *) (((u8 *) temp_v0) + 4)) = temp_f7_3;
                                    *((f32 *) (((u8 *) temp_v0) + 8)) = temp_f1_4;
                                    *((s32 *) (((u8 *) temp_v0) + 0xC)) = 0;
                                    *((f32 *) (((u8 *) temp_v0) + 0x10)) = 1.0f;
                                    temp_v0_2 = temp_v0 + 0x18;
                                    *((s32 *) (((u8 *) temp_v0_2) + 0x14)) = temp_a0_2;
                                    *((f32 *) (((u8 *) temp_v0_2) + 8)) = temp_f4_3;
                                    *((f32 *) (((u8 *) temp_v0) + 0x18)) = temp_f0_2;
                                    *((f32 *) (((u8 *) temp_v0_2) + 4)) = temp_f7_3;
                                    *((f32 *) (((u8 *) temp_v0_2) + 0xC)) = 1.0f;
                                    *((s32 *) (((u8 *) temp_v0_2) + 0x10)) = 0;
                                    temp_v0_3 = temp_v0_2 + 0x18;
                                    *((s32 *) (((u8 *) temp_v0_3) + 0x14)) = temp_a0_2;
                                    *((f32 *) (((u8 *) temp_v0_2) + 0x18)) = temp_f0_2;
                                    *((f32 *) (((u8 *) temp_v0_3) + 4)) = temp_f7_3;
                                    *((f32 *) (((u8 *) temp_v0_3) + 8)) = temp_f1_4;
                                    *((f32 *) (((u8 *) temp_v0_3) + 0xC)) = 1.0f;
                                    *((f32 *) (((u8 *) temp_v0_3) + 0x10)) = 1.0f;
                                    (*((s32 (**)()) njDrawTexture3DExSetDataSlot))(temp_v0_3 - 0x48, 4);
                                    var_v0_3 = (*((u16 *) (((u8 *) temp_s2) + 0xC))) << 0x10;
                                }
                                var_s3_3 += 1;
                                var_s1_3 += 0x24;
                            }
                            while (var_s3_3 < (var_v0_3 >> 0x10));
                        }
                        var_s1 = var_s4;
                        (*((s32 (**)()) njDrawTexture3DExEndSlot))(*((u16 *) (((u8 *) temp_s2) + 0xC)));
                    } else {
                        goto block_36;
                    }
                } else {
                    goto block_36;
                }
            } else {
                var_s4 = var_s1 + 1;
                block_36:
                var_s1 = var_s4;
            }
        }
        while (var_s1 < temp_s6);
    }
    (*((s32 (**)()) njColorBlendingModeSlot))(0, 8);
    (*((s32 (**)()) njColorBlendingModeSlot))(1, 6);
    if (FogIsOn() != 0) {
        (*((s32 (**)()) njFogEnableSlot))();
    }
    (*((s32 (**)()) njTextureClampSlot))(0);
}
