/* score 31261: a compiling draft from the disc's code, not yet worked on. */
#include "common.h"

extern s32 thPolygon3DSetVertex();

void *__th_get_poly3dpool_buffer(s32, void *, s32, u8 *);
s32 njCalcPoint(s32, void *, void *, void *);
s32 thPolygon3DSetVertex();
void *__th_drawentry_opaque();
void *__th_drawentry_trans();
void *entry_strip_header(s32);
s32 scePrintf(s32 *, void *, void *, s32);
extern void *njCurrentMatrix;
extern s32 njControl3DFlags;
extern s32 njConstantMaterialPacked;
extern s32 njBlendSrcMode;
extern s32 njBlendDstMode;
extern s32 njCnkBlendMode;
extern u8 njTexClamp;
extern u8 njTexFlip;

void thPolygon3DAdd(s32 arg0, void *arg1, s32 arg2, s32 arg3) {
    s32 sp0;
    s32 sp4;
    s32 sp8;
    s32 spC;
    s32 sp10;
    void *sp14;
    s32 sp18;
    void *sp1C;
    s64 sp20;
    f32 temp_f0;
    f32 temp_f6;
    s32 temp_a0;
    s32 temp_a1_3;
    s32 temp_t0;
    s32 temp_t1;
    s32 temp_v0_5;
    s32 temp_v1_2;
    s32 var_s7;
    s32 var_t0;
    s32 var_t0_2;
    s32 var_t0_3;
    s32 var_v0;
    s32 var_v1;
    s64 var_s3;
    u32 temp_a0_4;
    u32 temp_a1;
    u32 temp_v0;
    u32 temp_v0_3;
    u8 temp_v0_4;
    void *temp_a0_2;
    void *temp_a0_3;
    void *temp_a1_2;
    void *temp_a1_4;
    void *temp_a3;
    void *temp_fp;
    void *temp_s0;
    void *temp_s0_2;
    void *temp_s0_3;
    void *temp_s0_4;
    void *temp_s1;
    void *temp_s1_2;
    void *temp_s2;
    void *temp_s3;
    void *temp_s4;
    void *temp_v0_2;
    void *temp_v1;
    void *temp_v1_3;
    void *temp_v1_4;
    void *var_a0;
    void *var_a2;
    void *var_s0;
    void *var_s1;
    void *var_s1_2;
    void *var_s2;
    void *var_s2_2;
    void *var_s5;
    void *var_s6;
    void *var_v0_2;
    sp4 = 0;
    sp0 = arg3;
    sp8 = -0x3000;
    sp10 = arg2;
    sp18 = 0;
    sp14 = entry_strip_header(0);
    temp_t1 = sp4 & 7;
    temp_t0 = *((s32 *) (((s8 *) sp14) + 0x18));
    var_s3 = temp_t1 | 8;
    *((s32 *) (((s8 *) sp14) + 0x10)) = arg0;
    *((s32 *) (((s8 *) sp14) + 0x1C)) = (s32) ((njBlendSrcMode * 0x10) | njBlendDstMode);
    *((u8 *) (((s8 *) sp14) + 0x16)) = (u8) njTexClamp;
    *((s32 *) (((s8 *) sp14) + 0x18)) = (s32) (temp_t0 | 0x80);
    *((u8 *) (((s8 *) sp14) + 0x17)) = (u8) njTexFlip;
    if (arg0 != 0) {
        var_s3 = temp_t1 | 0x18;
        *((s32 *) (((s8 *) sp14) + 0x18)) = (s32) (temp_t0 | 0x82);
    }
    var_a2 = sp14;
    if (sp0 != 0) {
        var_s3 |= 0x40;
        *((s32 *) (((s8 *) var_a2) + 0x18)) = (s32) ((*((s32 *) (((s8 *) var_a2) + 0x18))) | 4);
    }
    if (sp8 == 3) {
        if (sp4 == 1) {
            sp10 = (sp10 * 4) + 2;
        }
    }
    var_s5 = arg1;
    var_s2 = (void *) 0;
    *((s32 *) (((s8 *) sp14) + 0x24)) = -1;
    var_s6 = var_s5;
    temp_s4 = var_s6;
    sp1C = var_s5;
    var_v1 = sp10;
    var_s7 = 0;
    if (var_v1 >= 0x47) {
        do {
            var_v1 -= 0x46;
            var_s2 += 0x46;
            var_a2 = sp18 + 1;
            sp18 = var_a2;
        }
        while (var_v1 >= 0x47);
    }
    if (var_v1 >= 3) {
        temp_s2 = var_s2 + ((((s32) sp18) * 2) + sp18);
        sp18 += 1;
        var_s2 = temp_s2 + var_v1;
    }
    spC = 0;
    temp_v1 = (((s32) sp18) * 2) + ((((s32) var_s2) * 2) + var_s2);
    *((void **) (((s8 *) sp14) + 0xC)) = temp_v1;
    var_s1 = __th_get_poly3dpool_buffer((s32) temp_v1, sp14, (s32) var_a2, &njTexClamp);
    *((void **) (((s8 *) sp14) + 0x30)) = var_s1;
    if (((s32) sp18) > 0) {
        sp20 = var_s3;
        loop_14:
        temp_s3 = (((s32) var_s2) < 0x46) ? (var_s2) : ((void *) 0x46);
        *((s32 *) (((s8 *) var_s1) + 0)) = 8;
        *((s32 *) (((s8 *) var_s1) + 4)) = 0x1A;
        *((f32 *) (((s8 *) var_s1) + 8)) = -1.0f;
        *((s32 *) (((s8 *) var_s1) + 0xC)) = 0;
        temp_s1 = var_s1 + 0x10;
        *((s64 *) (((s8 *) temp_s1) + 8)) = 0x412;
        *((s64 *) (((s8 *) var_s1) + 0x10)) = (s64) (((((s32) temp_s3) | 0x8000) | (0xC000 << 0x2E)) | ((sp20 << 0x2F) | (0x8000 << 0x1F)));
        temp_s1_2 = temp_s1 + 0x10;
        var_s0 = temp_s1_2;
        if (sp8 == 1) {
            var_t0_3 = 0;
            if (((s32) temp_s3) > 0) {
                var_s1_2 = var_s2 - temp_s3;
                do {
                    temp_a0_4 = *((u32 *) (((s8 *) var_s5) + 0x14));
                    *((f32 *) (((s8 *) var_s0) + 0)) = (f32) (*((f32 *) (((s8 *) var_s5) + 0)));
                    temp_a1 = *((u32 *) (((s8 *) var_s5) + 0x18));
                    *((f32 *) (((s8 *) var_s0) + 4)) = (f32) (*((f32 *) (((s8 *) var_s5) + 4)));
                    *((f32 *) (((s8 *) var_s0) + 8)) = (f32) (*((f32 *) (((s8 *) var_s5) + 8)));
                    *((f32 *) (((s8 *) var_s0) + 0xC)) = (f32) (*((f32 *) (((s8 *) var_s5) + 0xC)));
                    *((f32 *) (((s8 *) var_s0) + 0x1C)) = (f32) (*((f32 *) (((s8 *) var_s5) + 0x10)));
                    temp_f6 = (((f32) (((u32) (temp_a0_4 & 0xFF0000)) >> 0x10)) * 0.00392157f) + (((f32) (((u32) (temp_a1 & 0xFF0000)) >> 0x10)) * 0.00392157f);
                    *((f32 *) (((s8 *) var_s0) + 0x20)) = temp_f6;
                    *((f32 *) (((s8 *) var_s0) + 0x24)) = (f32) ((((f32) (((u32) (temp_a0_4 & 0xFF00)) >> 8)) * 0.00392157f) + (((f32) (((u32) (temp_a1 & 0xFF00)) >> 8)) * 0.00392157f));
                    *((f32 *) (((s8 *) var_s0) + 0x28)) = (f32) ((((f32) (temp_a0_4 & 0xFF)) * 0.00392157f) + (((f32) (temp_a1 & 0xFF)) * 0.00392157f));
                    *((f32 *) (((s8 *) var_s0) + 0x2C)) = (f32) ((((f32) (temp_a0_4 >> 0x19)) * 0.0078125f) + (((f32) (temp_a1 >> 0x19)) * 0.0078125f));
                    if (temp_f6 > 1.0f) {
                        *((f32 *) (((s8 *) var_s0) + 0x20)) = 1.0f;
                    }
                    if ((*((f32 *) (((s8 *) var_s0) + 0x24))) > 1.0f) {
                        *((f32 *) (((s8 *) var_s0) + 0x24)) = 1.0f;
                    }
                    if ((*((f32 *) (((s8 *) var_s0) + 0x28))) > 1.0f) {
                        *((f32 *) (((s8 *) var_s0) + 0x28)) = 1.0f;
                    }
                    if ((*((f32 *) (((s8 *) var_s0) + 0x2C))) > 1.0f) {
                        *((f32 *) (((s8 *) var_s0) + 0x2C)) = 1.0f;
                    }
                    var_t0_3 += 1;
                    var_s0 += 0x30;
                    var_s5 += 0x1C;
                }
                while (var_t0_3 < ((s32) temp_s3));
            } else {
                block_57:
                var_s1_2 = var_s2 - temp_s3;
            }
            block_58:
            var_s2 = var_s1_2;
        } else {
            if (sp8 >= 2) {
                switch (sp8) {
                    case 2:
                        var_t0 = 0;
                        if (((s32) temp_s3) > 0) {
                        var_s1_2 = var_s2 - temp_s3;
                        do {
                            var_t0 += 1;
                            temp_v0 = *((u32 *) (((s8 *) sp1C) + 0xC));
                            *((f32 *) (((s8 *) var_s0) + 0)) = (f32) (*((f32 *) (((s8 *) sp1C) + 0)));
                            *((f32 *) (((s8 *) var_s0) + 4)) = (f32) (*((f32 *) (((s8 *) sp1C) + 4)));
                            *((f32 *) (((s8 *) var_s0) + 8)) = (f32) (*((f32 *) (((s8 *) sp1C) + 8)));
                            *((f32 *) (((s8 *) var_s0) + 0x24)) = (f32) (((f32) (((u32) (temp_v0 & 0xFF00)) >> 8)) * 0.00392157f);
                            temp_f0 = ((f32) (*((u8 *) (((s8 *) sp1C) + 0xE)))) * 0.00392157f;
                            sp1C += 0x10;
                            *((f32 *) (((s8 *) var_s0) + 0x28)) = (f32) (((f32) (temp_v0 & 0xFF)) * 0.00392157f);
                            *((f32 *) (((s8 *) var_s0) + 0x2C)) = (f32) (((f32) (temp_v0 >> 0x19)) * 0.0078125f);
                            *((f32 *) (((s8 *) var_s0) + 0x20)) = temp_f0;
                            var_s0 += 0x30;
                        }
                        while (var_t0 < ((s32) temp_s3));
                    } else {
                        goto block_57;
                    }
                        goto block_58;
                    case 3:
                        temp_fp = var_s7 + temp_s3;
                        if (sp4 != 1) {
                        var_s1_2 = var_s2 - temp_s3;
                        if (var_s7 < ((s32) temp_fp)) {
                            do {
                                temp_v1_2 = var_s7 * 4;
                                temp_a0 = var_s7 * 0xC;
                                var_s7 += 1;
                                temp_v0_2 = temp_a0 + (*((s32 *) (((s8 *) temp_s4) + 0)));
                                temp_a0_2 = temp_v1_2 + (*((s32 *) (((s8 *) temp_s4) + 8)));
                                temp_v1_3 = temp_v1_2 + (*((s32 *) (((s8 *) temp_s4) + 4)));
                                *((f32 *) (((s8 *) var_s0) + 0)) = (f32) (*((f32 *) (((s8 *) temp_v0_2) + 0)));
                                *((f32 *) (((s8 *) var_s0) + 4)) = (f32) (*((f32 *) (((s8 *) temp_v0_2) + 4)));
                                *((f32 *) (((s8 *) var_s0) + 8)) = (f32) (*((f32 *) (((s8 *) temp_v0_2) + 8)));
                                *((f32 *) (((s8 *) var_s0) + 0xC)) = (f32) (((f32) (*((s16 *) (((s8 *) temp_a0_2) + 0)))) * 0.00392157f);
                                *((f32 *) (((s8 *) var_s0) + 0x1C)) = (f32) (((f32) (*((s16 *) (((s8 *) temp_a0_2) + 2)))) * 0.00392157f);
                                *((f32 *) (((s8 *) var_s0) + 0x20)) = (f32) (((f32) (*((u8 *) (((s8 *) temp_v1_3) + 2)))) * 0.00392157f);
                                *((f32 *) (((s8 *) var_s0) + 0x24)) = (f32) (((f32) (*((u8 *) (((s8 *) temp_v1_3) + 1)))) * 0.00392157f);
                                *((f32 *) (((s8 *) var_s0) + 0x28)) = (f32) (((f32) (*((u8 *) (((s8 *) temp_v1_3) + 0)))) * 0.00392157f);
                                *((f32 *) (((s8 *) var_s0) + 0x2C)) = (f32) (((f32) (((u8) (*((u8 *) (((s8 *) temp_v1_3) + 3)))) >> 1)) * 0.0078125f);
                                var_s0 += 0x30;
                            }
                            while (var_s7 < ((s32) temp_fp));
                        }
                        goto block_58;
                    }
                        var_v0 = var_s7 < ((s32) temp_fp);
                        if (var_s7 == 0) {
                        thPolygon3DSetVertex(temp_s1_2, temp_s4, 0, 0x1A);
                        var_s7 = 2;
                        thPolygon3DSetVertex(temp_s1_2 + 0x30, temp_s4, 1);
                        thPolygon3DSetVertex(temp_s1_2 + 0x60, temp_s4, 1);
                        var_s0 = temp_s1_2 + 0xC0;
                        thPolygon3DSetVertex(temp_s1_2 + 0x90, temp_s4, 2);
                        var_v0 = ((s32) temp_fp) > 2;
                    }
                        var_s1_2 = var_s2 - temp_s3;
                        if (var_v0 != 0) {
                        var_s2_2 = var_s2 - 1;
                        var_a0 = var_s0;
                        do {
                            temp_s0 = var_s0 + 0x30;
                            thPolygon3DSetVertex(var_a0, temp_s4, 0);
                            temp_s0_2 = temp_s0 + 0x30;
                            thPolygon3DSetVertex(temp_s0, temp_s4, var_s7);
                            temp_s0_3 = temp_s0_2 + 0x30;
                            thPolygon3DSetVertex(temp_s0_2, temp_s4, var_s7);
                            var_s7 += 1;
                            var_s0 = temp_s0_3 + 0x30;
                            thPolygon3DSetVertex(temp_s0_3, temp_s4, var_s7);
                            var_a0 = var_s0;
                        }
                        while (var_s7 < ((s32) temp_fp));
                    } else {
                        var_s2_2 = var_s2 - 1;
                    }
                        var_s2 = var_s1_2;
                        if (var_s7 == var_s2_2) {
                        temp_s0_4 = var_s0 + 0x30;
                        thPolygon3DSetVertex(var_s0, temp_s4, 0);
                        temp_a0_3 = temp_s0_4;
                        var_s0 = temp_s0_4 + 0x30;
                        thPolygon3DSetVertex(temp_a0_3, temp_s4, var_s7);
                        goto block_58;
                    }
                        break;
                }
            } else {
                var_s1_2 = var_s2 - temp_s3;
                if (sp8 != 0) {
                } else {
                    var_t0_2 = 0;
                    if (sp8 < ((s32) temp_s3)) {
                        var_s1_2 = var_s2 - temp_s3;
                        do {
                            var_t0_2 += 1;
                            temp_v0_3 = *((u32 *) (((s8 *) var_s6) + 0x14));
                            *((f32 *) (((s8 *) var_s0) + 0)) = (f32) (*((f32 *) (((s8 *) var_s6) + 0)));
                            *((f32 *) (((s8 *) var_s0) + 4)) = (f32) (*((f32 *) (((s8 *) var_s6) + 4)));
                            *((f32 *) (((s8 *) var_s0) + 8)) = (f32) (*((f32 *) (((s8 *) var_s6) + 8)));
                            *((f32 *) (((s8 *) var_s0) + 0xC)) = (f32) (*((f32 *) (((s8 *) var_s6) + 0xC)));
                            *((f32 *) (((s8 *) var_s0) + 0x1C)) = (f32) (*((f32 *) (((s8 *) var_s6) + 0x10)));
                            temp_v0_4 = *((u8 *) (((s8 *) var_s6) + 0x16));
                            *((f32 *) (((s8 *) var_s0) + 0x24)) = (f32) (((f32) (((u32) (temp_v0_3 & 0xFF00)) >> 8)) * 0.00392157f);
                            var_s6 += 0x18;
                            *((f32 *) (((s8 *) var_s0) + 0x28)) = (f32) (((f32) (temp_v0_3 & 0xFF)) * 0.00392157f);
                            *((f32 *) (((s8 *) var_s0) + 0x2C)) = (f32) (((f32) (temp_v0_3 >> 0x19)) * 0.0078125f);
                            *((f32 *) (((s8 *) var_s0) + 0x20)) = (f32) (((f32) temp_v0_4) * 0.00392157f);
                            var_s0 += 0x30;
                        }
                        while (var_t0_2 < ((s32) temp_s3));
                    } else {
                        goto block_57;
                    }
                }
                goto block_58;
            }
        }
        var_s1 = var_s0;
        if (((s32) var_s2) >= 4) {
            switch (sp8) {
                case 2:
                    sp1C -= 0x30;
                    break;
                case 1:
                    var_s5 -= 0x54;
                    break;
                case 0:
                    var_s6 -= 0x48;
                    break;
                case 3:
                    var_s7 -= 3;
                    break;
            }
            temp_v0_5 = spC + 1;
            spC = temp_v0_5;
            if (temp_v0_5 < ((s32) sp18)) {
                goto loop_14;
            }
        }
    }
    temp_a3 = *((void **) (((s8 *) sp14) + 0xC));
    temp_a1_2 = (*((void **) (((s8 *) sp14) + 0x30))) + (((s32) temp_a3) * 0x10);
    if (temp_a1_2 != var_s1) {
        scePrintf(STR_003FDB30, temp_a1_2, var_s1, (s32) temp_a3);
    }
    if (sp0 != 0) {
        var_v0_2 = __th_drawentry_trans();
    } else {
        var_v0_2 = __th_drawentry_opaque();
    }
    temp_a1_3 = *((s32 *) (((s8 *) var_v0_2) + 0));
    *((s32 *) (((s8 *) var_v0_2) + 0)) = (s32) (temp_a1_3 | 8);
    if (njControl3DFlags & 0x10) {
        *((s32 *) (((s8 *) var_v0_2) + 0)) = (s32) (temp_a1_3 | 0x18);
    }
    if (njControl3DFlags & 0x20) {
        *((s32 *) (((s8 *) var_v0_2) + 0)) = (s32) ((*((s32 *) (((s8 *) var_v0_2) + 0))) | 0x20);
    }
    if (njControl3DFlags & 0x8000) {
        *((s32 *) (((s8 *) var_v0_2) + 0)) = (s32) ((*((s32 *) (((s8 *) var_v0_2) + 0))) | 0x40);
        *((s32 *) (((s8 *) var_v0_2) + 0x4C)) = (s32) njCnkBlendMode;
    }
    *((void **) (((s8 *) var_v0_2) + 0x64)) = sp18;
    *((void **) (((s8 *) var_v0_2) + 0x68)) = sp14;
    *((s64 *) (((s8 *) var_v0_2) + 4)) = (s64) (*((s64 *) (((s8 *) njCurrentMatrix) + 0)));
    *((s64 *) (((s8 *) var_v0_2) + 0xC)) = (s64) (*((s64 *) (((s8 *) njCurrentMatrix) + 8)));
    *((s64 *) (((s8 *) var_v0_2) + 0x14)) = (s64) (*((s64 *) (((s8 *) njCurrentMatrix) + 0x10)));
    *((s64 *) (((s8 *) var_v0_2) + 0x1C)) = (s64) (*((s64 *) (((s8 *) njCurrentMatrix) + 0x18)));
    *((s64 *) (((s8 *) var_v0_2) + 0x24)) = (s64) (*((s64 *) (((s8 *) njCurrentMatrix) + 0x20)));
    *((s64 *) (((s8 *) var_v0_2) + 0x2C)) = (s64) (*((s64 *) (((s8 *) njCurrentMatrix) + 0x28)));
    *((s64 *) (((s8 *) var_v0_2) + 0x34)) = (s64) (*((s64 *) (((s8 *) njCurrentMatrix) + 0x30)));
    *((s64 *) (((s8 *) var_v0_2) + 0x3C)) = (s64) (*((s64 *) (((s8 *) njCurrentMatrix) + 0x38)));
    *((s32 *) (((s8 *) var_v0_2) + 0x44)) = (s32) (*((s32 *) 0x845C68));
    *((s32 *) (((s8 *) var_v0_2) + 0x50)) = 0x1A;
    *((s32 *) (((s8 *) var_v0_2) + 0x48)) = (s32) njConstantMaterialPacked;
    if (sp0 != 0) {
        temp_a1_4 = var_v0_2 + 0x58;
        temp_v1_4 = *((void **) 0x8459D0);
        *((f32 *) (((s8 *) var_v0_2) + 0x58)) = (f32) (*((f32 *) (((s8 *) temp_v1_4) + 0)));
        *((f32 *) (((s8 *) var_v0_2) + 0x5C)) = (f32) (*((f32 *) (((s8 *) temp_v1_4) + 4)));
        *((f32 *) (((s8 *) var_v0_2) + 0x60)) = (f32) (*((f32 *) (((s8 *) temp_v1_4) + 8)));
        njCalcPoint(0, temp_a1_4, temp_a1_4, var_v0_2);
    }
}
