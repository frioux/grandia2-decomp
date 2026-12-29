/* score 10740 - compiling draft, structure and types not yet matched */
#include "common.h"
#include "slots.h"

extern f32 gFieldInvViewMatrix;
extern s32 D_2497A0;
extern f32 D_2497B0;
extern void MtxLoad();
extern void MtxTransformFull();
extern void AnglesToVec();

void ParticleEmitterUpdate(u8 *arg0) {
    u8 *sp0;
    f32 temp_f12;
    f32 temp_f1;
    f32 temp_f20;
    f32 temp_f20_2;
    f32 temp_f20_3;
    f32 temp_f20_4;
    f32 temp_f21;
    f32 temp_f21_2;
    f32 temp_f21_3;
    f32 temp_f22;
    f32 temp_f22_2;
    f32 temp_f22_3;
    f32 temp_f23;
    f32 temp_f2;
    f32 var_f25;
    s16 temp_a0_3;
    s16 temp_a0_6;
    s16 var_v0_2;
    s32 temp_s0;
    s32 temp_s1;
    s32 temp_s1_2;
    s32 temp_s3;
    s32 temp_s3_2;
    s32 var_s4;
    s32 var_s4_2;
    s32 var_v0;
    s32 var_v0_3;
    s8 temp_a0_2;
    u16 temp_a1;
    u16 temp_a2_2;
    u16 var_a0;
    u8 temp_a2;
    u8 temp_v1;
    u8 *temp_a0;
    u8 *temp_a0_4;
    u8 *temp_a0_5;
    u8 *temp_s0_2;
    u8 *var_a3;

    if (!((*(u16 *)((u8 *)(arg0) + 4)) & 0x20)) {
        temp_s0 = (*(s32 *)((u8 *)(arg0) + 0x6C));
        sp0 = (*(void **)((u8 *)(arg0) + 0xBC));
        if (temp_s0 != 0) {
            MtxLoad(&gFieldInvViewMatrix);
            (*(s32 (**)())njMultiMatrixSlot)(0, temp_s0 + 0xC);
            (*(f32 *)((u8 *)(&D_2497A0) + -0x6860)) = (f32) (*(f32 *)((u8 *)(arg0) + 0x2C));
            temp_a0 = &D_2497A0 + 4;
            (*(f32 *)((u8 *)(&D_2497A0) + 4)) = (f32) (*(f32 *)((u8 *)(arg0) + 0x30));
            (*(f32 *)((u8 *)((temp_a0 + 4)) + 4)) = 1.0f;
            (*(f32 *)((u8 *)(temp_a0) + 4)) = (f32) (*(f32 *)((u8 *)(arg0) + 0x34));
            MtxTransformFull((s32) &D_2497A0, (s32) &D_2497A0);
        } else {
            (*(f32 *)((u8 *)(&D_2497A0) + -0x6860)) = (f32) (*(f32 *)((u8 *)(arg0) + 0x2C));
            (*(f32 *)((u8 *)(&D_2497A0) + 4)) = (f32) (*(f32 *)((u8 *)(arg0) + 0x30));
            (*(f32 *)((u8 *)((&D_2497A0 + 4)) + 4)) = (f32) (*(f32 *)((u8 *)(arg0) + 0x34));
        }
        var_s4 = 0;
        (*(f32 *)((u8 *)(arg0) + 0x38)) = (f32) (*(f32 *)((u8 *)(&D_2497A0) + -0x6860));
        (*(f32 *)((u8 *)(arg0) + 0x3C)) = (f32) (*(f32 *)((u8 *)(&D_2497A0) + 4));
        (*(f32 *)((u8 *)(arg0) + 0x40)) = (f32) (*(f32 *)((u8 *)((&D_2497A0 + 4)) + 4));
        if ((*(s16 *)((u8 *)(arg0) + 0xC)) > 0) {
            var_a3 = sp0;
            do {
                temp_a2 = (*(u8 *)((u8 *)(var_a3) + 0));
                var_v0 = (u16) (*(s16 *)((u8 *)(arg0) + 0xC)) << 0x10;
                if (temp_a2 & 1) {
                    (*(f32 *)((u8 *)(var_a3) + 0x20)) = (f32) ((*(f32 *)((u8 *)(var_a3) + 0x20)) - 1.0f);
                    temp_a0_2 = (*(u8 *)((u8 *)(var_a3) + 1)) + 1;
                    (*(f32 *)((u8 *)(var_a3) + 4)) = (f32) ((*(f32 *)((u8 *)(var_a3) + 4)) + (*(f32 *)((u8 *)(var_a3) + 0x10)));
                    (*(f32 *)((u8 *)(var_a3) + 8)) = (f32) ((*(f32 *)((u8 *)(var_a3) + 8)) + (*(f32 *)((u8 *)(var_a3) + 0x14)));
                    (*(f32 *)((u8 *)(var_a3) + 0xC)) = (f32) ((*(f32 *)((u8 *)(var_a3) + 0xC)) + (*(f32 *)((u8 *)(var_a3) + 0x18)));
                    (*(u8 *)((u8 *)(var_a3) + 1)) = (u8) temp_a0_2;
                    if (temp_a0_2 >= (*(s16 *)((u8 *)(arg0) + 0x76))) {
                        (*(u8 *)((u8 *)(var_a3) + 1)) = 0U;
                        (*(u8 *)((u8 *)(var_a3) + 2)) = (u8) ((*(u8 *)((u8 *)(var_a3) + 2)) + 1);
                    }
                    if ((s8) (*(u8 *)((u8 *)(var_a3) + 2)) >= (*(s16 *)((u8 *)(arg0) + 0x74))) {
                        (*(u8 *)((u8 *)(var_a3) + 2)) = 0U;
                    }
                    if ((*(f32 *)((u8 *)(var_a3) + 0x20)) <= 0.0f) {
                        (*(u8 *)((u8 *)(var_a3) + 0)) = (u8) (temp_a2 & ~1);
                    }
                    var_v0 = (u16) (*(s16 *)((u8 *)(arg0) + 0xC)) << 0x10;
                }
                var_s4 += 1;
                var_a3 += 0x24;
            } while (var_s4 < (var_v0 >> 0x10));
        }
        temp_a1 = (*(u16 *)((u8 *)(arg0) + 4));
        if (temp_a1 & 1) {
            temp_a2_2 = (u16) (*(s16 *)((u8 *)(arg0) + 8));
            var_a0 = (u16) (*(s16 *)((u8 *)(arg0) + 6));
            if ((*(s16 *)((u8 *)(arg0) + 6)) >= ((*(s16 *)((u8 *)(arg0) + 8)) + (*(s16 *)((u8 *)(arg0) + 0xA)))) {
                (*(s16 *)((u8 *)(arg0) + 6)) = 0;
                if (!(temp_a1 & 2)) {
                    (*(u16 *)((u8 *)(arg0) + 4)) = (u16) (temp_a1 & 0xFFFE);
                    return;
                }
                var_a0 = 0;
                goto block_20;
            }
block_20:
            if ((var_a0 << 0x10) < (temp_a2_2 << 0x10)) {
                temp_f12 = (*(f32 *)((u8 *)(arg0) + 0x20)) + (*(f32 *)((u8 *)(arg0) + 0x58));
                (*(f32 *)((u8 *)(arg0) + 0x20)) = temp_f12;
                if (temp_f12 < 1.0f) {
                    var_v0_2 = var_a0 + 1;
                } else {
                    var_s4_2 = 0;
                    var_f25 = (*(f32 (**)())floorfSlot)(var_a0, temp_a1, temp_a2_2, temp_f12);
                    (*(f32 *)((u8 *)(arg0) + 0x20)) = (f32) ((*(f32 *)((u8 *)(arg0) + 0x20)) - var_f25);
                    if ((*(s16 *)((u8 *)(arg0) + 0xC)) > 0) {
loop_28:
                        temp_s0_2 = sp0 + (var_s4_2 * 0x24);
                        temp_v1 = (*(u8 *)((u8 *)(temp_s0_2) + 0));
                        var_v0_3 = (u16) (*(s16 *)((u8 *)(arg0) + 0xC)) << 0x10;
                        if (!(temp_v1 & 1)) {
                            (*(s8 *)((u8 *)(temp_s0_2) + 2)) = 0;
                            (*(u8 *)((u8 *)(temp_s0_2) + 0)) = (u8) (temp_v1 | 1);
                            (*(s8 *)((u8 *)(temp_s0_2) + 1)) = 0;
                            temp_f20 = (f32) (*(s32 (**)())syRandSlot)() * 0.000030517578f * (*(f32 *)((u8 *)(arg0) + 0x54));
                            temp_f23 = 2.0f * ((f32) (*(s32 (**)())syRandSlot)() * 0.000030517578f) * 3.1415f;
                            temp_f21 = temp_f20 * (*(f32 (**)())sinfSlot)(temp_f23);
                            temp_a0_3 = (*(s16 *)((u8 *)(arg0) + 0x18));
                            temp_f22 = (f32) (*(s16 *)((u8 *)(arg0) + 0x1A));
                            temp_f20_2 = temp_f20 * (*(f32 (**)())cosfSlot)(temp_f23);
                            temp_a0_4 = &D_2497A0 + 4;
                            (*(f32 *)((u8 *)(temp_s0_2) + 0x20)) = (f32) (((f32) temp_a0_3 + ((f32) (*(s32 (**)())syRandSlot)(temp_a0_3) * 0.000030517578f * temp_f22)) - (temp_f22 * 0.5f));
                            (*(f32 *)((u8 *)(&D_2497A0) + -0x6860)) = (f32) (*(f32 *)((u8 *)(arg0) + 0x2C));
                            (*(f32 *)((u8 *)(&D_2497A0) + 4)) = (f32) (*(f32 *)((u8 *)(arg0) + 0x30));
                            (*(f32 *)((u8 *)((temp_a0_4 + 4)) + 4)) = 1.0f;
                            (*(f32 *)((u8 *)(temp_a0_4) + 4)) = (f32) (*(f32 *)((u8 *)(arg0) + 0x34));
                            (*(f32 *)((u8 *)(&D_2497A0) + -0x6860)) = (f32) ((*(f32 *)((u8 *)(&D_2497A0) + -0x6860)) + temp_f21);
                            (*(f32 *)((u8 *)(&D_2497A0) + 8)) = (f32) ((*(f32 *)((u8 *)(&D_2497A0) + 8)) + temp_f20_2);
                            if ((*(s32 *)((u8 *)(arg0) + 0x6C)) != 0) {
                                MtxTransformFull((s32) &D_2497A0, (s32) &D_2497A0);
                            }
                            temp_a0_5 = &D_2497A0 + 4;
                            (*(f32 *)((u8 *)(temp_s0_2) + 4)) = (f32) *(f32 *)0x2497A0;
                            (*(f32 *)((u8 *)(temp_s0_2) + 8)) = (f32) (*(f32 *)((u8 *)(&D_2497A0) + 4));
                            (*(f32 *)((u8 *)(temp_s0_2) + 0xC)) = (f32) (*(f32 *)((u8 *)(temp_a0_5) + 4));
                            temp_f21_2 = (*(f32 *)((u8 *)(arg0) + 0x24));
                            temp_f22_2 = (*(f32 *)((u8 *)(arg0) + 0x28));
                            temp_s3 = (*(s32 *)((u8 *)(arg0) + 0x44));
                            temp_f20_3 = (f32) (*(s32 *)((u8 *)(arg0) + 0x48));
                            temp_f21_3 = (temp_f21_2 + (2.0f * ((f32) (*(s32 (**)())syRandSlot)((s16) temp_a0_5) * 0.000030517578f) * temp_f22_2)) - temp_f22_2;
                            temp_f20_4 = (f32) (*(s32 *)((u8 *)(arg0) + 0x50));
                            temp_s3_2 = (s32) (((f32) temp_s3 + (2.0f * ((f32) (*(s32 (**)())syRandSlot)() * 0.000030517578f) * temp_f20_3)) - temp_f20_3);
                            temp_s1 = (*(s32 *)((u8 *)(arg0) + 0x4C));
                            temp_s1_2 = (s32) (((f32) temp_s1 + (2.0f * ((f32) (*(s32 (**)())syRandSlot)() * 0.000030517578f) * temp_f20_4)) - temp_f20_4);
                            if ((*(s32 *)((u8 *)(arg0) + 0x6C)) != 0) {
                                AnglesToVec(&D_2497B0, temp_s3_2, temp_s1_2);
                                (*(s32 *)((u8 *)(&D_2497B0) + 0xC)) = 0;
                                MtxTransformFull((s32) &D_2497B0, (s32) &D_2497B0);
                                temp_f2 = -temp_f21_3;
                                (*(f32 *)((u8 *)(temp_s0_2) + 0x10)) = (f32) (*(f32 *)0x2497B0 * temp_f2);
                                (*(f32 *)((u8 *)(temp_s0_2) + 0x14)) = (f32) ((*(f32 *)((u8 *)(&D_2497B0) + 4)) * temp_f2);
                                (*(f32 *)((u8 *)(temp_s0_2) + 0x18)) = (f32) ((*(f32 *)((u8 *)(&D_2497B0) + 8)) * temp_f2);
                            } else {
                                AnglesToVec(temp_s0_2 + 0x10, temp_s3_2, temp_s1_2);
                                temp_f1 = -temp_f21_3;
                                (*(f32 *)((u8 *)(temp_s0_2) + 0x10)) = (f32) ((*(f32 *)((u8 *)(temp_s0_2) + 0x10)) * temp_f1);
                                (*(f32 *)((u8 *)(temp_s0_2) + 0x18)) = (f32) ((*(f32 *)((u8 *)(temp_s0_2) + 0x18)) * temp_f1);
                                (*(f32 *)((u8 *)(temp_s0_2) + 0x14)) = (f32) ((*(f32 *)((u8 *)(temp_s0_2) + 0x14)) * temp_f1);
                            }
                            temp_a0_6 = (*(s16 *)((u8 *)(arg0) + 0x1C));
                            temp_f22_3 = (f32) (*(s16 *)((u8 *)(arg0) + 0x1E));
                            var_f25 -= 1.0f;
                            (*(f32 *)((u8 *)(temp_s0_2) + 0x1C)) = (f32) (((f32) temp_a0_6 + (2.0f * ((f32) (*(s32 (**)())syRandSlot)(temp_a0_6) * 0.000030517578f) * temp_f22_3)) - temp_f22_3);
                            if (var_f25 != 0.0f) {
                                var_v0_3 = (u16) (*(s16 *)((u8 *)(arg0) + 0xC)) << 0x10;
                                goto block_36;
                            }
                        } else {
block_36:
                            var_s4_2 += 1;
                            if (var_s4_2 < (var_v0_3 >> 0x10)) {
                                goto loop_28;
                            }
                        }
                    }
                    var_v0_2 = (u16) (*(s16 *)((u8 *)(arg0) + 6)) + 1;
                }
            } else {
                var_v0_2 = var_a0 + 1;
            }
            (*(s16 *)((u8 *)(arg0) + 6)) = var_v0_2;
        }
    }
}
