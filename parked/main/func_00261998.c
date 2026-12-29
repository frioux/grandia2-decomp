/* score 48237: a compiling draft from the disc's code, not yet worked on. */
#include "common.h"

s32 njCnkShapeGetVertex(f32 *, s32, s16, s32);
s32 njCnkWrapTexCoord(u32);
s32 thTransformVertexNormal(s64 *, s32, s64, s64);
s32 vtxpool_list(s32, s32, void **, s32);
s32 scePrintf();
extern s32 njVertexBuffer;
extern s32 njBlendSrcMode;
extern s32 njBlendDstMode;
extern s32 cnkMorphVertices;
extern u8 njTexClamp;
extern u8 njTexFlip;
extern s32 sysHeapNodes;
extern s32 njCnkDiffuseColor[];
extern s32 njCnkSpecularColor[];
extern s32 njCnkAmbientColor[];
extern s32 thPacketTexId[];
extern void *thCurrentModelCache[];
extern s32 cnkMorphParts[];

void thStripGenerate(void *arg0, u32 arg1, s16 *arg2, s32 arg3, f32 fparg0) {
    s32 unksp44;
    s32 unksp3C;
    s32 unksp34;
    s32 sp18;
    s32 sp14;
    s32 saved_reg_f22;
    s32 saved_reg_f21;
    f32 sp10;
    s64 sp30;
    s64 sp38;
    s64 sp40;
    s64 sp48;
    s64 sp50;
    s64 sp58;
    s64 sp60;
    s64 sp68;
    void *sp70;
    s32 sp74;
    s32 sp78;
    u32 sp7C;
    s32 sp80;
    s32 sp84;
    void *sp88;
    s32 sp8C;
    s32 sp90;
    s32 sp94;
    s64 spA0;
    f32 temp_f0;
    f32 temp_f0_10;
    f32 temp_f0_2;
    f32 temp_f0_3;
    f32 temp_f0_4;
    f32 temp_f0_5;
    f32 temp_f0_6;
    f32 temp_f0_7;
    f32 temp_f0_8;
    f32 temp_f0_9;
    f32 temp_f1;
    f32 temp_f1_2;
    f32 temp_f1_3;
    f32 temp_f1_4;
    f32 temp_f1_5;
    f32 temp_f2;
    f32 temp_f2_2;
    f32 temp_f3;
    f32 var_f0;
    f32 var_f0_2;
    f32 var_f0_3;
    f32 var_f0_4;
    f32 var_f0_5;
    f32 var_f1;
    f32 var_f1_2;
    f32 var_f1_3;
    f32 var_f1_4;
    f32 var_f1_5;
    f32 var_f1_6;
    f32 var_f21;
    f32 var_f22;
    f32 var_f2;
    f32 var_f2_2;
    f32 var_f2_3;
    f32 var_f3;
    f32 var_f3_2;
    f32 var_f3_3;
    f32 var_f3_4;
    f32 var_f3_5;
    f32 var_f4;
    f32 var_f4_2;
    f32 var_f4_3;
    f32 var_f4_4;
    f32 var_f5;
    f32 var_f6;
    s64 var_a2_2;
    s16 *var_s4;
    s16 *var_s4_3;
    s16 *var_s4_4;
    s16 temp_a1_2;
    s16 temp_a2;
    s16 temp_s5;
    s16 temp_s5_2;
    s16 temp_s5_3;
    s16 temp_s5_4;
    s16 temp_s5_5;
    s16 temp_s5_6;
    s16 temp_v0_2;
    s16 temp_v0_3;
    s16 temp_v0_8;
    s16 temp_v1_2;
    s16 temp_v1_4;
    s16 var_s5;
    s16 var_v0;
    s32 temp_a1;
    s32 temp_a2_3;
    s32 temp_cond;
    s32 temp_cond_2;
    s32 temp_cond_3;
    s32 temp_cond_4;
    s32 temp_cond_5;
    s32 temp_cond_6;
    s32 temp_lo;
    s32 temp_lo_2;
    s32 temp_v0;
    s32 temp_v0_4;
    s32 temp_v0_5;
    s32 temp_v0_6;
    s32 temp_v0_7;
    s32 temp_v0_9;
    s32 temp_v1;
    s32 temp_v1_3;
    s32 temp_v1_5;
    s32 var_a0;
    s32 var_a1;
    s32 var_a3;
    s32 var_fp;
    s32 var_fp_2;
    s32 var_s2;
    s32 var_s2_2;
    s32 var_s2_3;
    s32 var_s2_4;
    s32 var_s3;
    s32 var_s3_2;
    s32 var_s3_3;
    s32 var_s3_4;
    s32 var_s3_5;
    s32 var_v0_2;
    s32 var_v1;
    s64 temp_a2_2;
    s64 temp_a3;
    void **var_a2;
    void *temp_a0;
    void *temp_s0;
    void *temp_s0_10;
    void *temp_s0_2;
    void *temp_s0_3;
    void *temp_s0_4;
    void *temp_s0_5;
    void *temp_s0_6;
    void *temp_s0_7;
    void *temp_s0_8;
    void *temp_s0_9;
    void *temp_s2;
    void *temp_s2_2;
    void *temp_s2_3;
    void *temp_s2_4;
    void *temp_s4;
    void *temp_v0_10;
    void *var_a0_2;
    void *var_a0_3;
    void *var_a1_2;
    void *var_s0;
    void *var_s0_2;
    void *var_s0_3;
    void *var_s0_4;
    void *var_s0_5;
    void *var_s0_6;
    void *var_s0_7;
    void *var_s1;
    void *var_s2_5;
    void *var_s4_2;
    void *var_s6;
    void *var_s7;
    void *var_v0_3;
    var_f21 = saved_reg_f21;
    var_f22 = saved_reg_f22;
    sp70 = arg0;
    sp78 = njVertexBuffer;
    *((s32 *) (((s8 *) sp70) + 0)) = (s32) njCnkDiffuseColor[0];
    *((s32 *) (((s8 *) sp70) + 8)) = (s32) njCnkSpecularColor[0];
    *((s32 *) (((s8 *) sp70) + 4)) = (s32) njCnkAmbientColor[0];
    *((s32 *) (((s8 *) sp70) + 0x10)) = (s32) thPacketTexId[0];
    *((s32 *) (((s8 *) sp70) + 0x1C)) = (s32) ((njBlendSrcMode * 0x10) | njBlendDstMode);
    sp80 = arg1 & 0x2FFF;
    var_s4 = arg2;
    var_a2 = (void **) 4;
    sp7C = arg1 >> 0xE;
    sp74 = arg3;
    *((u8 *) (((s8 *) sp70) + 0x16)) = (u8) njTexClamp;
    *((u8 *) (((s8 *) sp70) + 0x17)) = (u8) njTexFlip;
    temp_v1 = *((s32 *) (((s8 *) (sp78 + ((*((s16 *) (((s8 *) var_s4) + 2))) << 6))) + 0x3C));
    *((s32 *) (((s8 *) sp70) + 0x28)) = 4;
    *((s32 *) (((s8 *) sp70) + 0x20)) = temp_v1;
    if ((temp_v1 == 6) || ((var_a1 = 0x30, temp_v1 == 0x26))) {
        var_a1 = 0x20;
    }
    sp84 = sp80 * 0x10;
    if (fparg0 != 1.0f) {
        var_a2 = (void **) 0xBC0000;
        var_a3 = sp80;
        if (!((*((s32 *) (((s8 *) thCurrentModelCache[0]) + 0xC))) & 0x100)) {
            var_a3 = (s32) sp70;
            if ((*((s32 *) (((s8 *) var_a3) + 0x20))) != 0xC) {
                var_a3 = sp80;
                goto block_25;
            }
            var_s2 = 0;
            if (sp80 != 0) {
                sp94 = sp7C * 2;
                do {
                    temp_s5 = *var_s4;
                    var_s4_2 = var_s4 + 2;
                    var_a0 = 0;
                    temp_s5_2 = (temp_s5 <= (-1)) ? (-temp_s5) : (temp_s5);
                    var_s3 = 0;
                    sp84 += temp_s5_2 * var_a1;
                    if (temp_s5_2 > 0) {
                        var_fp = var_s2 + 1;
                        do {
                            temp_s4 = var_s4_2 + 2;
                            temp_f1 = (f32) (*((s16 *) (((s8 *) var_s4_2) + 2)));
                            temp_v1_2 = *((s16 *) (((s8 *) temp_s4) + 2));
                            var_s4_2 = (temp_s4 + 2) + 2;
                            temp_f1_2 = temp_f1 * fparg0;
                            temp_f0 = ((f32) temp_v1_2) * fparg0;
                            if (((((temp_f1_2 >= 5.12f) || (temp_f0 >= 5.12f)) || (temp_f1_2 <= (-5.12f))) || (temp_f0 <= (-5.12f))) && (var_a0 == 0)) {
                                var_a0 = 1;
                                if ((var_s3 >= 2) && (temp_s5_2 >= 5)) {
                                    sp84 += var_a1 * 2;
                                    var_a0 = 1;
                                }
                            }
                            var_s3 += 1;
                        }
                        while (var_s3 < temp_s5_2);
                    } else {
                        var_fp = var_s2 + 1;
                    }
                    var_s2 = var_fp;
                    var_a2 = (void **) sp80;
                    var_s4 = var_s4_2 + sp94;
                }
                while (var_s2 < ((s32) var_a2));
            }
        } else {
            block_25:
            var_s2_2 = 0;
            if (var_a3 != 0) {
                do {
                    temp_s5_3 = *var_s4;
                    var_a2 = (void **) sp7C;
                    temp_s5_4 = (temp_s5_3 <= (-1)) ? (-temp_s5_3) : (temp_s5_3);
                    var_s2_2 += 1;
                    temp_lo = sp84 + (temp_s5_4 * var_a1);
                    var_s4 = (var_s4 + 2) + (((s32) ((void **) ((temp_s5_4 * 3) + ((u8 *) var_a2)))) * 2);
                    sp84 = temp_lo;
                }
                while (var_s2_2 < sp80);
            }
        }
    } else {
        var_a3 = sp80;
        var_s2_3 = 0;
        if (var_a3 != 0) {
            do {
                temp_s5_5 = *var_s4;
                temp_s5_6 = (temp_s5_5 <= (-1)) ? (-temp_s5_5) : (temp_s5_5);
                var_s2_3 += 1;
                temp_lo_2 = sp84 + (temp_s5_6 * var_a1);
                var_s4 = (var_s4 + 2) + ((temp_s5_6 + sp7C) * 2);
                sp84 = temp_lo_2;
            }
            while (var_s2_3 < sp80);
        }
    }
    var_s4_3 = arg2;
    var_s2_4 = 0;
    temp_v0 = vtxpool_list(sp84, var_a1, var_a2, var_a3);
    *((s32 *) (((s8 *) sp70) + 0x24)) = temp_v0;
    var_s7 = *((temp_v0 * 0x10) + (&sysHeapNodes));
    *((s32 *) (((s8 *) sp70) + 0xC)) = sp80;
    sp88 = var_s7;
    if (sp80 != 0) {
        sp90 = sp80 - 1;
        sp94 = sp7C * 2;
        do {
            var_s5 = *((s16 *) (((s8 *) var_s4_3) + 0));
            var_s4_4 = var_s4_3 + 2;
            if (var_s5 < 0) {
                var_s5 = -var_s5;
                *((s32 *) (((s8 *) var_s7) + 4)) = 2;
            } else {
                *((s32 *) (((s8 *) var_s7) + 4)) = 0;
            }
            if (var_s2_4 == sp90) {
                *((s32 *) (((s8 *) var_s7) + 4)) = (s32) ((*((s32 *) (((s8 *) var_s7) + 4))) | 1);
            }
            *((s32 *) (((s8 *) var_s7) + 0)) = (s32) var_s5;
            *((s32 *) (((s8 *) var_s7) + 8)) = 0x56545848;
            temp_a1 = *((s32 *) (((s8 *) sp70) + 0x20));
            var_s1 = var_s7 + 0x10;
            switch (temp_a1) {
                case 12:
                    sp8C = 0;
                    var_s6 = var_s1;
                    var_s3_2 = 0;
                    if (var_s5 > 0) {
                    var_fp_2 = var_s2_4 + 1;
                    var_v0 = *((s16 *) (((s8 *) var_s4_3) + 2));
                    loop_44:
                    var_s4_4 += 2;
                    temp_s2 = sp78 + (var_v0 << 6);
                    *((f32 *) (((s8 *) var_s1) + 0)) = (f32) (*((f32 *) (((s8 *) temp_s2) + 0)));
                    *((f32 *) (((s8 *) var_s1) + 4)) = (f32) (*((f32 *) (((s8 *) temp_s2) + 4)));
                    *((f32 *) (((s8 *) var_s1) + 8)) = (f32) (*((f32 *) (((s8 *) temp_s2) + 8)));
                    *((f32 *) (((s8 *) var_s1) + 0x10)) = (f32) (*((f32 *) (((s8 *) temp_s2) + 0xC)));
                    *((f32 *) (((s8 *) var_s1) + 0x14)) = (f32) (*((f32 *) (((s8 *) temp_s2) + 0x10)));
                    *((f32 *) (((s8 *) var_s1) + 0x18)) = (f32) (*((f32 *) (((s8 *) temp_s2) + 0x14)));
                    *((f32 *) (((s8 *) var_s1) + 0x20)) = (f32) (*((f32 *) (((s8 *) temp_s2) + 0x24)));
                    *((f32 *) (((s8 *) var_s1) + 0x24)) = (f32) (*((f32 *) (((s8 *) temp_s2) + 0x28)));
                    *((f32 *) (((s8 *) var_s1) + 0x28)) = (f32) (*((f32 *) (((s8 *) temp_s2) + 0x2C)));
                    *((f32 *) (((s8 *) var_s1) + 0x2C)) = (f32) (*((f32 *) (((s8 *) temp_s2) + 0x20)));
                    if ((*((s32 *) (((s8 *) thCurrentModelCache[0]) + 0xC))) & 0x100) {
                        var_s3_2 += 1;
                        if (fparg0 != 1.0f) {
                            var_s2_5 = var_s1 + 0x30;
                            *((f32 *) (((s8 *) var_s1) + 0xC)) = (f32) (((f32) (*((s16 *) (((s8 *) var_s4_4) + 0)))) * fparg0);
                            temp_v0_2 = *((s16 *) (((s8 *) var_s4_4) + 2));
                            var_s4_4 = (var_s4_4 + 2) + 2;
                            *((f32 *) (((s8 *) var_s1) + 0x1C)) = (f32) (((f32) temp_v0_2) * fparg0);
                        } else {
                            goto block_143;
                        }
                    } else
                        if (fparg0 != 1.0f) {
                        var_a2_2 = 0;
                        temp_f2 = ((f32) (*((s16 *) (((s8 *) var_s4_4) + 0)))) * fparg0;
                        *((f32 *) (((s8 *) var_s1) + 0xC)) = temp_f2;
                        temp_v0_3 = *((s16 *) (((s8 *) var_s4_4) + 2));
                        var_s4_4 = (var_s4_4 + 2) + 2;
                        temp_f0_2 = ((f32) temp_v0_3) * fparg0;
                        *((f32 *) (((s8 *) var_s1) + 0x1C)) = temp_f0_2;
                        if (!(temp_f2 >= 5.12f)) {
                            if ((!(temp_f0_2 >= 5.12f)) && (!(temp_f2 <= (-5.12f)))) {
                                if (temp_f0_2 <= (-5.12f)) {
                                    goto block_52;
                                }
                                temp_v0_4 = ((u32) var_s6) < ((u32) var_s1);
                                if (sp8C != 0) {
                                    var_s0 = var_s1;
                                    if (temp_v0_4 != 0) {
                                        var_s3_2 += 1;
                                        var_s2_5 = var_s0 + 0x30;
                                        loop_134:
                                        temp_v0_5 = njCnkWrapTexCoord((u32) var_s0);
                                        var_s0 -= 0x30;
                                        if (((u32) var_s6) < ((u32) var_s0)) {
                                            if (temp_v0_5 == 0) {
                                            } else {
                                                goto loop_134;
                                            }
                                        }
                                    } else {
                                        goto block_142;
                                    }
                                } else {
                                    var_s0_2 = var_s1;
                                    if (temp_v0_4 != 0) {
                                        var_s3_2 += 1;
                                        var_s2_5 = var_s0_2 + 0x30;
                                        loop_139:
                                        temp_v0_6 = njCnkWrapTexCoord((u32) var_s0_2);
                                        var_s0_2 -= 0x30;
                                        if (((u32) var_s6) < ((u32) var_s0_2)) {
                                            if (temp_v0_6 == 0) {
                                            } else {
                                                goto loop_139;
                                            }
                                        }
                                    } else {
                                        goto block_142;
                                    }
                                }
                            } else {
                                goto block_53;
                            }
                        } else {
                            block_52:
                            block_53:
                            if (sp8C != 0) {
                                var_f4 = *((f32 *) (((s8 *) var_s1) + 0xC));
                                var_f0 = var_f4;
                                if (var_f4 >= 5.12f) {
                                    var_f3 = *((f32 *) (((s8 *) var_s1) + 0x1C));
                                    var_s3_2 += 1;
                                    var_v0_2 = ((u32) var_s6) < ((u32) var_s1);
                                    var_s2_5 = var_s1 + 0x30;
                                    do {
                                        temp_f1_3 = var_f0 - 5.12f;
                                        *((f32 *) (((s8 *) var_s1) + 0xC)) = temp_f1_3;
                                        var_f0 = temp_f1_3;
                                    }
                                    while (temp_f1_3 >= 5.12f);
                                    var_f4 = temp_f1_3;
                                } else {
                                    var_f3 = *((f32 *) (((s8 *) var_s1) + 0x1C));
                                    var_s3_2 += 1;
                                    var_v0_2 = ((u32) var_s6) < ((u32) var_s1);
                                    var_s2_5 = var_s1 + 0x30;
                                }
                                var_f1 = var_f3;
                                if (var_f3 >= 5.12f) {
                                    do {
                                        temp_f0_3 = var_f1 - 5.12f;
                                        *((f32 *) (((s8 *) var_s1) + 0x1C)) = temp_f0_3;
                                        var_f1 = temp_f0_3;
                                    }
                                    while (temp_f0_3 >= 5.12f);
                                    var_f3 = temp_f0_3;
                                }
                                var_f1_2 = var_f4;
                                if (var_f1_2 <= (-5.12f)) {
                                    do {
                                        temp_f0_4 = var_f1_2 - (-5.12f);
                                        temp_cond = temp_f0_4 <= (-5.12f);
                                        var_f1_2 = temp_f0_4;
                                    }
                                    while (temp_cond);
                                    *((f32 *) (((s8 *) var_s1) + 0xC)) = temp_f0_4;
                                }
                                var_f1_3 = var_f3;
                                if (var_f1_3 <= (-5.12f)) {
                                    do {
                                        temp_f0_5 = var_f1_3 - (-5.12f);
                                        temp_cond_2 = temp_f0_5 <= (-5.12f);
                                        var_f1_3 = temp_f0_5;
                                    }
                                    while (temp_cond_2);
                                    *((f32 *) (((s8 *) var_s1) + 0x1C)) = temp_f0_5;
                                }
                            } else {
                                if (var_s3_2 < 2) {
                                    var_f4_2 = *((f32 *) (((s8 *) var_s1) + 0xC));
                                    goto block_86;
                                }
                                if (var_s5 < 5) {
                                    var_f4_2 = *((f32 *) (((s8 *) var_s1) + 0xC));
                                    block_86:
                                    var_f0_2 = var_f4_2;
                                    if (var_f4_2 >= 5.12f) {
                                        var_f3_2 = *((f32 *) (((s8 *) var_s1) + 0x1C));
                                        var_s3_2 += 1;
                                        var_v0_2 = ((u32) var_s6) < ((u32) var_s1);
                                        var_s2_5 = var_s1 + 0x30;
                                        do {
                                            temp_f1_4 = var_f0_2 - 5.12f;
                                            *((f32 *) (((s8 *) var_s1) + 0xC)) = temp_f1_4;
                                            var_f0_2 = temp_f1_4;
                                        }
                                        while (temp_f1_4 >= 5.12f);
                                        var_f4_2 = temp_f1_4;
                                    } else {
                                        var_f3_2 = *((f32 *) (((s8 *) var_s1) + 0x1C));
                                        var_s3_2 += 1;
                                        var_v0_2 = ((u32) var_s6) < ((u32) var_s1);
                                        var_s2_5 = var_s1 + 0x30;
                                    }
                                    var_f1_4 = var_f3_2;
                                    if (var_f3_2 >= 5.12f) {
                                        do {
                                            temp_f0_6 = var_f1_4 - 5.12f;
                                            *((f32 *) (((s8 *) var_s1) + 0x1C)) = temp_f0_6;
                                            var_f1_4 = temp_f0_6;
                                        }
                                        while (temp_f0_6 >= 5.12f);
                                        var_f3_2 = temp_f0_6;
                                    }
                                    var_f1_5 = var_f4_2;
                                    if (var_f1_5 <= (-5.12f)) {
                                        do {
                                            temp_f0_7 = var_f1_5 - (-5.12f);
                                            temp_cond_3 = temp_f0_7 <= (-5.12f);
                                            var_f1_5 = temp_f0_7;
                                        }
                                        while (temp_cond_3);
                                        *((f32 *) (((s8 *) var_s1) + 0xC)) = temp_f0_7;
                                    }
                                    var_f1_6 = var_f3_2;
                                    if (var_f1_6 <= (-5.12f)) {
                                        do {
                                            temp_f0_8 = var_f1_6 - (-5.12f);
                                            temp_cond_4 = temp_f0_8 <= (-5.12f);
                                            var_f1_6 = temp_f0_8;
                                        }
                                        while (temp_cond_4);
                                        *((f32 *) (((s8 *) var_s1) + 0x1C)) = temp_f0_8;
                                    }
                                } else {
                                    var_a2_2 = 1;
                                    var_a1_2 = var_s1;
                                    *((s32 *) (((s8 *) var_s7) + 0)) = (s32) ((*((s32 *) (((s8 *) var_s7) + 0))) + 2);
                                    *((s64 *) (((s8 *) var_s1) + 0x60)) = (s64) (*((f32 *) (((s8 *) var_s1) + 0)));
                                    *((s64 *) (((s8 *) var_s1) + 0x68)) = (s64) (*((f32 *) (((s8 *) var_s1) + 8)));
                                    *((s64 *) (((s8 *) var_s1) + 0x70)) = (s64) (*((f32 *) (((s8 *) var_s1) + 0x10)));
                                    *((s64 *) (((s8 *) var_s1) + 0x78)) = (s64) (*((f32 *) (((s8 *) var_s1) + 0x18)));
                                    *((s64 *) (((s8 *) var_s1) + 0x80)) = (s64) (*((f32 *) (((s8 *) var_s1) + 0x20)));
                                    *((s64 *) (((s8 *) var_s1) + 0x88)) = (s64) (*((f32 *) (((s8 *) var_s1) + 0x28)));
                                    var_a0_2 = var_s1 - 0x60;
                                    if (((s32) var_s1) & 7) {
                                        var_s3_2 += 1;
                                        var_v0_3 = var_s1 + 0x60;
                                        do {
                                            *((s64 *) (((s8 *) var_a1_2) + 0)) = (s64) (*((s64 *) (((s8 *) var_a0_2) + 0)));
                                            *((s64 *) (((s8 *) var_a1_2) + 8)) = (s64) (*((s64 *) (((s8 *) var_a0_2) + 8)));
                                            *((s64 *) (((s8 *) var_a1_2) + 0x10)) = (s64) (*((s64 *) (((s8 *) var_a0_2) + 0x10)));
                                            *((s64 *) (((s8 *) var_a1_2) + 0x18)) = (s64) (*((s64 *) (((s8 *) var_a0_2) + 0x18)));
                                            var_a0_2 += 0x20;
                                            var_a1_2 += 0x20;
                                        }
                                        while (var_a0_2 != var_s1);
                                    } else {
                                        var_s3_2 += 1;
                                        var_v0_3 = var_s1 + 0x60;
                                        do {
                                            *((s64 *) (((s8 *) var_a1_2) + 0)) = (s64) (*((s64 *) (((s8 *) var_a0_2) + 0)));
                                            *((s64 *) (((s8 *) var_a1_2) + 8)) = (s64) (*((s64 *) (((s8 *) var_a0_2) + 8)));
                                            *((s64 *) (((s8 *) var_a1_2) + 0x10)) = (s64) (*((s64 *) (((s8 *) var_a0_2) + 0x10)));
                                            *((s64 *) (((s8 *) var_a1_2) + 0x18)) = (s64) (*((s64 *) (((s8 *) var_a0_2) + 0x18)));
                                            var_a0_2 += 0x20;
                                            var_a1_2 += 0x20;
                                        }
                                        while (var_a0_2 != var_s1);
                                    }
                                    var_f6 = *((f32 *) (((s8 *) var_s1) + 0x6C));
                                    var_s6 = var_s1;
                                    var_f2 = var_f6;
                                    if (var_f6 >= 5.12f) {
                                        var_f5 = *((f32 *) (((s8 *) var_s1) + 0x7C));
                                        do {
                                            temp_f3 = var_f2 - 5.12f;
                                            *((f32 *) (((s8 *) var_s1) + 0x6C)) = temp_f3;
                                            var_f2 = temp_f3;
                                            *((f32 *) (((s8 *) var_s1) + 0xC)) = (f32) ((*((f32 *) (((s8 *) var_s1) + 0xC))) - 5.12f);
                                            *((f32 *) (((s8 *) var_s1) + 0x3C)) = (f32) ((*((f32 *) (((s8 *) var_s1) + 0x3C))) - 5.12f);
                                        }
                                        while (temp_f3 >= 5.12f);
                                        var_f6 = temp_f3;
                                    } else {
                                        var_f5 = *((f32 *) (((s8 *) var_s1) + 0x7C));
                                    }
                                    var_f3_3 = var_f5;
                                    if (var_f5 >= 5.12f) {
                                        do {
                                            temp_f2_2 = var_f3_3 - 5.12f;
                                            *((f32 *) (((s8 *) var_s1) + 0x7C)) = temp_f2_2;
                                            var_f3_3 = temp_f2_2;
                                            *((f32 *) (((s8 *) var_s1) + 0x1C)) = (f32) ((*((f32 *) (((s8 *) var_s1) + 0x1C))) - 5.12f);
                                            *((f32 *) (((s8 *) var_s1) + 0x4C)) = (f32) ((*((f32 *) (((s8 *) var_s1) + 0x4C))) - 5.12f);
                                        }
                                        while (temp_f2_2 >= 5.12f);
                                        var_f5 = temp_f2_2;
                                    }
                                    var_f2_2 = var_f6;
                                    if (var_f2_2 <= (-5.12f)) {
                                        var_f4_3 = *((f32 *) (((s8 *) var_s1) + 0xC));
                                        var_f3_4 = *((f32 *) (((s8 *) var_s1) + 0x3C));
                                        do {
                                            temp_f0_9 = var_f2_2 - (-5.12f);
                                            var_f4_3 -= -5.12f;
                                            var_f3_4 -= -5.12f;
                                            temp_cond_5 = temp_f0_9 <= (-5.12f);
                                            var_f2_2 = temp_f0_9;
                                        }
                                        while (temp_cond_5);
                                        *((f32 *) (((s8 *) var_s1) + 0x6C)) = temp_f0_9;
                                        *((f32 *) (((s8 *) var_s1) + 0x3C)) = var_f3_4;
                                        *((f32 *) (((s8 *) var_s1) + 0xC)) = var_f4_3;
                                    }
                                    var_f2_3 = var_f5;
                                    if (var_f2_3 <= (-5.12f)) {
                                        var_f3_5 = *((f32 *) (((s8 *) var_s1) + 0x1C));
                                        var_f4_4 = *((f32 *) (((s8 *) var_s1) + 0x4C));
                                        do {
                                            temp_f0_10 = var_f2_3 - (-5.12f);
                                            var_f3_5 -= -5.12f;
                                            var_f4_4 -= -5.12f;
                                            temp_cond_6 = temp_f0_10 <= (-5.12f);
                                            var_f2_3 = temp_f0_10;
                                        }
                                        while (temp_cond_6);
                                        *((f32 *) (((s8 *) var_s1) + 0x1C)) = var_f3_5;
                                        *((f32 *) (((s8 *) var_s1) + 0x7C)) = temp_f0_10;
                                        *((f32 *) (((s8 *) var_s1) + 0x4C)) = var_f4_4;
                                    }
                                    var_s1 = var_v0_3;
                                    var_v0_2 = ((u32) var_s6) < ((u32) var_s1);
                                    var_s2_5 = var_s1 + 0x30;
                                }
                                sp8C = 1;
                            }
                            var_s0_3 = var_s1;
                            if (var_v0_2 != 0) {
                                var_a0_3 = var_s0_3;
                                loop_124:
                                spA0 = var_a2_2;
                                var_s0_3 -= 0x30;
                                temp_v1_3 = njCnkWrapTexCoord((u32) var_a0_3);
                                if (((u32) var_s6) < ((u32) var_s0_3)) {
                                    var_a0_3 = var_s0_3;
                                    if (temp_v1_3 != 0) {
                                        goto loop_124;
                                    }
                                }
                                var_s0_4 = var_s1 - 0x30;
                                if ((var_a2_2 != 0) && (((u32) var_s6) < ((u32) var_s0_4))) {
                                    loop_128:
                                    temp_v0_7 = njCnkWrapTexCoord((u32) var_s0_4);
                                    var_s0_4 -= 0x30;
                                    if (((u32) var_s6) < ((u32) var_s0_4)) {
                                        if (temp_v0_7 == 0) {
                                        } else {
                                            goto loop_128;
                                        }
                                    }
                                }
                            }
                        }
                    } else {
                        block_142:
                        var_s3_2 += 1;
                        block_143:
                        var_s2_5 = var_s1 + 0x30;
                    }
                    var_s1 = var_s2_5;
                    if (var_s3_2 < var_s5) {
                        var_v0 = *var_s4_4;
                        goto loop_44;
                    }
                } else {
                    block_190:
                    var_fp_2 = var_s2_4 + 1;
                }
                    break;
                case 10:
                    scePrintf(STR_003FD670, temp_a1);
                    if (sp74 != 0) {
                    var_s3_3 = 0;
                    if (var_s5 > 0) {
                        var_fp_2 = var_s2_4 + 1;
                        do {
                            temp_a2 = *var_s4_4;
                            var_s4_4 += 2;
                            temp_s2_2 = sp78 + (temp_a2 << 6);
                            if (njCnkShapeGetVertex(&sp10, 0, temp_a2, sp78) != 0) {
                                *((f32 *) (((s8 *) var_s1) + 0)) = sp10;
                                *((f32 *) (((s8 *) var_s1) + 4)) = sp14;
                                var_f0_3 = sp18;
                            } else {
                                *((f32 *) (((s8 *) var_s1) + 0)) = (f32) (*((f32 *) (((s8 *) temp_s2_2) + 0)));
                                *((f32 *) (((s8 *) var_s1) + 4)) = (f32) (*((f32 *) (((s8 *) temp_s2_2) + 4)));
                                var_f0_3 = *((f32 *) (((s8 *) temp_s2_2) + 8));
                            }
                            *((f32 *) (((s8 *) var_s1) + 8)) = var_f0_3;
                            var_s3_3 += 1;
                            var_s1 += 0x30;
                        }
                        while (var_s3_3 < var_s5);
                    } else {
                        goto block_190;
                    }
                } else {
                    var_s3_4 = 0;
                    if (sp74 < var_s5) {
                        var_fp_2 = var_s2_4 + 1;
                        do {
                            temp_v0_8 = *var_s4_4;
                            var_s3_4 += 1;
                            var_s4_4 += 2;
                            temp_s2_3 = sp78 + (temp_v0_8 << 6);
                            *((f32 *) (((s8 *) var_s1) + 0)) = (f32) (*((f32 *) (((s8 *) temp_s2_3) + 0)));
                            *((f32 *) (((s8 *) var_s1) + 4)) = (f32) (*((f32 *) (((s8 *) temp_s2_3) + 4)));
                            *((f32 *) (((s8 *) var_s1) + 8)) = (f32) (*((f32 *) (((s8 *) temp_s2_3) + 8)));
                            var_s1 += 0x30;
                        }
                        while (var_s3_4 < var_s5);
                    } else {
                        goto block_190;
                    }
                }
                    break;
                case 6:
                case 38:
                    var_s0_5 = var_s1;
                    var_s3_5 = 0;
                    if (var_s5 > 0) {
                    var_fp_2 = var_s2_4 + 1;
                    do {
                        temp_a1_2 = *var_s4_4;
                        temp_v0_9 = temp_a1_2 << 6;
                        var_s4_4 += 2;
                        temp_s2_4 = sp78 + temp_v0_9;
                        if (fparg0 != 1.0f) {
                            temp_v1_4 = *((s16 *) (((s8 *) var_s4_4) + 2));
                            temp_f1_5 = (f32) (*((s16 *) (((s8 *) var_s4_4) + 0)));
                            var_s4_4 = (var_s4_4 + 2) + 2;
                            var_f22 = temp_f1_5 * fparg0;
                            var_f21 = ((f32) temp_v1_4) * fparg0;
                        }
                        if ((sp74 != 0) && (cnkMorphVertices != 0)) {
                            var_v1 = 0x18;
                            if (cnkMorphParts[0] == 0) {
                                var_v1 = 0xC;
                            }
                            temp_v1_5 = temp_a1_2 * var_v1;
                            ;
                            *((f32 *) (((s8 *) var_s0_5) + 4)) = (f32) (*((f32 *) (((s8 *) (temp_v1_5 + cnkMorphVertices)) + 4)));
                            var_s0_6 = (var_s0_5 + 4) + 4;
                            var_f0_4 = *((f32 *) (((s8 *) (temp_v1_5 + cnkMorphVertices)) + 8));
                            goto block_184;
                        }
                        if ((*((s32 *) (((s8 *) temp_s2_4) + 0x38))) == 1) {
                            temp_a0 = thCurrentModelCache[0];
                            *((s32 *) (((s8 *) temp_a0) + 0xC)) = (s32) ((*((s32 *) (((s8 *) temp_a0) + 0xC))) | 0x60);
                            if ((*((s32 *) (((s8 *) sp70) + 0x20))) != 0x26) {
                                goto block_183;
                            }
                            temp_v0_10 = var_s0_5 - 0x20;
                            if (var_s0_5 != var_s1) {
                                *((f32 *) (((s8 *) var_s0_5) + 0)) = (f32) (*((f32 *) (((s8 *) var_s0_5) + (-0x20))));
                                temp_s0 = var_s0_5 + 4;
                                *((f32 *) (((s8 *) var_s0_5) + 4)) = (f32) (*((f32 *) (((s8 *) temp_v0_10) + 4)));
                                temp_s0_2 = temp_s0 + 4;
                                *((f32 *) (((s8 *) temp_s0) + 4)) = (f32) (*((f32 *) (((s8 *) temp_v0_10) + 8)));
                                temp_s0_3 = temp_s0_2 + 4;
                                *((f32 *) (((s8 *) temp_s0_2) + 4)) = var_f22;
                                temp_s0_4 = temp_s0_3 + 4;
                                *((f32 *) (((s8 *) temp_s0_3) + 4)) = (f32) (*((f32 *) (((s8 *) temp_v0_10) + 0x10)));
                                *((f32 *) (((s8 *) temp_s0_4) + 4)) = (f32) (*((f32 *) (((s8 *) temp_v0_10) + 0x14)));
                                var_s0_7 = (temp_s0_4 + 4) + 4;
                                var_f0_5 = *((f32 *) (((s8 *) temp_v0_10) + 0x18));
                                goto block_185;
                            }
                            *((s32 *) (((s8 *) var_s7) + 0x10)) = 0;
                            var_s0_5 = var_s1 + 0x20;
                            *((s32 *) (((s8 *) var_s1) + 4)) = 0;
                            *((s32 *) (((s8 *) var_s1) + 8)) = 0;
                            *((f32 *) (((s8 *) var_s1) + 0xC)) = var_f22;
                            *((s32 *) (((s8 *) var_s1) + 0x10)) = 0;
                            *((s32 *) (((s8 *) var_s1) + 0x14)) = 0;
                            *((s32 *) (((s8 *) var_s1) + 0x18)) = 0;
                            *((f32 *) (((s8 *) var_s1) + 0x1C)) = var_f21;
                        } else {
                            if ((*((s32 *) (((s8 *) sp70) + 0x20))) != 6) {
                                block_183:
                                *((f32 *) (((s8 *) var_s0_5) + 0)) = *((f32 *) (((s8 *) temp_s2_4) + 0));
                                *((f32 *) (((s8 *) var_s0_5) + 4)) = (f32) (*((f32 *) (((s8 *) temp_s2_4) + 4)));
                                var_s0_6 = (var_s0_5 + 4) + 4;
                                var_f0_4 = (f32) (*((s64 *) (((s8 *) temp_s2_4) + 8)));
                                block_184:
                                *((f32 *) (((s8 *) var_s0_6) + 0)) = var_f0_4;
                                temp_s0_5 = var_s0_6 + 4;
                                *((f32 *) (((s8 *) var_s0_6) + 4)) = var_f22;
                                temp_s0_6 = temp_s0_5 + 4;
                                *((f32 *) (((s8 *) temp_s0_5) + 4)) = (f32) (*((f32 *) (((s8 *) temp_s2_4) + 0xC)));
                                *((f32 *) (((s8 *) temp_s0_6) + 4)) = (f32) (*((s64 *) (((s8 *) temp_s2_4) + 0x10)));
                                var_s0_7 = (temp_s0_6 + 4) + 4;
                                var_f0_5 = *((f32 *) (((s8 *) temp_s2_4) + 0x14));
                            } else {
                                sp30 = (s64) (*((f32 *) (((s8 *) temp_s2_4) + 0)));
                                sp38 = *((s64 *) (((s8 *) temp_s2_4) + 8));
                                sp40 = *((s64 *) (((s8 *) temp_s2_4) + 0x10));
                                sp48 = *((s64 *) (((s8 *) temp_s2_4) + 0x18));
                                temp_a2_2 = *((s64 *) (((s8 *) temp_s2_4) + 0x20));
                                temp_a3 = *((s64 *) (((s8 *) temp_s2_4) + 0x28));
                                sp50 = temp_a2_2;
                                sp58 = temp_a3;
                                sp60 = *((s64 *) (((s8 *) temp_s2_4) + 0x30));
                                sp68 = (s64) (*((s32 *) (((s8 *) temp_s2_4) + 0x38)));
                                thTransformVertexNormal(&sp30, 0, temp_a2_2, temp_a3);
                                *((f32 *) (((s8 *) var_s0_5) + 0)) = (f32) sp30;
                                temp_s0_7 = var_s0_5 + 4;
                                *((f32 *) (((s8 *) var_s0_5) + 4)) = unksp34;
                                temp_s0_8 = temp_s0_7 + 4;
                                *((f32 *) (((s8 *) temp_s0_7) + 4)) = (f32) sp38;
                                temp_s0_9 = temp_s0_8 + 4;
                                *((f32 *) (((s8 *) temp_s0_8) + 4)) = var_f22;
                                temp_s0_10 = temp_s0_9 + 4;
                                *((f32 *) (((s8 *) temp_s0_9) + 4)) = unksp3C;
                                *((f32 *) (((s8 *) temp_s0_10) + 4)) = (f32) sp40;
                                var_s0_7 = (temp_s0_10 + 4) + 4;
                                var_f0_5 = unksp44;
                            }
                            block_185:
                            *((f32 *) (((s8 *) var_s0_7) + 0)) = var_f0_5;
                            *((f32 *) (((s8 *) var_s0_7) + 4)) = var_f21;
                            var_s0_5 = (var_s0_7 + 4) + 4;
                        }
                        var_s3_5 += 1;
                    }
                    while (var_s3_5 < var_s5);
                    var_s1 = var_s0_5;
                } else {
                    var_fp_2 = var_s2_4 + 1;
                    var_s1 = var_s0_5;
                }
                    break;
                default:
                    var_fp_2 = var_s2_4 + 1;
                    scePrintf(STR_003FD688, temp_a1);
                    break;
            }
            var_s2_4 = var_fp_2;
            var_s7 = var_s1;
            var_s4_3 = var_s4_4 + sp94;
        }
        while (var_s2_4 < sp80);
    }
    temp_a2_3 = var_s7 - sp88;
    if (sp84 != temp_a2_3) {
        if (fparg0 == 1.0f) {
        }
        scePrintf(STR_003FD6B0, sp84, temp_a2_3, sp84 - temp_a2_3, sp74 != 0);
    }
}
