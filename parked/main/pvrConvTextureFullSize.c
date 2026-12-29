/* score 73968: a compiling draft from the disc's code, not yet worked on. */
#include "common.h"

s32 pvrUnpackColor16(u16, void *, u8 *, u8 *);
s32 pvrTwiddleToLinear();
s32 pvrLog2(u32, s32 *, s64, s64);
s64 thTexTypeToPsm(s32);
s32 scePrintf(s32 *, u32, s32, u32);
extern s32 D_003FE090;
extern s32 D_003FE0C0;
extern s32 D_003FE0F0;
extern s32 D_003FE120;

s32 pvrConvTextureFullSize(void *arg0, s32 arg1, u8 *arg2, s32 arg3) {
    u8 sp[0x400];
    s32 saved_reg_s6;
    s32 saved_reg_s1;
    u8 sp0;
    u8 sp1;
    u8 sp2;
    u8 sp3;
    s64 sp10;
    s64 sp18;
    s64 sp20;
    s64 sp28;
    s64 sp30;
    s32 sp38;
    s64 sp40;
    s64 sp48;
    s64 sp50;
    s64 sp58;
    s64 sp60;
    s64 sp68;
    s32 sp70;
    u32 sp74;
    s32 sp78;
    s32 sp7C;
    u32 sp80;
    s32 sp84;
    s32 sp88;
    s32 sp8C;
    s32 sp90;
    u8 *sp9C;
    s32 spA0;
    s32 spA4;
    u32 spA8;
    u32 spAC;
    s32 spB0;
    s32 spB4;
    s64 spC0;
    s64 spD0;
    s64 spE0;
    s64 spF0;
    s64 sp100;
    s64 sp110;
    s64 sp120;
    s64 sp130;
    s64 sp140;
    s64 temp_t6;
    s64 var_a2_2;
    s64 var_a2_3;
    s64 var_a3;
    s64 var_a3_2;
    s64 var_t0;
    s64 var_t0_2;
    s64 var_t2;
    s64 var_t4;
    s64 var_t6;
    s64 var_t6_2;
    s64 var_t7;
    s64 var_t7_2;
    s16 temp_v1_10;
    s16 temp_v1_12;
    s16 temp_v1_13;
    s16 temp_v1_14;
    s16 temp_v1_15;
    s16 temp_v1_2;
    s16 temp_v1_4;
    s16 temp_v1_5;
    s16 temp_v1_6;
    s16 temp_v1_7;
    s16 temp_v1_8;
    s16 temp_v1_9;
    s32 temp_a0;
    s32 temp_a0_5;
    s32 temp_a1;
    s32 temp_fp;
    s32 temp_s1_2;
    s32 temp_s1_3;
    s32 temp_v0;
    s32 temp_v0_3;
    s32 temp_v0_4;
    s32 var_a0;
    s32 var_a0_2;
    s32 var_lo;
    s32 var_lo_2;
    s32 var_lo_3;
    s32 var_s0;
    s32 var_s0_2;
    s32 var_s0_3;
    s32 var_s0_4;
    s32 var_s0_5;
    s32 var_s4;
    s32 var_s4_2;
    s32 var_s4_5;
    s32 var_s5;
    s32 var_s5_2;
    s32 var_s5_3;
    s32 var_s6;
    s32 var_s6_2;
    s32 var_s6_3;
    s32 var_s7;
    s32 var_t3;
    s32 var_v0_2;
    s32 var_v0_3;
    s64 var_t5;
    u32 temp_a3;
    u32 temp_v0_5;
    u32 temp_v1;
    u32 temp_v1_11;
    u32 var_a1;
    u32 var_a2;
    u32 var_s3;
    u32 var_s4_3;
    u32 var_s4_4;
    u32 var_v0;
    u32 var_v1;
    u8 *temp_a0_3;
    u8 *temp_s2;
    u8 *temp_v0_2;
    u8 *var_s2;
    u8 temp_a0_2;
    u8 temp_v1_3;
    void *temp_a0_4;
    void *temp_s1;
    void *var_a0_3;
    void *var_s1;
    void *var_v0_4;
    var_s1 = saved_reg_s1;
    var_s6 = saved_reg_s6;
    temp_t6 = 0;
    sp74 = 0;
    var_s7 = arg3;
    var_s5 = 1;
    var_s2 = arg2;
    sp70 = arg1;
    sp80 = ((u32) 0) >> 0x10;
    spF0 = 0;
    sp130 = temp_t6;
    sp140 = 0;
    var_t4 = thTexTypeToPsm(*((s32 *) (((s8 *) arg0) + 8)));
    var_t5 = 0;
    sp78 = (s32) (*((u16 *) (((s8 *) arg0) + 6)));
    temp_v1 = *((u32 *) (((s8 *) arg0) + 0x10));
    temp_a3 = sp80;
    var_a2 = (temp_a3 == 0) ? (temp_v1) : (sp80);
    var_s3 = temp_v1;
    sp84 = sp78 & 0x7F00;
    temp_a0 = *((s32 *) (((s8 *) arg0) + 0x14));
    var_t3 = sp84;
    sp7C = temp_a0;
    sp74 &= 0xFFFF;
    sp80 = var_a2;
    var_t2 = 0;
    var_t6 = temp_t6;
    var_t7 = 0;
    if (var_t3 == 0xD00) {
        if (temp_a0 < ((s32) temp_v1)) {
            var_lo = ((s32) temp_v1) / temp_a0;
            var_s3 = (u32) temp_a0;
            goto block_5;
        }
        if (((s32) temp_v1) < temp_a0) {
            var_lo = temp_a0 / ((s32) temp_v1);
            sp7C = temp_v1;
            block_5:
            var_s5 = var_lo;
        }
    }
    if (var_t6 != 0) {
        var_s0 = 0;
        if (((s32) sp7C) > 0) {
            loop_8:
            var_s4 = 0;
            if (((s32) var_s3) > 0) {
                var_s5_2 = var_s0 + 1;
                spB4 = sp78 & 0xFF;
                do {
                    if (spB4 != 6) {
                        sp110 = var_t4;
                        sp120 = var_t5;
                        sp130 = var_t6;
                        sp140 = 2;
                        pvrUnpackColor16(*((u16 *) (((s8 *) var_s2) + 0)), sp, &sp1, &sp2);
                        var_t7_2 = sp140;
                        var_t6 = sp130;
                        var_t5 = sp120;
                        var_t4 = sp110;
                    } else {
                        var_t7_2 = 4;
                        sp2 = (u8) (*((u16 *) (((s8 *) var_s2) + 0)));
                        sp1 = *((u8 *) (((s8 *) var_s2) + 1));
                        sp0 = *((u8 *) (((s8 *) var_s2) + 2));
                        sp3 = (u8) (((u8) (*((u8 *) (((s8 *) var_s2) + 3)))) >> 1);
                    }
                    var_s2 += var_t7_2;
                    if (var_t5 >= sp74) {
                        switch (var_t4) {
                            case 0:
                                temp_s1 = var_s7 + (((var_s0 * var_s3) + var_s4) * 4);
                                *((u8 *) (((s8 *) temp_s1) + 0)) = sp0;
                                *((u8 *) (((s8 *) temp_s1) + 1)) = sp1;
                                *((u8 *) (((s8 *) temp_s1) + 2)) = sp2;
                                *((u8 *) (((s8 *) temp_s1) + 3)) = sp3;
                                break;
                            case 2:
                                temp_v1_2 = (((sp2 << 7) & 0x7C00) | ((sp1 * 4) & 0x3E0)) | (sp0 >> 3);
                                ;
                                break;
                        }
                    }
                    var_a0 = var_s4 + 1;
                    var_t5 += var_t7_2;
                    if ((*((s32 *) (((s8 *) var_t6) + 0))) == var_a0) {
                        temp_a1 = var_t7_2 * (var_s3 - var_a0);
                        temp_v0 = var_t7_2 * ((*((s32 *) (((s8 *) var_t6) + 0x18))) - var_a0);
                        var_a0 = var_s3 + 1;
                        var_t5 += temp_a1;
                        var_s2 += temp_v0;
                    }
                    var_s4 = var_a0;
                }
                while (var_s4 < ((s32) var_s3));
            } else {
                var_s5_2 = var_s0 + 1;
            }
            if ((*((s32 *) (((s8 *) var_t6) + 4))) != var_s5_2) {
                var_s0 = var_s5_2;
                if (var_s0 >= ((s32) sp7C)) {
                    return 1;
                }
                goto loop_8;
            }
            goto block_270;
        }
        goto block_270;
    }
    if (sp84 != 0x700) {
        if (var_t3 < 0x701) {
            if (var_t3 != 0x300) {
                if (var_t3 < 0x301) {
                    switch (var_t3)
                        ;
                    goto block_270;
                }
                if (var_t3 != 0x400) {
                    var_a2 = sp80;
                    if (var_t3 != 0x500) {
                        scePrintf(STR_003FE170, (u32) sp84, (s32) var_a2, temp_a3);
                        goto block_270;
                    }
                    if (var_a2 != var_s3) {
                        scePrintf(&D_003FE0F0, var_a2, (s32) var_s3, temp_a3);
                        loop_189:
                        goto loop_189;
                    }
                    if (temp_v1 != temp_a0) {
                        if (((s32) sp7C) < ((s32) var_s3)) {
                            var_lo_2 = ((s32) var_s3) / ((s32) sp7C);
                            var_s3 = sp7C;
                            goto block_195;
                        }
                        if (((s32) var_s3) < ((s32) sp7C)) {
                            var_lo_2 = ((s32) sp7C) / ((s32) var_s3);
                            sp7C = var_s3;
                            block_195:
                            var_s5 = var_lo_2;
                        }
                    }
                    if (var_s5 != 0) {
                        temp_s1_2 = var_s3 * sp7C;
                        do {
                            var_s4_2 = 0;
                            if (temp_s1_2 > 0) {
                                spA4 = var_s5 - 1;
                                var_s0_2 = 0;
                                do {
                                    var_t0 = 1;
                                    var_a3 = 2;
                                    var_a2_2 = 3;
                                    loop_201:
                                    if (var_t5 >= sp74) {
                                        if (var_s0_2 == 0) {
                                            spC0 = var_a2_2;
                                            spD0 = var_a3;
                                            spE0 = var_t0;
                                            sp120 = var_t5;
                                            var_s6 = pvrTwiddleToLinear(var_s4_2, var_s3, var_a2_2, var_a3);
                                        }
                                        if (var_s0_2 != var_t0) {
                                            if (var_s0_2 < 2) {
                                                if (var_s0_2 == 0) {
                                                    ;
                                                }
                                            } else
                                                if (var_s0_2 != var_a3) {
                                                if (var_s0_2 != var_a2_2) {
                                                } else {
                                                    temp_a0_2 = *var_s2;
                                                    var_s2 += 1;
                                                    temp_v0_2 = var_s7 + (((s32) ((var_s6 + var_s3) + 1)) >> 1);
                                                    *temp_v0_2 |= temp_a0_2 & 0xF0;
                                                }
                                            } else {
                                                temp_a0_3 = var_s7 + (((s32) (var_s6 + 1)) >> 1);
                                                *temp_a0_3 |= ((*var_s2) & 0xF) * 0x10;
                                            }
                                        } else {
                                            temp_v1_3 = *var_s2;
                                            var_s2 += 1;
                                            ;
                                        }
                                    } else
                                        if (var_s0_2 & 1) {
                                        var_s2 += 1;
                                        var_t5 += 1;
                                    }
                                    var_s0_2 += 1;
                                    if (var_s0_2 < 4) {
                                        goto loop_201;
                                    }
                                    var_s4_2 += 4;
                                    var_s0_2 = 0;
                                }
                                while (var_s4_2 < temp_s1_2);
                            } else {
                                spA4 = var_s5 - 1;
                            }
                            if ((*((u32 *) (((s8 *) arg0) + 0x10))) != ((u32) (*((s32 *) (((s8 *) arg0) + 0x14))))) {
                                var_v0 = ((u32) (*((s32 *) (((s8 *) arg0) + 0x14)))) >> 1;
                                if (((u32) (*((s32 *) (((s8 *) arg0) + 0x14)))) >= (*((u32 *) (((s8 *) arg0) + 0x10)))) {
                                    if ((*((u32 *) (((s8 *) arg0) + 0x10))) < ((u32) (*((s32 *) (((s8 *) arg0) + 0x14))))) {
                                        var_v0 = ((u32) ((*((u32 *) (((s8 *) arg0) + 0x10))) * (*((u32 *) (((s8 *) arg0) + 0x10))))) >> 1;
                                        goto block_227;
                                    }
                                } else {
                                    block_227:
                                    var_s7 += var_v0;
                                }
                            }
                            var_s5 = spA4;
                        }
                        while (var_s5 != 0);
                        return 1;
                    }
                    goto block_270;
                }
                goto block_146;
            }
            goto block_147;
        }
        switch (var_t3) {
            case 0x1200:
            case 0x200:
                sp10 = *((s64 *) (((s8 *) (&D_003FE090)) + 0));
                sp18 = *((s64 *) (((s8 *) (&D_003FE090)) + 8));
                sp20 = *((s64 *) (((s8 *) (&D_003FE090)) + 0x10));
                sp28 = *((s64 *) (((s8 *) (&D_003FE090)) + 0x18));
                sp30 = *((s64 *) (((s8 *) (&D_003FE090)) + 0x20));
                sp38 = *((s32 *) (((s8 *) (&D_003FE090)) + 0x28));
                spF0 = var_t2;
                sp100 = (s64) var_t3;
                sp110 = var_t4;
                sp120 = 0;
                sp140 = var_t7;
                var_t5 = 0;
                temp_s2 = arg2 + (*((&sp10) + (pvrLog2(*((u32 *) (((s8 *) arg0) + 0x10)), &D_003FE090, *((s64 *) (((s8 *) (&D_003FE090)) + 0x18)), *((s64 *) (((s8 *) (&D_003FE090)) + 0x20))) * 4)));
                var_s2 = ((sp84 ^ 0x1200) == 0) ? (temp_s2 + 4) : (temp_s2);
            case 0x900:
            case 0xD00:
            case 0x100:
                if (var_s5 != 0) {
                var_t6_2 = 2;
                sp88 = sp78 & 0xFF;
                do {
                    var_s6_2 = 0;
                    var_s0_3 = 0;
                    if (((s32) sp7C) > 0) {
                        spA4 = var_s5 - 1;
                        do {
                            var_s4_3 = 0;
                            if (sp80 != 0) {
                                var_s5_3 = var_s0_3 + 1;
                                spB4 = sp78 & 0xFF;
                                do {
                                    if (spB4 != 6) {
                                        spF0 = var_t2;
                                        sp100 = (s64) var_t3;
                                        sp110 = var_t4;
                                        sp120 = var_t5;
                                        sp130 = var_t6_2;
                                        sp140 = 2;
                                        pvrUnpackColor16(*((u16 *) (((s8 *) var_s2) + 0)), sp, &sp1, &sp2);
                                        var_t7 = sp140;
                                        var_t6_2 = sp130;
                                        var_t5 = sp120;
                                        var_t4 = sp110;
                                        var_t3 = (s32) sp100;
                                        var_t2 = spF0;
                                    } else {
                                        var_t7 = 4;
                                        sp2 = (u8) (*((u16 *) (((s8 *) var_s2) + 0)));
                                        sp1 = *((u8 *) (((s8 *) var_s2) + 1));
                                        sp0 = *((u8 *) (((s8 *) var_s2) + 2));
                                        sp3 = (u8) (((u8) (*((u8 *) (((s8 *) var_s2) + 3)))) >> 1);
                                    }
                                    var_s2 += var_t7;
                                    if (var_t5 >= sp74) {
                                        if (sp84 != 0x900) {
                                            switch (var_t3) {
                                                case 0x1200:
                                                case 0x100:
                                                case 0x200:
                                                    if (var_t4 != 0) {
                                                    if (var_t4 != var_t6_2) {
                                                    } else {
                                                        switch (var_s6_2) {
                                                            default:
                                                                if (var_s6_2 != var_t4) {
                                                                if (var_s6_2 != 3) {
                                                                } else {
                                                                    temp_v1_4 = (((sp2 << 7) & 0x7C00) | ((sp1 * 4) & 0x3E0)) | (sp0 >> 3);
                                                                    *((s16 *) (((s8 *) ((var_s3 * 2) + var_t2)) + 2)) = (s16) ((sp3 == 0) ? (temp_v1_4) : (temp_v1_4 | 0x8000));
                                                                }
                                                            } else {
                                                                block_118:
                                                                temp_v1_5 = (((sp2 << 7) & 0x7C00) | ((sp1 * 4) & 0x3E0)) | (sp0 >> 3);
                                                                *((s16 *) (((s8 *) var_t2) + 2)) = (s16) ((sp3 == 0) ? (temp_v1_5) : (temp_v1_5 | 0x8000));
                                                            }
                                                                break;
                                                            case 0:
                                                                var_v0_2 = var_s0_3 * var_s3;
                                                                var_a1 = var_s3;
                                                                block_115:
                                                            sp100 = (s64) var_t3;
                                                                sp110 = var_t4;
                                                                sp120 = var_t5;
                                                                sp130 = var_t6_2;
                                                                sp140 = var_t7;
                                                                var_t2 = var_s7;
                                                                var_t2 += pvrTwiddleToLinear(var_v0_2 + var_s4_3, var_a1) * 2;
                                                                temp_v1_6 = (((sp2 << 7) & 0x7C00) | ((sp1 * 4) & 0x3E0)) | (sp0 >> 3);
                                                                ;
                                                                goto block_116;
                                                            case 1:
                                                                temp_v1_7 = (((sp2 << 7) & 0x7C00) | ((sp1 * 4) & 0x3E0)) | (sp0 >> 3);
                                                                ;
                                                                break;
                                                        }
                                                    }
                                                } else {
                                                    switch (var_s6_2) {
                                                        default:
                                                            if (var_s6_2 != var_t6_2) {
                                                            if (var_s6_2 != 3) {
                                                            } else {
                                                                var_a0_2 = (var_s3 + 1) * 4;
                                                                block_79:
                                                                temp_a0_4 = var_s1 + var_a0_2;
                                                                *((u8 *) (((s8 *) temp_a0_4) + 0)) = sp0;
                                                                *((u8 *) (((s8 *) temp_a0_4) + 1)) = sp1;
                                                                *((u8 *) (((s8 *) temp_a0_4) + 2)) = sp2;
                                                                *((u8 *) (((s8 *) temp_a0_4) + 3)) = sp3;
                                                            }
                                                        } else {
                                                            block_104:
                                                            *((u8 *) (((s8 *) var_s1) + 4)) = sp0;
                                                            *((u8 *) (((s8 *) var_s1) + 5)) = sp1;
                                                            *((u8 *) (((s8 *) var_s1) + 6)) = sp2;
                                                            *((u8 *) (((s8 *) var_s1) + 7)) = sp3;
                                                        }
                                                            break;
                                                        case 0:
                                                            spF0 = var_t2;
                                                            sp100 = (s64) var_t3;
                                                            sp110 = var_t4;
                                                            sp120 = var_t5;
                                                            sp130 = var_t6_2;
                                                            sp140 = var_t7;
                                                            var_s1 = var_s7 + (pvrTwiddleToLinear((var_s0_3 * var_s3) + var_s4_3, var_s3) * 4);
                                                            *((u8 *) (((s8 *) var_s1) + 0)) = sp0;
                                                            *((u8 *) (((s8 *) var_s1) + 1)) = sp1;
                                                            *((u8 *) (((s8 *) var_s1) + 2)) = sp2;
                                                            *((u8 *) (((s8 *) var_s1) + 3)) = sp3;
                                                            block_116:
                                                        var_t3 = (s32) sp100;
                                                            var_t4 = sp110;
                                                            var_t5 = sp120;
                                                            var_t6_2 = sp130;
                                                            var_t7 = sp140;
                                                            break;
                                                        case 1:
                                                            var_a0_2 = var_s3 * 4;
                                                            goto block_79;
                                                    }
                                                }
                                                    break;
                                                case 0xD00:
                                                    if (var_t4 != 0) {
                                                    if (var_t4 != var_t6_2) {
                                                    } else {
                                                        switch (var_s6_2) {
                                                            default:
                                                                if (var_s6_2 != var_t4) {
                                                                if (var_s6_2 != 3) {
                                                                } else {
                                                                    temp_v1_8 = (((sp2 << 7) & 0x7C00) | ((sp1 * 4) & 0x3E0)) | (sp0 >> 3);
                                                                    *((s16 *) (((s8 *) (((*((u32 *) (((s8 *) arg0) + 0x10))) * 2) + var_t2)) + 2)) = (s16) ((sp3 == 0) ? (temp_v1_8) : (temp_v1_8 | 0x8000));
                                                                }
                                                            } else {
                                                                goto block_118;
                                                            }
                                                                break;
                                                            case 0:
                                                                var_v0_2 = var_s0_3 * var_s3;
                                                                var_a1 = *((u32 *) (((s8 *) arg0) + 0x10));
                                                                goto block_115;
                                                            case 1:
                                                                temp_v1_9 = (((sp2 << 7) & 0x7C00) | ((sp1 * 4) & 0x3E0)) | (sp0 >> 3);
                                                                ;
                                                                break;
                                                        }
                                                    }
                                                } else {
                                                    switch (var_s6_2) {
                                                        case 1:
                                                            ;
                                                            ;
                                                            ;
                                                            *((u8 *) (((s8 *) (var_s1 + ((*((u32 *) (((s8 *) arg0) + 0x10))) * 4))) + 1)) = sp1;
                                                            *((u8 *) (((s8 *) (var_s1 + ((*((u32 *) (((s8 *) arg0) + 0x10))) * 4))) + 2)) = sp2;
                                                            var_v1 = *((u32 *) (((s8 *) arg0) + 0x10));
                                                            block_106:
                                                        *((u8 *) (((s8 *) (var_s1 + (var_v1 * 4))) + 3)) = sp3;
                                                            break;
                                                        default:
                                                            if (var_s6_2 != var_t6_2) {
                                                            if (var_s6_2 != 3) {
                                                            } else {
                                                                ;
                                                                *((u8 *) (((s8 *) (var_s1 + (((*((u32 *) (((s8 *) arg0) + 0x10))) + 1) * 4))) + 1)) = sp1;
                                                                *((u8 *) (((s8 *) (var_s1 + (((*((u32 *) (((s8 *) arg0) + 0x10))) + 1) * 4))) + 2)) = sp2;
                                                                var_v1 = (*((u32 *) (((s8 *) arg0) + 0x10))) + 1;
                                                                goto block_106;
                                                            }
                                                        } else {
                                                            goto block_104;
                                                        }
                                                            break;
                                                        case 0:
                                                            spF0 = var_t2;
                                                            sp100 = (s64) var_t3;
                                                            sp110 = var_t4;
                                                            sp120 = var_t5;
                                                            sp130 = var_t6_2;
                                                            sp140 = var_t7;
                                                            var_s1 = var_s7 + (pvrTwiddleToLinear((var_s0_3 * var_s3) + var_s4_3, *((u32 *) (((s8 *) arg0) + 0x10))) * 4);
                                                            *((u8 *) (((s8 *) var_s1) + 0)) = sp0;
                                                            *((u8 *) (((s8 *) var_s1) + 1)) = sp1;
                                                            *((u8 *) (((s8 *) var_s1) + 2)) = sp2;
                                                            *((u8 *) (((s8 *) var_s1) + 3)) = sp3;
                                                            goto block_116;
                                                    }
                                                }
                                                    break;
                                            }
                                        } else
                                            if (var_t4 != 0) {
                                            if (var_t4 != var_t6_2) {
                                            } else {
                                                temp_v1_10 = (((sp2 << 7) & 0x7C00) | ((sp1 * 4) & 0x3E0)) | (sp0 >> 3);
                                                ;
                                            }
                                        } else {
                                            var_s1 = var_s7 + (((var_s0_3 * var_s3) + var_s4_3) * 4);
                                            *((u8 *) (((s8 *) var_s1) + 0)) = sp0;
                                            *((u8 *) (((s8 *) var_s1) + 1)) = sp1;
                                            *((u8 *) (((s8 *) var_s1) + 2)) = sp2;
                                            *((u8 *) (((s8 *) var_s1) + 3)) = sp3;
                                        }
                                    }
                                    var_s4_3 += 1;
                                    var_t5 += var_t7;
                                    var_s6_2 = (var_s6_2 + 1) & 3;
                                }
                                while (var_s4_3 < sp80);
                            } else {
                                var_s5_3 = var_s0_3 + 1;
                            }
                            if (sp80 != var_s3) {
                                temp_v0_3 = var_t7 * (var_s3 - sp80);
                                var_t5 += temp_v0_3;
                                var_s2 += temp_v0_3;
                            }
                            var_s0_3 = var_s5_3;
                        }
                        while (var_s0_3 < ((s32) sp7C));
                    } else {
                        spA4 = var_s5 - 1;
                    }
                    var_s5 = spA4;
                    if (sp84 == 0xD00) {
                        temp_v1_11 = *((u32 *) (((s8 *) arg0) + 0x10));
                        temp_a0_5 = *((s32 *) (((s8 *) arg0) + 0x14));
                        if (((u32) temp_a0_5) < temp_v1_11) {
                            var_v0_3 = temp_a0_5 * 2;
                            if (sp88 == 6) {
                                var_v0_3 = temp_a0_5 * 4;
                            }
                            goto block_142;
                        }
                        if (temp_v1_11 < ((u32) temp_a0_5)) {
                            temp_v0_4 = temp_v1_11 * temp_v1_11;
                            if (sp88 == 6) {
                                var_v0_3 = temp_v0_4 * 4;
                            } else {
                                var_v0_3 = temp_v0_4 * 2;
                            }
                            block_142:
                            var_s7 += var_v0_3;
                        }
                        var_s5 = spA4;
                    }
                }
                while (var_s5 != 0);
            }
                break;
            case 0x1100:
                block_146:
            sp40 = *((s64 *) (((s8 *) (&D_003FE0C0)) + 0));
                sp48 = *((s64 *) (((s8 *) (&D_003FE0C0)) + 8));
                sp50 = *((s64 *) (((s8 *) (&D_003FE0C0)) + 0x10));
                sp58 = *((s64 *) (((s8 *) (&D_003FE0C0)) + 0x18));
                sp60 = *((s64 *) (((s8 *) (&D_003FE0C0)) + 0x20));
                sp68 = *((s64 *) (((s8 *) (&D_003FE0C0)) + 0x28));
                spF0 = var_t2;
                sp110 = var_t4;
                sp120 = 0;
                var_t5 = 0;
                var_s2 = arg2 + (*((&sp40) + (pvrLog2(*((u32 *) (((s8 *) arg0) + 0x10)), &D_003FE0C0, *((s64 *) (((s8 *) (&D_003FE0C0)) + 0x18)), *((s64 *) (((s8 *) (&D_003FE0C0)) + 0x20))) * 4)));
            case 0x1000:
                block_147:
            var_s0_4 = 0;
                if (((s32) sp7C) > 0) {
                spAC = sp80 * 4;
                do {
                    var_s4_4 = 0;
                    if (spAC != 0) {
                        spA0 = var_s0_4 + 4;
                        do {
                            sp90 = (var_s3 + 1) * 4;
                            sp8C = var_s0_4 * var_s3;
                            var_s6_3 = 0;
                            spA8 = var_t5;
                            spA8 += 1;
                            spB0 = var_t5 < sp74;
                            temp_fp = var_s3 * 2;
                            sp9C = var_s2 + 1;
                            loop_152:
                            if (spB0 == 0) {
                                spF0 = var_t2;
                                sp110 = var_t4;
                                ;
                                var_t4 = sp110;
                                var_t2 = spF0;
                                switch (var_t4) {
                                    case 0:
                                        switch (var_s6_3) {
                                        case 0:
                                            var_s1 = var_s7 + (pvrTwiddleToLinear(sp8C + var_s4_4, var_s3, 2) * 4);
                                            *((u8 *) (((s8 *) var_s1) + 0)) = sp0;
                                            *((u8 *) (((s8 *) var_s1) + 1)) = sp1;
                                            *((u8 *) (((s8 *) var_s1) + 2)) = sp2;
                                            *((u8 *) (((s8 *) var_s1) + 3)) = sp3;
                                            break;
                                        case 1:
                                            var_a0_3 = var_s1 + (var_s3 * 4);
                                            block_167:
                                        *((u8 *) (((s8 *) var_a0_3) + 0)) = sp0;
                                            *((u8 *) (((s8 *) var_a0_3) + 1)) = sp1;
                                            *((u8 *) (((s8 *) var_a0_3) + 2)) = sp2;
                                            *((u8 *) (((s8 *) var_a0_3) + 3)) = sp3;
                                            break;
                                        case 2:
                                            *((u8 *) (((s8 *) var_s1) + 4)) = sp0;
                                            *((u8 *) (((s8 *) var_s1) + 5)) = sp1;
                                            *((u8 *) (((s8 *) var_s1) + 6)) = sp2;
                                            *((u8 *) (((s8 *) var_s1) + 7)) = sp3;
                                            break;
                                        case 3:
                                            var_a0_3 = var_s1 + sp90;
                                            goto block_167;
                                    }
                                        break;
                                    case 2:
                                        switch (var_s6_3) {
                                        default:
                                            if (var_s6_3 != var_t4) {
                                            if (var_s6_3 != 3) {
                                            } else {
                                                temp_v1_12 = (((sp2 << 7) & 0x7C00) | ((sp1 * 4) & 0x3E0)) | (sp0 >> 3);
                                                *((s16 *) (((s8 *) (temp_fp + var_t2)) + 2)) = (s16) ((sp3 == 0) ? (temp_v1_12) : (temp_v1_12 | 0x8000));
                                            }
                                        } else {
                                            temp_v1_13 = (((sp2 << 7) & 0x7C00) | ((sp1 * 4) & 0x3E0)) | (sp0 >> 3);
                                            *((s16 *) (((s8 *) var_t2) + 2)) = (s16) ((sp3 == 0) ? (temp_v1_13) : (temp_v1_13 | 0x8000));
                                        }
                                            break;
                                        case 0:
                                            var_t2 = var_s7 + (pvrTwiddleToLinear(sp8C + var_s4_4, var_s3, 1) * 2);
                                            temp_v1_14 = (((sp2 << 7) & 0x7C00) | ((sp1 * 4) & 0x3E0)) | (sp0 >> 3);
                                            ;
                                            break;
                                        case 1:
                                            temp_v1_15 = (((sp2 << 7) & 0x7C00) | ((sp1 * 4) & 0x3E0)) | (sp0 >> 3);
                                            ;
                                            break;
                                    }
                                        break;
                                }
                            }
                            var_s6_3 += 1;
                            if (var_s6_3 < 4) {
                                goto loop_152;
                            }
                            var_s4_4 += 4;
                            var_s2 = sp9C;
                            var_t5 = (s64) spA8;
                        }
                        while (var_s4_4 < spAC);
                    } else {
                        spA0 = var_s0_4 + 4;
                    }
                    if (sp80 != var_s3) {
                        temp_v0_5 = ((u32) (var_s3 - sp80)) >> 1;
                        var_t5 += temp_v0_5;
                        var_s2 = &var_s2[temp_v0_5];
                    }
                    var_s0_4 = spA0;
                }
                while (var_s0_4 < ((s32) sp7C));
            }
                break;
        }
        goto block_270;
    }
    if (sp80 != var_s3) {
        scePrintf(&D_003FE120, sp80, (s32) var_s3, temp_a3);
        loop_232:
        goto loop_232;
    }
    if (temp_v1 != temp_a0) {
        if (((s32) sp7C) < ((s32) var_s3)) {
            var_lo_3 = ((s32) var_s3) / ((s32) sp7C);
            var_s3 = sp7C;
            goto block_238;
        }
        if (((s32) var_s3) < ((s32) sp7C)) {
            var_lo_3 = ((s32) sp7C) / ((s32) var_s3);
            sp7C = var_s3;
            block_238:
            var_s5 = var_lo_3;
        }
    }
    if (var_s5 != 0) {
        temp_s1_3 = var_s3 * sp7C;
        do {
            var_s4_5 = 0;
            if (temp_s1_3 > 0) {
                spA4 = var_s5 - 1;
                var_s0_5 = 0;
                do {
                    var_t0_2 = 2;
                    var_a3_2 = 1;
                    var_a2_3 = 3;
                    loop_244:
                    if (var_t5 >= sp74) {
                        if (var_s0_5 == 0) {
                            spC0 = var_a2_3;
                            spD0 = var_a3_2;
                            spE0 = var_t0_2;
                            sp120 = var_t5;
                            var_s6 = pvrTwiddleToLinear(var_s4_5, var_s3, var_a2_3, var_a3_2);
                            ;
                        } else
                            if (var_s0_5 != var_t0_2) {
                            if (var_s0_5 < 3) {
                                if (var_s0_5 != var_a3_2) {
                                } else {
                                    ;
                                }
                            } else
                                if (var_s0_5 != var_a2_3) {
                            } else {
                                var_v0_4 = var_s7 + (var_s3 + var_s6);
                                goto block_256;
                            }
                        } else {
                            var_v0_4 = var_s7 + var_s6;
                            block_256:
                            *((u8 *) (((s8 *) var_v0_4) + 1)) = *var_s2;
                        }
                    }
                    var_s0_5 += 1;
                    var_s2 += 1;
                    var_t5 += 1;
                    if (var_s0_5 < 4) {
                        goto loop_244;
                    }
                    var_s4_5 += 4;
                    var_s0_5 = 0;
                }
                while (var_s4_5 < temp_s1_3);
            } else {
                spA4 = var_s5 - 1;
            }
            if ((*((u32 *) (((s8 *) arg0) + 0x10))) != ((u32) (*((s32 *) (((s8 *) arg0) + 0x14))))) {
                if (((u32) (*((s32 *) (((s8 *) arg0) + 0x14)))) < (*((u32 *) (((s8 *) arg0) + 0x10)))) {
                    var_s7 += (u32) (*((s32 *) (((s8 *) arg0) + 0x14)));
                } else
                    if ((*((u32 *) (((s8 *) arg0) + 0x10))) < ((u32) (*((s32 *) (((s8 *) arg0) + 0x14))))) {
                    var_s7 += (*((u32 *) (((s8 *) arg0) + 0x10))) * (*((u32 *) (((s8 *) arg0) + 0x10)));
                }
            }
            var_s5 = spA4;
        }
        while (var_s5 != 0);
        return 1;
    }
    block_270:
    return 1;
}
