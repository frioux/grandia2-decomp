/* score 17654 - near miss, registers or instruction order differ */
#include "common.h"
#include "slots.h"

extern s32 gFldRainDropFlags;
extern s32 gFldRainSplashes;
extern s32 D_249738;
extern s32 gFldRainVertexCount;
extern s32 gFldRainTriCount;
extern s32 gFldRainDropCount;
extern s32 gFldRainSplashCount;
extern s32 D_0023B1D4;
extern s32 D_0023B1D8;
extern s32 D_0023B1DC;
extern s32 D_0023B1E0;
extern s32 D_0023B1E4;
extern s32 D_0023B1EC;
extern s32 D_0023B1F0;
extern s32 D_0023B1F4;
extern void *FieldHeapAlloc();
extern void FieldHeapFree();
extern void FldRainDropQuadBuild();
extern void FldRainDraw();

void FldRainDrawAll(void) {
    u8 sp[128];
    f32 sp10;
    f32 sp14;
    f32 sp18;
    f32 sp1C;
    f32 sp20;
    s32 sp24;
    f32 sp28;
    f32 sp2C;
    f32 sp30;
    f32 sp34;
    f32 sp38;
    s32 sp3C;
    f32 sp40;
    f32 sp44;
    f32 sp48;
    f32 sp4C;
    f32 sp50;
    s32 sp54;
    f32 sp58;
    f32 sp5C;
    f32 sp60;
    f32 sp64;
    f32 sp68;
    s32 sp6C;
    u8 *sp70;
    u8 *sp74;
    s32 sp78;
    s32 sp7C;
    f32 temp_f0;
    f32 temp_f12;
    f32 temp_f1;
    f32 temp_f1_2;
    f32 temp_f3;
    f32 temp_f4;
    f32 temp_f5;
    f32 temp_f5_2;
    f32 temp_f6;
    f32 var_f21;
    s16 temp_a1;
    s16 temp_a2;
    s16 temp_a3;
    s32 *var_s7;
    s32 *var_v0;
    s32 temp_a0;
    s32 temp_s0;
    s32 temp_s3;
    s32 temp_v0_2;
    s32 temp_v0_3;
    s32 temp_v0_4;
    s32 temp_v1_2;
    s32 var_s1;
    s32 var_s1_2;
    s32 var_s1_3;
    s32 var_s1_4;
    s8 temp_v1;
    u8 *temp_a0_2;
    u8 *temp_a3_2;
    u8 *temp_s0_2;
    u8 *temp_s0_3;
    u8 *temp_s2;
    u8 *temp_t0;
    u8 *temp_v0;
    u8 *temp_v0_5;
    u8 *temp_v0_6;
    if ((gFldRainDropCount > 0) && ((temp_s3 = D_0023B1E0 * 0x10101, temp_s0 = D_0023B1E4 * 0x10101, temp_v0 = FieldHeapAlloc(gFldRainDropCount * 8), temp_v0 != 0))) {
        var_s1 = 0;
        if (gFldRainDropCount > 0) {
            var_s7 = (s32 *) 0x240000;
            do {
                temp_a0 = var_s1 * 8;
                temp_f1 = *((f32 *) (((u8 *) (temp_a0 + gFldRainDropFlags)) + 4));
                temp_a0_2 = temp_v0;
                temp_a0_2 += temp_a0;
                var_s1 += 1;
                *((s32 *) (((u8 *) temp_a0_2) + 4)) = (s32) (temp_s0 + (((s32) (((f32) D_0023B1DC) * temp_f1)) << 0x18));
                *((s32 *) (((u8 *) temp_a0_2) + 0)) = (s32) (temp_s3 + (((s32) (((f32) D_0023B1D8) * temp_f1)) << 0x18));
            }
            while (var_s1 < gFldRainDropCount);
        } else {
            var_s7 = &D_0023B1F0;
        }
        if (D_0023B1D4 == 0) {
            (*((s32 (**)()) njColorBlendingModeSlot))(0, 8);
            (*((s32 (**)()) njColorBlendingModeSlot))(1, 6);
            (*((s32 (**)()) njDrawLine3DSlot))(sp, gFldRainDropCount, 0x40);
            if (D_0023B1F4 == 1) {
                FldRainDraw();
            }
        } else {
            (*((s32 (**)()) njColorBlendingModeSlot))(1, 0xA);
            (*((s32 (**)()) njDrawLine3DSlot))(sp, gFldRainDropCount, 0x40);
            if (D_0023B1F4 == 1) {
                FldRainDraw();
            }
            (*((s32 (**)()) njColorBlendingModeSlot))(0, 8);
            (*((s32 (**)()) njColorBlendingModeSlot))(1, 6);
        }
        FieldHeapFree((s32) temp_v0);
        if ((*var_s7) != 0) {
            if ((*((s32 (**)()) njSetTextureNumGSlot))(0x2001) != 1) {
                (*((s32 (**)()) njSetTextureNumGSlot))(0x1000);
            }
            if ((*var_s7) & 2) {
                FldRainDropQuadBuild();
            }
            var_s1_2 = 0;
            (*((s32 (**)()) njDrawTexture3DExStartSlot))(1);
            if (gFldRainSplashCount > 0) {
                temp_v0_2 = gFldRainSplashes;
                do {
                    temp_s0_2 = temp_v0_2 + (var_s1_2 * 0x10);
                    temp_v0_3 = gFldRainSplashCount;
                    if ((*((s8 *) (((u8 *) temp_s0_2) + 0))) != 0) {
                        temp_f0 = ((f32) ((*((u8 *) (((u8 *) temp_s0_2) + 1))) & 3)) * 0.25f;
                        temp_f1_2 = temp_f0 + 0.25f;
                        sp1C = temp_f0;
                        sp34 = temp_f0;
                        sp64 = temp_f1_2;
                        sp4C = temp_f1_2;
                        temp_v1 = (s8) (*((u8 *) (((u8 *) temp_s0_2) + 1)));
                        var_f21 = 0.25f;
                        if (temp_v1 < 4) {
                            var_f21 = 0.0f;
                        }
                        temp_v0_4 = 0x90FFFFFF - (temp_v1 << 0x1C);
                        sp6C = temp_v0_4;
                        sp24 = temp_v0_4;
                        sp3C = temp_v0_4;
                        sp54 = temp_v0_4;
                        if ((*var_s7) & 1) {
                            temp_f4 = var_f21 + 0.5f;
                            sp10 = (*((f32 *) (((u8 *) temp_s0_2) + 4))) - 32.0f;
                            temp_f5 = var_f21 + 0.75f;
                            sp14 = *((f32 *) (((u8 *) temp_s0_2) + 8));
                            sp20 = temp_f4;
                            sp18 = (*((f32 *) (((u8 *) temp_s0_2) + 0xC))) - 32.0f;
                            sp28 = (*((f32 *) (((u8 *) temp_s0_2) + 4))) - 32.0f;
                            sp2C = *((f32 *) (((u8 *) temp_s0_2) + 8));
                            sp38 = temp_f5;
                            sp30 = (*((f32 *) (((u8 *) temp_s0_2) + 0xC))) + 32.0f;
                            sp40 = (*((f32 *) (((u8 *) temp_s0_2) + 4))) + 32.0f;
                            sp44 = *((f32 *) (((u8 *) temp_s0_2) + 8));
                            sp50 = temp_f4;
                            sp48 = (*((f32 *) (((u8 *) temp_s0_2) + 0xC))) - 32.0f;
                            sp58 = (*((f32 *) (((u8 *) temp_s0_2) + 4))) + 32.0f;
                            sp5C = *((f32 *) (((u8 *) temp_s0_2) + 8));
                            sp68 = temp_f5;
                            sp60 = (*((f32 *) (((u8 *) temp_s0_2) + 0xC))) + 32.0f;
                            (*((s32 (**)()) njDrawTexture3DExSetDataSlot))(&sp10, 4);
                        }
                        if ((*var_s7) & 2) {
                            temp_f12 = var_f21 + 0.25f;
                            sp10 = (*((f32 *) (((u8 *) temp_s0_2) + 4))) + (*((f32 *) (((u8 *) (&D_249738)) + (-0x68C8))));
                            sp14 = (*((f32 *) (((u8 *) temp_s0_2) + 8))) + (*((f32 *) (((u8 *) (&D_249738)) + 4)));
                            sp20 = var_f21;
                            sp18 = (*((f32 *) (((u8 *) temp_s0_2) + 0xC))) + (*((f32 *) (((u8 *) (&D_249738)) + 8)));
                            sp28 = (*((f32 *) (((u8 *) temp_s0_2) + 4))) + (*((f32 *) (((u8 *) (&D_249738)) + 0xC)));
                            sp2C = (*((f32 *) (((u8 *) temp_s0_2) + 8))) + (*((f32 *) (((u8 *) (&D_249738)) + 0x10)));
                            sp38 = temp_f12;
                            sp30 = (*((f32 *) (((u8 *) temp_s0_2) + 0xC))) + (*((f32 *) (((u8 *) (&D_249738)) + 0x14)));
                            sp40 = (*((f32 *) (((u8 *) temp_s0_2) + 4))) + (*((f32 *) (((u8 *) (&D_249738)) + 0x18)));
                            sp44 = (*((f32 *) (((u8 *) temp_s0_2) + 8))) + (*((f32 *) (((u8 *) (&D_249738)) + 0x1C)));
                            sp50 = var_f21;
                            sp48 = (*((f32 *) (((u8 *) temp_s0_2) + 0xC))) + (*((f32 *) (((u8 *) (&D_249738)) + 0x20)));
                            sp58 = (*((f32 *) (((u8 *) temp_s0_2) + 4))) + (*((f32 *) (((u8 *) (&D_249738)) + 0x24)));
                            sp5C = (*((f32 *) (((u8 *) temp_s0_2) + 8))) + (*((f32 *) (((u8 *) (&D_249738)) + 0x28)));
                            sp68 = temp_f12;
                            sp60 = (*((f32 *) (((u8 *) temp_s0_2) + 0xC))) + (*((f32 *) (((u8 *) (&D_249738)) + 0x2C)));
                            (*((s32 (**)()) njDrawTexture3DExSetDataSlot))(&sp10, 4, temp_f12);
                        }
                    }
                    var_s1_2 += 1;
                }
                while (var_s1_2 < temp_v0_3);
            }
            (*((s32 (**)()) njDrawTexture3DExEndSlot))();
            if (D_0023B1EC != 0) {
                temp_s0_3 = FieldHeapAlloc(0x30);
                temp_s2 = FieldHeapAlloc(0x10);
                if (temp_s0_3 != 0) {
                    if (temp_s2 == 0) {
                        FieldHeapFree((s32) temp_s0_3);
                        goto block_35;
                    }
                    sp7C = 4;
                    sp70 = temp_s0_3;
                    sp74 = temp_s2;
                    var_s1_3 = 3;
                    sp78 = 0;
                    var_v0 = temp_s2 + 0xC;
                    do {
                        *var_v0 = 0xFF808080;
                        var_s1_3 -= 1;
                        var_v0 -= 4;
                    }
                    while (var_s1_3 >= 0);
                    var_s1_4 = 0;
                    if (gFldRainTriCount > 0) {
                        loop_41:
                        temp_v0_5 = (var_s1_4 * 0x14) + (*((s32 *) 0x24977C));
                        temp_a3 = *((s16 *) (((u8 *) temp_v0_5) + 0));
                        temp_a2 = *((s16 *) (((u8 *) temp_v0_5) + 4));
                        temp_a1 = *((s16 *) (((u8 *) temp_v0_5) + 2));
                        if (((temp_a3 < gFldRainVertexCount) && (temp_a1 < gFldRainVertexCount)) && (temp_a2 < gFldRainVertexCount)) {
                            temp_v1_2 = *((s32 *) 0x249778);
                            var_s1_4 += 1;
                            temp_a3_2 = (temp_a3 * 0xC) + temp_v1_2;
                            temp_f6 = *((f32 *) (((u8 *) temp_a3_2) + 0));
                            temp_v0_6 = (temp_a1 * 0xC) + temp_v1_2;
                            temp_t0 = (temp_a2 * 0xC) + temp_v1_2;
                            *((f32 *) (((u8 *) temp_s0_3) + 0)) = temp_f6;
                            temp_f3 = (*((f32 *) (((u8 *) temp_a3_2) + 4))) + 1.0f;
                            *((f32 *) (((u8 *) temp_s0_3) + 4)) = temp_f3;
                            temp_f5_2 = *((f32 *) (((u8 *) temp_a3_2) + 8));
                            *((f32 *) (((u8 *) temp_s0_3) + 8)) = temp_f5_2;
                            *((f32 *) (((u8 *) temp_s0_3) + 0xC)) = (f32) (*((f32 *) (((u8 *) temp_v0_6) + 0)));
                            *((f32 *) (((u8 *) temp_s0_3) + 0x10)) = (f32) ((*((f32 *) (((u8 *) temp_v0_6) + 4))) + 1.0f);
                            *((f32 *) (((u8 *) temp_s0_3) + 0x14)) = (f32) (*((f32 *) (((u8 *) temp_v0_6) + 8)));
                            *((f32 *) (((u8 *) temp_s0_3) + 0x18)) = (f32) (*((f32 *) (((u8 *) temp_t0) + 0)));
                            *((f32 *) (((u8 *) temp_s0_3) + 0x1C)) = (f32) ((*((f32 *) (((u8 *) temp_t0) + 4))) + 1.0f);
                            *((f32 *) (((u8 *) temp_s0_3) + 0x24)) = temp_f6;
                            *((f32 *) (((u8 *) temp_s0_3) + 0x20)) = (f32) (*((f32 *) (((u8 *) temp_t0) + 8)));
                            *((f32 *) (((u8 *) temp_s0_3) + 0x28)) = temp_f3;
                            *((f32 *) (((u8 *) temp_s0_3) + 0x2C)) = temp_f5_2;
                            (*((s32 (**)()) njDrawLine3DSlot))(&sp70, 3, 2, temp_a3_2);
                            if (var_s1_4 < gFldRainTriCount) {
                                goto loop_41;
                            }
                        }
                    }
                    FieldHeapFree((s32) temp_s2);
                    FieldHeapFree((s32) temp_s0_3);
                } else {
                    block_35:
                    if (temp_s2 != 0) {
                        FieldHeapFree((s32) temp_s2);
                    }
                }
            }
        }
    }
}
