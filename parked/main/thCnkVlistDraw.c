/* score 36705: a compiling draft from the disc's code, not yet worked on. */
#include "common.h"

s32 njCnkShapeGetVertex(void *, s64, s32, s64);
s32 thCnkVlistHasVertexNF();
s32 thTransformVertexNormal(f32 *, s32);
s32 scePrintf(s32 *, s16 *, s16 *, s32);
extern s32 njVertexBuffer;
extern s32 thVertexCount;
extern s32 thVlistVertexCount;
extern s32 D_002E7070;
extern s32 cnkMorphVertices;

s32 thCnkVlistDraw(s16 *arg0, s32 arg1, s32 arg2) {
    s32 sp18;
    s32 sp14;
    s32 sp8;
    s32 sp4;
    s32 sp0;
    u8 sp[0x400];
    f32 sp10;
    f32 sp20;
    f32 sp24;
    f32 sp28;
    f32 sp2C;
    f32 sp30;
    f32 sp34;
    s32 sp60;
    s32 sp64;
    s32 sp68;
    s32 sp6C;
    s16 *sp70;
    s32 sp74;
    s64 sp80;
    s64 sp90;
    s64 spA0;
    s64 spB0;
    f32 *temp_a0_3;
    f32 *temp_s1;
    f32 *var_s1;
    f32 *var_t0;
    f32 temp_f1;
    f32 temp_f20;
    f32 var_f1;
    f32 var_f1_2;
    s64 var_t3;
    s16 *temp_fp;
    s16 *temp_fp_2;
    s16 *temp_fp_3;
    s16 *temp_s0;
    s16 *temp_s0_10;
    s16 *temp_s0_11;
    s16 *temp_s0_12;
    s16 *temp_s0_13;
    s16 *temp_s0_14;
    s16 *temp_s0_15;
    s16 *temp_s0_16;
    s16 *temp_s0_17;
    s16 *temp_s0_18;
    s16 *temp_s0_19;
    s16 *temp_s0_20;
    s16 *temp_s0_21;
    s16 *temp_s0_22;
    s16 *temp_s0_23;
    s16 *temp_s0_24;
    s16 *temp_s0_25;
    s16 *temp_s0_26;
    s16 *temp_s0_27;
    s16 *temp_s0_28;
    s16 *temp_s0_29;
    s16 *temp_s0_2;
    s16 *temp_s0_30;
    s16 *temp_s0_3;
    s16 *temp_s0_4;
    s16 *temp_s0_5;
    s16 *temp_s0_6;
    s16 *temp_s0_7;
    s16 *temp_s0_8;
    s16 *temp_s0_9;
    s16 *var_fp;
    s16 *var_s0;
    s16 *var_s0_2;
    s16 temp_s7;
    s16 var_s2;
    s16 var_t1;
    s32 *var_a3;
    s32 temp_s2;
    s32 temp_s2_2;
    s32 temp_s6;
    s32 temp_v1;
    s32 temp_v1_2;
    s32 temp_v1_3;
    s32 var_s3;
    s32 var_s4;
    s32 var_s4_2;
    s32 var_s4_3;
    s32 var_s4_4;
    s32 var_s4_5;
    s32 var_s4_6;
    s32 var_s4_7;
    s32 var_s5;
    s32 var_v0;
    s32 var_v0_2;
    u16 temp_s3;
    u32 temp_a0;
    u32 temp_v0;
    u32 temp_v0_2;
    void *temp_a0_2;
    void *temp_v1_4;
    void *var_v1;
    sp64 = arg2;
    sp6C = njVertexBuffer;
    sp70 = arg0;
    sp60 = arg1;
    if (arg2 == 0) {
        var_v0 = thCnkVlistHasVertexNF();
    } else {
        var_v0 = 1;
    }
    sp68 = var_v0;
    var_s2 = *arg0;
    var_t3 = 0;
    var_fp = (s16 *) (((u8 *) arg0) + 2);
    if (var_s2 != 0xFF) {
        do {
            temp_s3 = (u16) (*((s16 *) (((s8 *) var_fp) + 0)));
            temp_fp = (s16 *) (((u8 *) var_fp) + 2);
            var_t1 = *((s16 *) (((s8 *) var_fp) + 2));
            temp_s7 = *((s16 *) (((s8 *) temp_fp) + 2));
            temp_fp_2 = ((s16 *) (((u8 *) temp_fp) + 2)) + 2;
            var_s0 = temp_fp_2;
            if (!(var_s2 & 0x8000)) {
                D_002E7070 = 0;
                thVlistVertexCount = 0;
            }
            temp_s2 = var_s2 & 0xFFFF7FFF;
            temp_s6 = var_t1 << 6;
            temp_v1 = temp_s2 & 0xFF;
            thVertexCount += temp_s7;
            sp74 = temp_v1;
            var_s1 = sp6C + temp_s6;
            if (temp_v1 != 0x29) {
                if (temp_v1 < 0x2A) {
                    if (temp_v1 != 0x22) {
                        var_s5 = temp_s2 & 0xFF00;
                        spB0 = var_t3;
                        var_s3 = temp_s3 * 4;
                        scePrintf(STR_003FD778, (s16 *) (((u8 *) temp_fp_2) - 8), sp70, sp74);
                    } else {
                        var_s4 = 0;
                        if (temp_s7 > 0) {
                            var_s5 = temp_s2 & 0xFF00;
                            var_s3 = temp_s3 * 4;
                            do {
                                temp_s0 = (s16 *) (((u8 *) var_s0) + 4);
                                *((s32 *) (((s8 *) var_s1) + 0x3C)) = 0xA;
                                *((f32 *) (((s8 *) var_s1) + 0)) = *((f32 *) (((s8 *) var_s0) + 0));
                                var_s4 += 1;
                                *((s32 *) (((s8 *) var_s1) + 0x38)) = 0;
                                *((f32 *) (((s8 *) var_s1) + 4)) = (f32) (*((f32 *) (((s8 *) var_s0) + 4)));
                                temp_f1 = *((f32 *) (((s8 *) temp_s0) + 4));
                                var_s0 = ((s16 *) (((u8 *) temp_s0) + 4)) + 4;
                                *((f32 *) (((s8 *) var_s1) + 8)) = temp_f1;
                                var_s1 += 0x10;
                            }
                            while (var_s4 < temp_s7);
                        } else {
                            goto block_63;
                        }
                    }
                } else {
                    switch (sp74) {
                        case 44:
                            var_s4_2 = 0;
                            if (temp_s7 > 0) {
                            var_s5 = temp_s2 & 0xFF00;
                            var_s3 = temp_s3 * 4;
                            do {
                                temp_a0 = *((u32 *) (((s8 *) var_s0) + 0x18));
                                temp_v0 = temp_a0 >> 0x10;
                                temp_v1_2 = temp_v0 & 0xFF;
                                if (temp_v1_2 >= 0) {
                                    var_f1 = (f32) temp_v1_2;
                                } else {
                                    var_f1 = 2.0f * ((f32) ((temp_v0 & 1) | (((u32) temp_v1_2) >> 1)));
                                }
                                temp_f20 = var_f1 * 0.00392157f;
                                temp_s1 = (sp6C + temp_s6) + ((temp_a0 & 0xFFFF) << 6);
                                *((s32 *) (((s8 *) temp_s1) + 0x38)) = 1;
                                *((s32 *) (((s8 *) temp_s1) + 0x3C)) = 6;
                                if (!((temp_s2 >> 8) & 3)) {
                                    temp_s0_2 = (s16 *) (((u8 *) var_s0) + 4);
                                    *((f32 *) (((s8 *) temp_s1) + 0)) = *((f32 *) (((s8 *) var_s0) + 0));
                                    sp68 = 1;
                                    temp_s0_3 = (s16 *) (((u8 *) temp_s0_2) + 4);
                                    *((f32 *) (((s8 *) temp_s1) + 4)) = (f32) (*((f32 *) (((s8 *) var_s0) + 4)));
                                    temp_s0_4 = (s16 *) (((u8 *) temp_s0_3) + 4);
                                    *((f32 *) (((s8 *) temp_s1) + 8)) = (f32) (*((f32 *) (((s8 *) temp_s0_2) + 4)));
                                    temp_s0_5 = (s16 *) (((u8 *) temp_s0_4) + 4);
                                    *((f32 *) (((s8 *) temp_s1) + 0xC)) = (f32) (*((f32 *) (((s8 *) temp_s0_3) + 4)));
                                    *((f32 *) (((s8 *) temp_s1) + 0x10)) = (f32) (*((f32 *) (((s8 *) temp_s0_4) + 4)));
                                    var_s0_2 = ((s16 *) (((u8 *) temp_s0_5) + 4)) + 4;
                                    *((f32 *) (((s8 *) temp_s1) + 0x14)) = (f32) (*((f32 *) (((s8 *) temp_s0_5) + 4)));
                                    spB0 = var_t3;
                                    var_t3 += thTransformVertexNormal(temp_s1, 0);
                                    *((f32 *) (((s8 *) temp_s1) + 0)) *= temp_f20;
                                    *((f32 *) (((s8 *) temp_s1) + 4)) = (f32) ((*((f32 *) (((s8 *) temp_s1) + 4))) * temp_f20);
                                    *((f32 *) (((s8 *) temp_s1) + 8)) = (f32) ((*((f32 *) (((s8 *) temp_s1) + 8))) * temp_f20);
                                } else {
                                    temp_s0_6 = (s16 *) (((u8 *) var_s0) + 4);
                                    sp68 = 1;
                                    temp_s0_7 = (s16 *) (((u8 *) temp_s0_6) + 4);
                                    sp20 = *((f32 *) (((s8 *) var_s0) + 0));
                                    sp24 = *((f32 *) (((s8 *) var_s0) + 4));
                                    temp_s0_8 = (s16 *) (((u8 *) temp_s0_7) + 4);
                                    sp28 = *((f32 *) (((s8 *) temp_s0_6) + 4));
                                    temp_s0_9 = (s16 *) (((u8 *) temp_s0_8) + 4);
                                    sp2C = *((f32 *) (((s8 *) temp_s0_7) + 4));
                                    sp30 = *((f32 *) (((s8 *) temp_s0_8) + 4));
                                    var_s0_2 = ((s16 *) (((u8 *) temp_s0_9) + 4)) + 4;
                                    sp34 = *((f32 *) (((s8 *) temp_s0_9) + 4));
                                    spB0 = var_t3;
                                    var_t3 = spB0 + thTransformVertexNormal(&sp20, 0);
                                    *((f32 *) (((s8 *) temp_s1) + 0)) += sp20 * temp_f20;
                                    *((f32 *) (((s8 *) temp_s1) + 4)) = (f32) ((*((f32 *) (((s8 *) temp_s1) + 4))) + (sp24 * temp_f20));
                                    *((f32 *) (((s8 *) temp_s1) + 8)) = (f32) ((*((f32 *) (((s8 *) temp_s1) + 8))) + (sp28 * temp_f20));
                                }
                                var_s4_2 += 1;
                                var_s0 = (s16 *) (((u8 *) var_s0_2) + 4);
                            }
                            while (var_s4_2 < temp_s7);
                        } else {
                            goto block_63;
                        }
                            break;
                        case 42:
                            var_s4_3 = 0;
                            if (temp_s7 > 0) {
                            var_s5 = temp_s2 & 0xFF00;
                            var_s3 = temp_s3 * 4;
                            do {
                                temp_s0_10 = (s16 *) (((u8 *) var_s0) + 4);
                                *((f32 *) (((s8 *) var_s1) + 0)) = *((f32 *) (((s8 *) var_s0) + 0));
                                var_s4_3 += 1;
                                temp_s0_11 = (s16 *) (((u8 *) temp_s0_10) + 4);
                                *((f32 *) (((s8 *) var_s1) + 4)) = (f32) (*((f32 *) (((s8 *) var_s0) + 4)));
                                temp_s0_12 = (s16 *) (((u8 *) temp_s0_11) + 4);
                                *((f32 *) (((s8 *) var_s1) + 8)) = (f32) (*((f32 *) (((s8 *) temp_s0_10) + 4)));
                                temp_s0_13 = (s16 *) (((u8 *) temp_s0_12) + 4);
                                *((f32 *) (((s8 *) var_s1) + 0xC)) = (f32) (*((f32 *) (((s8 *) temp_s0_11) + 4)));
                                temp_s0_14 = (s16 *) (((u8 *) temp_s0_13) + 4);
                                *((f32 *) (((s8 *) var_s1) + 0x10)) = (f32) (*((f32 *) (((s8 *) temp_s0_12) + 4)));
                                temp_v0_2 = *((u32 *) (((s8 *) temp_s0_14) + 4));
                                *((f32 *) (((s8 *) var_s1) + 0x14)) = (f32) (*((f32 *) (((s8 *) temp_s0_13) + 4)));
                                var_s0 = ((s16 *) (((u8 *) temp_s0_14) + 4)) + 4;
                                *((s32 *) (((s8 *) var_s1) + 0x3C)) = 0xC;
                                *((s32 *) (((s8 *) var_s1) + 0x38)) = 0;
                                *((f32 *) (((s8 *) var_s1) + 0x20)) = (f32) (((f32) (temp_v0_2 >> 0x19)) * 0.0078125f);
                                *((f32 *) (((s8 *) var_s1) + 0x24)) = (f32) (((f32) ((temp_v0_2 >> 0x10) & 0xFF)) * 0.00392157f);
                                *((f32 *) (((s8 *) var_s1) + 0x2C)) = (f32) (((f32) (temp_v0_2 & 0xFF)) * 0.00392157f);
                                *((f32 *) (((s8 *) var_s1) + 0x28)) = (f32) (((f32) (((u32) (temp_v0_2 & 0xFF00)) >> 8)) * 0.00392157f);
                                var_s1 += 0x10;
                            }
                            while (var_s4_3 < temp_s7);
                        } else {
                            goto block_63;
                        }
                            break;
                    }
                }
            } else
                if ((*((s32 *) 0x8459C8)) != 0x12) {
                if (sp64 == 0) {
                    temp_a0_2 = *((void **) 0xBB8AFC);
                    *((s32 *) (((s8 *) temp_a0_2) + 0xC)) = (s32) ((*((s32 *) (((s8 *) temp_a0_2) + 0xC))) | 0x400);
                }
                var_a3 = &cnkMorphVertices;
                if (sp60 != 0) {
                    if (cnkMorphVertices != 0) {
                        var_s4_4 = 0;
                        if (temp_s7 > 0) {
                            var_s5 = temp_s2 & 0xFF00;
                            var_s3 = temp_s3 * 4;
                            var_t0 = &sp10;
                            do {
                                temp_s0_15 = (s16 *) (((u8 *) var_s0) + 4);
                                *((f32 *) (((s8 *) var_s1) + 0)) = *((f32 *) (((s8 *) var_s0) + 0));
                                temp_s2_2 = var_t1;
                                temp_s2_2 += var_s4_4;
                                *((s32 *) (((s8 *) var_s1) + 0x38)) = 2;
                                temp_s0_16 = (s16 *) (((u8 *) temp_s0_15) + 4);
                                *((s32 *) (((s8 *) var_s1) + 0x3C)) = 0x26;
                                *((f32 *) (((s8 *) var_s1) + 4)) = (f32) (*((f32 *) (((s8 *) var_s0) + 4)));
                                temp_s0_17 = (s16 *) (((u8 *) temp_s0_16) + 4);
                                *((f32 *) (((s8 *) var_s1) + 8)) = (f32) (*((f32 *) (((s8 *) temp_s0_15) + 4)));
                                temp_s0_18 = (s16 *) (((u8 *) temp_s0_17) + 4);
                                *((f32 *) (((s8 *) var_s1) + 0xC)) = (f32) (*((f32 *) (((s8 *) temp_s0_16) + 4)));
                                *((f32 *) (((s8 *) var_s1) + 0x10)) = (f32) (*((f32 *) (((s8 *) temp_s0_17) + 4)));
                                var_s0 = ((s16 *) (((u8 *) temp_s0_18) + 4)) + 4;
                                *((f32 *) (((s8 *) var_s1) + 0x14)) = (f32) (*((f32 *) (((s8 *) temp_s0_18) + 4)));
                                sp80 = (s64) var_a3;
                                sp90 = (s64) var_t0;
                                spA0 = (s64) var_t1;
                                spB0 = var_t3;
                                temp_v1_3 = njCnkShapeGetVertex(sp, (s64) var_t0, temp_s2_2, (s64) var_a3);
                                switch (temp_v1_3) {
                                    case 3:
                                        *((s32 *) 0xBB8B04) = 2;
                                        temp_v1_4 = (temp_s2_2 * 0x18) + (*((s32 *) (((s8 *) var_a3) + 0x71B4)));
                                        *((f32 *) (((s8 *) temp_v1_4) + 0)) = sp0;
                                        *((f32 *) (((s8 *) temp_v1_4) + 4)) = sp4;
                                        *((f32 *) (((s8 *) temp_v1_4) + 8)) = sp8;
                                        *((f32 *) (((s8 *) temp_v1_4) + 0xC)) = sp10;
                                        *((f32 *) (((s8 *) temp_v1_4) + 0x10)) = sp14;
                                        *((f32 *) (((s8 *) temp_v1_4) + 0x14)) = sp18;
                                        break;
                                    case 1:
                                        *((s32 *) 0xBB8B04) = 0;
                                        var_v1 = (temp_s2_2 * 0xC) + (*((s32 *) (((s8 *) var_a3) + 0x71B4)));
                                        *((f32 *) (((s8 *) var_v1) + 0)) = sp0;
                                        *((f32 *) (((s8 *) var_v1) + 4)) = sp4;
                                        var_f1_2 = sp8;
                                        block_31:
                                    *((f32 *) (((s8 *) var_v1) + 8)) = var_f1_2;
                                        break;
                                    case 2:
                                        *((s32 *) 0xBB8B04) = 1;
                                        var_v1 = (temp_s2_2 * 0xC) + (*((s32 *) (((s8 *) var_a3) + 0x71B4)));
                                        *((f32 *) (((s8 *) var_v1) + 0)) = sp10;
                                        *((f32 *) (((s8 *) var_v1) + 4)) = sp14;
                                        var_f1_2 = sp18;
                                        goto block_31;
                                }
                                var_s4_4 += 1;
                                var_s1 += 0x10;
                            }
                            while (var_s4_4 < temp_s7);
                        } else {
                            goto block_63;
                        }
                    } else {
                        goto block_35;
                    }
                } else {
                    block_35:
                    if (sp68 == 0) {
                        var_s4_5 = 0;
                        if (sp68 < temp_s7) {
                            var_s5 = temp_s2 & 0xFF00;
                            var_s3 = temp_s3 * 4;
                            do {
                                temp_s0_19 = (s16 *) (((u8 *) var_s0) + 4);
                                *((s32 *) (((s8 *) var_s1) + 0x3C)) = 0x26;
                                *((f32 *) (((s8 *) var_s1) + 0)) = *((f32 *) (((s8 *) var_s0) + 0));
                                var_s4_5 += 1;
                                *((s32 *) (((s8 *) var_s1) + 0x38)) = 0;
                                temp_s0_20 = (s16 *) (((u8 *) temp_s0_19) + 4);
                                *((f32 *) (((s8 *) var_s1) + 4)) = (f32) (*((f32 *) (((s8 *) var_s0) + 4)));
                                temp_s0_21 = (s16 *) (((u8 *) temp_s0_20) + 4);
                                *((f32 *) (((s8 *) var_s1) + 8)) = (f32) (*((f32 *) (((s8 *) temp_s0_19) + 4)));
                                temp_s0_22 = (s16 *) (((u8 *) temp_s0_21) + 4);
                                *((f32 *) (((s8 *) var_s1) + 0xC)) = (f32) (*((f32 *) (((s8 *) temp_s0_20) + 4)));
                                *((f32 *) (((s8 *) var_s1) + 0x10)) = (f32) (*((f32 *) (((s8 *) temp_s0_21) + 4)));
                                var_s0 = ((s16 *) (((u8 *) temp_s0_22) + 4)) + 4;
                                *((f32 *) (((s8 *) var_s1) + 0x14)) = (f32) (*((f32 *) (((s8 *) temp_s0_22) + 4)));
                                var_s1 += 0x10;
                            }
                            while (var_s4_5 < temp_s7);
                        } else {
                            goto block_63;
                        }
                    } else {
                        var_s4_6 = 0;
                        if (temp_s7 > 0) {
                            var_s5 = temp_s2 & 0xFF00;
                            var_s3 = temp_s3 * 4;
                            do {
                                temp_s0_23 = (s16 *) (((u8 *) var_s0) + 4);
                                *((f32 *) (((s8 *) var_s1) + 0)) = *((f32 *) (((s8 *) var_s0) + 0));
                                temp_a0_3 = var_s1;
                                *((s32 *) (((s8 *) var_s1) + 0x38)) = 1;
                                var_s4_6 += 1;
                                *((s32 *) (((s8 *) var_s1) + 0x3C)) = 6;
                                temp_s0_24 = (s16 *) (((u8 *) temp_s0_23) + 4);
                                *((f32 *) (((s8 *) var_s1) + 4)) = (f32) (*((f32 *) (((s8 *) var_s0) + 4)));
                                sp68 = 1;
                                temp_s0_25 = (s16 *) (((u8 *) temp_s0_24) + 4);
                                *((f32 *) (((s8 *) var_s1) + 8)) = (f32) (*((f32 *) (((s8 *) temp_s0_23) + 4)));
                                temp_s0_26 = (s16 *) (((u8 *) temp_s0_25) + 4);
                                *((f32 *) (((s8 *) var_s1) + 0xC)) = (f32) (*((f32 *) (((s8 *) temp_s0_24) + 4)));
                                *((f32 *) (((s8 *) var_s1) + 0x10)) = (f32) (*((f32 *) (((s8 *) temp_s0_25) + 4)));
                                var_s0 = ((s16 *) (((u8 *) temp_s0_26) + 4)) + 4;
                                *((f32 *) (((s8 *) var_s1) + 0x14)) = (f32) (*((f32 *) (((s8 *) temp_s0_26) + 4)));
                                spB0 = var_t3;
                                var_s1 += 0x10;
                                var_t3 += thTransformVertexNormal(temp_a0_3, 0);
                            }
                            while (var_s4_6 < temp_s7);
                        } else {
                            goto block_63;
                        }
                    }
                }
            } else {
                var_s4_7 = 0;
                if (temp_s7 > 0) {
                    var_s5 = temp_s2 & 0xFF00;
                    var_s3 = temp_s3 * 4;
                    do {
                        temp_s0_27 = (s16 *) (((u8 *) var_s0) + 4);
                        *((s32 *) (((s8 *) var_s1) + 0x3C)) = 0x26;
                        *((f32 *) (((s8 *) var_s1) + 0)) = *((f32 *) (((s8 *) var_s0) + 0));
                        var_s4_7 += 1;
                        *((s32 *) (((s8 *) var_s1) + 0x38)) = 0;
                        temp_s0_28 = (s16 *) (((u8 *) temp_s0_27) + 4);
                        *((f32 *) (((s8 *) var_s1) + 4)) = (f32) (*((f32 *) (((s8 *) var_s0) + 4)));
                        temp_s0_29 = (s16 *) (((u8 *) temp_s0_28) + 4);
                        *((f32 *) (((s8 *) var_s1) + 8)) = (f32) (*((f32 *) (((s8 *) temp_s0_27) + 4)));
                        temp_s0_30 = (s16 *) (((u8 *) temp_s0_29) + 4);
                        *((f32 *) (((s8 *) var_s1) + 0xC)) = (f32) (*((f32 *) (((s8 *) temp_s0_28) + 4)));
                        *((f32 *) (((s8 *) var_s1) + 0x10)) = (f32) (*((f32 *) (((s8 *) temp_s0_29) + 4)));
                        var_s0 = ((s16 *) (((u8 *) temp_s0_30) + 4)) + 4;
                        *((f32 *) (((s8 *) var_s1) + 0x14)) = (f32) (*((f32 *) (((s8 *) temp_s0_30) + 4)));
                        var_s1 += 0x10;
                    }
                    while (var_s4_7 < temp_s7);
                } else {
                    block_63:
                    var_s5 = temp_s2 & 0xFF00;
                    var_s3 = temp_s3 * 4;
                }
            }
            D_002E7070 += var_t3;
            if ((var_s5 == 0x200) || ((var_v0_2 = var_s3 - 4, sp74 != 0x2C))) {
                thVlistVertexCount += temp_s7;
                var_v0_2 = var_s3 - 4;
            }
            temp_fp_3 = (s16 *) (((u8 *) temp_fp_2) + var_v0_2);
            var_s2 = *temp_fp_3;
            var_fp = (s16 *) (((u8 *) temp_fp_3) + 2);
        }
        while (var_s2 != 0xFF);
    }
    return sp68;
}
