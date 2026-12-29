/* score 61369: a compiling draft from the disc's code, not yet worked on. */
#include "common.h"
/* G: 8 */

s32 pvrUnpackColor16(u16, u8 *, u8 *, u8 *);
s32 pvrTwiddleToLinear();
s32 pvrLog2();
s32 thTexTypeToPsm(s32);
s32 scePrintf(s32 *, u32, s32, u32);
extern s32 D_003FE090;
extern s32 D_003FE0C0;
extern s32 D_003FE0F0;
extern s32 D_003FE120;

s32 pvrConvTexture(void *arg0, s32 arg1, u8 *arg2, s32 arg3) {
    u8 sp[0x400];
    s32 saved_reg_s4;
    s32 saved_reg_s0;
    u8 sp30;
    u8 sp31;
    u8 sp32;
    u8 sp33;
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
    s32 sp94;
    s64 spA0;
    s64 spB0;
    s64 spC0;
    s64 spD0;
    s64 spE0;
    s64 spF0;
    s64 sp100;
    s64 sp110;
    s64 sp120;
    s64 var_a2_2;
    s64 var_a2_3;
    s64 var_a3;
    s64 var_a3_2;
    s64 var_t0;
    s64 var_t0_2;
    s64 var_t1;
    s64 var_t2;
    s64 var_t4;
    s64 var_t6;
    s16 *var_a0_2;
    s16 temp_a0_7;
    s16 temp_v1_3;
    s16 temp_v1_4;
    s16 temp_v1_5;
    s16 temp_v1_6;
    s16 temp_v1_7;
    s16 temp_v1_8;
    s16 temp_v1_9;
    s16 var_v0_3;
    s32 temp_a0_2;
    s32 temp_a1;
    s32 temp_s4;
    s32 temp_s4_2;
    s32 temp_v0_2;
    s32 temp_v1_10;
    s32 var_a0;
    s32 var_a2;
    s32 var_lo;
    s32 var_lo_2;
    s32 var_lo_3;
    s32 var_s1;
    s32 var_s1_2;
    s32 var_s1_3;
    s32 var_s1_4;
    s32 var_s3;
    s32 var_s3_4;
    s32 var_s4;
    s32 var_s5;
    s32 var_s5_2;
    s32 var_s5_3;
    s32 var_s6;
    s32 var_t3;
    s32 var_v0_2;
    s32 var_v0_5;
    s64 var_t5;
    u16 temp_a0;
    u32 temp_a0_6;
    u32 temp_a3;
    u32 temp_fp;
    u32 temp_v0_3;
    u32 temp_v1;
    u32 var_a1;
    u32 var_s3_2;
    u32 var_s3_3;
    u32 var_s7;
    u32 var_v0;
    u32 var_v0_4;
    u32 var_v1;
    u8 *temp_a0_4;
    u8 *temp_s2;
    u8 *temp_v0;
    u8 *var_s2;
    u8 temp_a0_3;
    u8 temp_v1_2;
    void *temp_a0_5;
    void *temp_s0;
    void *var_s0;
    void *var_v0_6;
    var_s0 = saved_reg_s0;
    var_s4 = saved_reg_s4;
    sp74 = 0;
    var_s6 = arg3;
    var_s5 = 1;
    var_s2 = arg2;
    sp70 = arg1;
    spD0 = 0;
    spE0 = 0;
    var_t5 = 0;
    sp84 = thTexTypeToPsm(*((s32 *) (((s8 *) arg0) + 8)));
    sp80 = sp74 >> 0x10;
    var_a2 = sp74 & 0xFFFF;
    var_t1 = 0;
    temp_a0 = *((u16 *) (((s8 *) arg0) + 6));
    sp78 = (s32) temp_a0;
    temp_a1 = temp_a0 & 0x7F00;
    var_t3 = temp_a1;
    temp_v1 = *((u32 *) (((s8 *) arg0) + 0x10));
    sp88 = temp_a1;
    temp_a3 = (sp80 == 0) ? (temp_v1) : (sp80);
    var_s7 = temp_v1;
    temp_a0_2 = *((s32 *) (((s8 *) arg0) + 0x14));
    sp74 = var_a2;
    sp7C = temp_a0_2;
    sp80 = temp_a3;
    var_t2 = 0;
    if (temp_a1 == 0xD00) {
        if (temp_a0_2 < ((s32) temp_v1)) {
            var_lo = ((s32) temp_v1) / temp_a0_2;
            var_s7 = (u32) temp_a0_2;
            goto block_5;
        }
        if (((s32) temp_v1) < temp_a0_2) {
            var_lo = temp_a0_2 / ((s32) temp_v1);
            sp7C = temp_v1;
            block_5:
            var_s5 = var_lo;
        }
    }
    if (sp88 == 0x100) {
        var_a2 = sp78 & 0xFF;
        sp94 = var_a2;
        var_s2 = ((var_a2 ^ 2) != 0) ? (arg2) : (arg2 + 6);
    }
    if (var_t3 != 0x700) {
        if (var_t3 < 0x701) {
            if (var_t3 != 0x300) {
                if (var_t3 < 0x301) {
                    switch (var_t3)
                        ;
                    goto block_232;
                }
                if (var_t3 != 0x400) {
                    var_a2 = (s32) sp80;
                    if (var_t3 != 0x500) {
                        scePrintf(STR_003FE150, (u32) sp88, var_a2, temp_a3);
                        goto block_232;
                    }
                    if (var_a2 != var_s7) {
                        scePrintf(&D_003FE0F0, (u32) var_a2, (s32) var_s7, temp_a3);
                        loop_152:
                        goto loop_152;
                    }
                    if (temp_v1 != temp_a0_2) {
                        if (((s32) sp7C) < ((s32) var_s7)) {
                            var_lo_2 = ((s32) var_s7) / ((s32) sp7C);
                            var_s7 = sp7C;
                            goto block_158;
                        }
                        if (((s32) var_s7) < ((s32) sp7C)) {
                            var_lo_2 = ((s32) sp7C) / ((s32) var_s7);
                            sp7C = var_s7;
                            block_158:
                            var_s5 = var_lo_2;
                        }
                    }
                    if (var_s5 != 0) {
                        var_a2_2 = var_s7 * sp7C;
                        do {
                            var_s3 = 0;
                            if (var_a2_2 > 0) {
                                sp90 = var_s5 - 1;
                                var_s1 = 0;
                                do {
                                    var_t0 = 1;
                                    var_a3 = 2;
                                    loop_164:
                                    if (var_t5 >= ((u32) sp74)) {
                                        if (var_s1 == 0) {
                                            spA0 = var_a2_2;
                                            spB0 = var_a3;
                                            spC0 = var_t0;
                                            sp110 = var_t5;
                                            var_s4 = pvrTwiddleToLinear(var_s3, var_s7, var_a2_2, var_a3);
                                        }
                                        if (var_s1 != var_t0) {
                                            if (var_s1 < 2) {
                                                if (var_s1 == 0) {
                                                    ;
                                                }
                                            } else
                                                if (var_s1 != var_a3) {
                                                if (var_s1 != 3) {
                                                } else {
                                                    temp_a0_3 = *var_s2;
                                                    var_s2 += 1;
                                                    temp_v0 = var_s6 + (((s32) ((var_s4 + var_s7) + 1)) >> 1);
                                                    *temp_v0 |= temp_a0_3 & 0xF0;
                                                }
                                            } else {
                                                temp_a0_4 = var_s6 + (((s32) (var_s4 + 1)) >> 1);
                                                *temp_a0_4 |= ((*var_s2) & 0xF) * 0x10;
                                            }
                                        } else {
                                            temp_v1_2 = *var_s2;
                                            var_s2 += 1;
                                            ;
                                        }
                                    } else
                                        if (var_s1 & 1) {
                                        var_s2 += 1;
                                        var_t5 += 1;
                                    }
                                    var_s1 += 1;
                                    if (var_s1 < 4) {
                                        goto loop_164;
                                    }
                                    var_s3 += 4;
                                    var_s1 = 0;
                                }
                                while (var_s3 < var_a2_2);
                            } else {
                                sp90 = var_s5 - 1;
                            }
                            if ((*((u32 *) (((s8 *) arg0) + 0x10))) != ((u32) (*((s32 *) (((s8 *) arg0) + 0x14))))) {
                                var_v0 = ((u32) (*((s32 *) (((s8 *) arg0) + 0x14)))) >> 1;
                                if (((u32) (*((s32 *) (((s8 *) arg0) + 0x14)))) >= (*((u32 *) (((s8 *) arg0) + 0x10)))) {
                                    if ((*((u32 *) (((s8 *) arg0) + 0x10))) < ((u32) (*((s32 *) (((s8 *) arg0) + 0x14))))) {
                                        var_v0 = ((u32) ((*((u32 *) (((s8 *) arg0) + 0x10))) * (*((u32 *) (((s8 *) arg0) + 0x10))))) >> 1;
                                        goto block_190;
                                    }
                                } else {
                                    block_190:
                                    var_s6 += var_v0;
                                }
                            }
                            var_s5 = sp90;
                        }
                        while (var_s5 != 0);
                    }
                    return 1;
                }
                goto block_131;
            }
            goto block_132;
        }
        switch (var_t3) {
            case 0x1200:
            case 0x200:
                spD0 = var_t1;
                spE0 = var_t2;
                spF0 = (s64) var_t3;
                sp110 = 0;
                var_t5 = 0;
                temp_s2 = var_s2 + (*(sp + (pvrLog2(*((u32 *) (((s8 *) arg0) + 0x10)), *((s32 *) (((s8 *) (&D_003FE090)) + 0x28)), &D_003FE090, *((s64 *) (((s8 *) (&D_003FE090)) + 0x18)), *((s64 *) (((s8 *) (&D_003FE090)) + 0)), *((s64 *) (((s8 *) (&D_003FE090)) + 8)), *((s64 *) (((s8 *) (&D_003FE090)) + 0x10)), *((s64 *) (((s8 *) (&D_003FE090)) + 0x18)), *((s64 *) (((s8 *) (&D_003FE090)) + 0x20)), *((s32 *) (((s8 *) (&D_003FE090)) + 0x28))) * 4)));
                var_s2 = ((sp88 ^ 0x1200) == 0) ? (temp_s2 + 4) : (temp_s2);
            case 0x900:
            case 0xD00:
            case 0x100:
                if (var_s5 != 0) {
                var_t4 = 0;
                var_t6 = 2;
                temp_s4 = ((s32) var_s7) >> 1;
                sp8C = sp78 & 0xFF;
                do {
                    var_s1_2 = 0;
                    if (((s32) sp7C) > 0) {
                        sp90 = var_s5 - 1;
                        do {
                            var_s3_2 = 0;
                            if (sp80 != 0) {
                                var_s5_2 = var_s1_2 + 2;
                                sp94 = sp78 & 0xFF;
                                do {
                                    if (sp94 != 6) {
                                        spE0 = var_t2;
                                        spF0 = (s64) var_t3;
                                        sp100 = var_t4;
                                        sp110 = var_t5;
                                        sp120 = var_t6;
                                        pvrUnpackColor16(*((u16 *) (((s8 *) var_s2) + 0)), &sp30, &sp31, &sp32);
                                        var_t6 = sp120;
                                        var_t5 = sp110;
                                        var_t4 = sp100;
                                        var_t1 = ((sp88 ^ 0x900) == 0) ? (4) : (8);
                                        var_t3 = (s32) spF0;
                                        var_t2 = spE0;
                                    } else {
                                        var_t1 = 0x10;
                                        sp32 = (u8) (*((u16 *) (((s8 *) var_s2) + 0)));
                                        sp31 = *((u8 *) (((s8 *) var_s2) + 1));
                                        sp30 = *((u8 *) (((s8 *) var_s2) + 2));
                                        sp33 = (u8) (((u8) (*((u8 *) (((s8 *) var_s2) + 3)))) >> 1);
                                    }
                                    var_s2 += var_t1;
                                    if (var_t5 >= ((u32) sp74)) {
                                        if (sp88 != 0x900) {
                                            switch (var_t3) {
                                                case 0x1200:
                                                case 0x100:
                                                case 0x200:
                                                    if (sp84 != 0) {
                                                    if (sp84 != var_t6) {
                                                    } else
                                                        if (var_t4 == 1) {
                                                        temp_v1_3 = (((sp32 << 7) & 0x7C00) | ((sp31 * 4) & 0x3E0)) | (sp30 >> 3);
                                                        ;
                                                    } else {
                                                        var_v0_2 = var_s1_2 * temp_s4;
                                                        if (1 == 0) {
                                                            if (var_t4 != sp84) {
                                                                if (var_t4 != 3) {
                                                                } else {
                                                                    temp_v1_4 = (((sp32 << 7) & 0x7C00) | ((sp31 * 4) & 0x3E0)) | (sp30 >> 3);
                                                                    *((s16 *) (((s8 *) ((var_s7 * 2) + var_t2)) + 2)) = (s16) ((sp33 == 0) ? (temp_v1_4) : (temp_v1_4 | 0x8000));
                                                                }
                                                            } else {
                                                                block_96:
                                                                temp_v1_5 = (((sp32 << 7) & 0x7C00) | ((sp31 * 4) & 0x3E0)) | (sp30 >> 3);
                                                                *((s16 *) (((s8 *) var_t2) + 2)) = (s16) ((sp33 == 0) ? (temp_v1_5) : (temp_v1_5 | 0x8000));
                                                            }
                                                        } else {
                                                            var_a1 = (u32) temp_s4;
                                                            spD0 = var_t1;
                                                            block_93:
                                                            spF0 = (s64) var_t3;
                                                            sp100 = var_t4;
                                                            sp110 = var_t5;
                                                            sp120 = var_t6;
                                                            var_t2 = var_s6;
                                                            var_t2 += pvrTwiddleToLinear(((s32) (var_v0_2 + var_s3_2)) >> 1, var_a1, (s64) sp88) * 2;
                                                            temp_v1_6 = (((sp32 << 7) & 0x7C00) | ((sp31 * 4) & 0x3E0)) | (sp30 >> 3);
                                                            ;
                                                            var_t1 = spD0;
                                                            goto block_94;
                                                        }
                                                    }
                                                } else
                                                    if (var_t4 != 1) {
                                                    if (1 != 0) {
                                                        spD0 = var_t1;
                                                        spE0 = var_t2;
                                                        spF0 = (s64) var_t3;
                                                        sp100 = var_t4;
                                                        sp110 = var_t5;
                                                        sp120 = var_t6;
                                                        var_s0 = var_s6 + (pvrTwiddleToLinear(((s32) ((var_s1_2 * temp_s4) + var_s3_2)) >> 1, (u32) temp_s4, (s64) sp88, (s64) sp84) * 4);
                                                        *((u8 *) (((s8 *) var_s0) + 0)) = sp30;
                                                        *((u8 *) (((s8 *) var_s0) + 1)) = sp31;
                                                        *((u8 *) (((s8 *) var_s0) + 2)) = sp32;
                                                        *((u8 *) (((s8 *) var_s0) + 3)) = sp33;
                                                        block_94:
                                                        var_t3 = (s32) spF0;
                                                        var_t4 = sp100;
                                                        var_t5 = sp110;
                                                        var_t6 = sp120;
                                                    } else
                                                        if (var_t4 != var_t6) {
                                                        if (var_t4 != 3) {
                                                        } else {
                                                            var_a0 = (var_s7 + 1) * 4;
                                                            goto block_59;
                                                        }
                                                    } else {
                                                        block_82:
                                                        *((u8 *) (((s8 *) var_s0) + 4)) = sp30;
                                                        *((u8 *) (((s8 *) var_s0) + 5)) = sp31;
                                                        *((u8 *) (((s8 *) var_s0) + 6)) = sp32;
                                                        *((u8 *) (((s8 *) var_s0) + 7)) = sp33;
                                                    }
                                                } else {
                                                    var_a0 = var_s7 * 4;
                                                    block_59:
                                                    temp_a0_5 = var_s0 + var_a0;
                                                    *((u8 *) (((s8 *) temp_a0_5) + 0)) = sp30;
                                                    *((u8 *) (((s8 *) temp_a0_5) + 1)) = sp31;
                                                    *((u8 *) (((s8 *) temp_a0_5) + 2)) = sp32;
                                                    *((u8 *) (((s8 *) temp_a0_5) + 3)) = sp33;
                                                }
                                                    break;
                                                case 0xD00:
                                                    if (sp84 != 0) {
                                                    if (sp84 != var_t6) {
                                                    } else {
                                                        if (var_t4 == 1) {
                                                            temp_v1_7 = (((sp32 << 7) & 0x7C00) | ((sp31 * 4) & 0x3E0)) | (sp30 >> 3);
                                                            var_v0_3 = (sp33 == 0) ? (temp_v1_7) : (temp_v1_7 | 0x8000);
                                                            var_a0_2 = ((*((u32 *) (((s8 *) arg0) + 0x10))) * 2) + var_t2;
                                                            goto block_105;
                                                        }
                                                        var_v0_2 = var_s1_2 * temp_s4;
                                                        if (1 == 0) {
                                                            if (var_t4 != sp84) {
                                                                if (var_t4 != 3) {
                                                                } else {
                                                                    temp_v1_8 = (((sp32 << 7) & 0x7C00) | ((sp31 * 4) & 0x3E0)) | (sp30 >> 3);
                                                                    *((s16 *) (((s8 *) (((*((u32 *) (((s8 *) arg0) + 0x10))) * 2) + var_t2)) + 2)) = (s16) ((sp33 == 0) ? (temp_v1_8) : (temp_v1_8 | 0x8000));
                                                                }
                                                            } else {
                                                                goto block_96;
                                                            }
                                                        } else {
                                                            spD0 = var_t1;
                                                            var_a1 = ((u32) (*((u32 *) (((s8 *) arg0) + 0x10)))) >> 1;
                                                            goto block_93;
                                                        }
                                                    }
                                                } else {
                                                    if (var_t4 == 1) {
                                                        ;
                                                        *((u8 *) (((s8 *) (var_s0 + ((*((u32 *) (((s8 *) arg0) + 0x10))) * 4))) + 1)) = sp31;
                                                        *((u8 *) (((s8 *) (var_s0 + ((*((u32 *) (((s8 *) arg0) + 0x10))) * 4))) + 2)) = sp32;
                                                        var_v1 = *((u32 *) (((s8 *) arg0) + 0x10));
                                                        goto block_84;
                                                    }
                                                    if (1 == 0) {
                                                        if (var_t4 != var_t6) {
                                                            if (var_t4 != 3) {
                                                            } else {
                                                                ;
                                                                *((u8 *) (((s8 *) (var_s0 + (((*((u32 *) (((s8 *) arg0) + 0x10))) + 1) * 4))) + 1)) = sp31;
                                                                *((u8 *) (((s8 *) (var_s0 + (((*((u32 *) (((s8 *) arg0) + 0x10))) + 1) * 4))) + 2)) = sp32;
                                                                var_v1 = (*((u32 *) (((s8 *) arg0) + 0x10))) + 1;
                                                                block_84:
                                                                *((u8 *) (((s8 *) (var_s0 + (var_v1 * 4))) + 3)) = sp33;
                                                            }
                                                        } else {
                                                            goto block_82;
                                                        }
                                                    } else {
                                                        spD0 = var_t1;
                                                        spE0 = var_t2;
                                                        spF0 = (s64) var_t3;
                                                        sp100 = var_t4;
                                                        sp110 = var_t5;
                                                        sp120 = var_t6;
                                                        var_s0 = var_s6 + (pvrTwiddleToLinear(((s32) ((var_s1_2 * temp_s4) + var_s3_2)) >> 1, ((u32) (*((u32 *) (((s8 *) arg0) + 0x10)))) >> 1, (s64) sp88) * 4);
                                                        *((u8 *) (((s8 *) var_s0) + 0)) = sp30;
                                                        *((u8 *) (((s8 *) var_s0) + 1)) = sp31;
                                                        *((u8 *) (((s8 *) var_s0) + 2)) = sp32;
                                                        *((u8 *) (((s8 *) var_s0) + 3)) = sp33;
                                                        goto block_94;
                                                    }
                                                }
                                                    break;
                                            }
                                        } else
                                            if (sp84 == 0) {
                                            var_s0 = var_s6 + ((((s32) ((var_s1_2 * temp_s4) + var_s3_2)) >> 1) * 4);
                                            *((u8 *) (((s8 *) var_s0) + 0)) = sp30;
                                            *((u8 *) (((s8 *) var_s0) + 1)) = sp31;
                                            *((u8 *) (((s8 *) var_s0) + 2)) = sp32;
                                            *((u8 *) (((s8 *) var_s0) + 3)) = sp33;
                                        } else
                                            if (sp84 != var_t6) {
                                        } else {
                                            var_a0_2 = ((((s32) ((var_s1_2 * temp_s4) + var_s3_2)) >> 1) * 2) + var_s6;
                                            temp_v1_9 = (((sp32 << 7) & 0x7C00) | ((sp31 * 4) & 0x3E0)) | (sp30 >> 3);
                                            var_v0_3 = (sp33 == 0) ? (temp_v1_9) : (temp_v1_9 | 0x8000);
                                            block_105:
                                            *var_a0_2 = var_v0_3;
                                        }
                                    }
                                    var_s3_2 += 2;
                                    var_t5 += var_t1;
                                }
                                while (var_s3_2 < sp80);
                            } else {
                                var_s5_2 = var_s1_2 + 2;
                            }
                            if (sp80 != var_s7) {
                                temp_v0_2 = var_t1 * (((u32) (var_s7 - sp80)) >> 1);
                                var_t5 += temp_v0_2;
                                var_s2 += temp_v0_2;
                            }
                            var_t1 = 0;
                            if (sp88 == 0x900) {
                                var_t1 = var_s7 * 2;
                                if (sp8C == 6) {
                                    var_t1 = var_s7 * 4;
                                }
                            }
                            var_s1_2 = var_s5_2;
                            var_s2 += var_t1;
                            var_t5 += var_t1;
                        }
                        while (var_s1_2 < ((s32) sp7C));
                    } else {
                        sp90 = var_s5 - 1;
                    }
                    var_s5 = sp90;
                    if (sp88 == 0xD00) {
                        temp_a0_6 = *((u32 *) (((s8 *) arg0) + 0x10));
                        temp_v1_10 = *((s32 *) (((s8 *) arg0) + 0x14));
                        if (((u32) temp_v1_10) < temp_a0_6) {
                            var_v0_4 = ((u32) temp_v1_10) >> 1;
                            if (sp8C == 6) {
                                var_v0_5 = var_v0_4 * 4;
                            } else {
                                goto block_126;
                            }
                            goto block_127;
                        }
                        if (temp_a0_6 < ((u32) temp_v1_10)) {
                            temp_v0_3 = temp_a0_6 >> 1;
                            if (sp8C == 6) {
                                var_v0_5 = (temp_v0_3 * temp_v0_3) * 4;
                            } else {
                                var_v0_4 = temp_v0_3 * temp_v0_3;
                                block_126:
                                var_v0_5 = var_v0_4 * 2;
                            }
                            block_127:
                            var_s6 += var_v0_5;
                        }
                        var_s5 = sp90;
                    }
                }
                while (var_s5 != 0);
            }
                break;
            case 0x1100:
                block_131:
            sp40 = *((s64 *) (((s8 *) (&D_003FE0C0)) + 0));
                sp48 = *((s64 *) (((s8 *) (&D_003FE0C0)) + 8));
                sp50 = *((s64 *) (((s8 *) (&D_003FE0C0)) + 0x10));
                sp58 = *((s64 *) (((s8 *) (&D_003FE0C0)) + 0x18));
                sp60 = *((s64 *) (((s8 *) (&D_003FE0C0)) + 0x20));
                sp68 = *((s64 *) (((s8 *) (&D_003FE0C0)) + 0x28));
                sp110 = 0;
                var_t5 = 0;
                var_s2 += *((&sp40) + (pvrLog2(*((u32 *) (((s8 *) arg0) + 0x10)), (s32) (*((s64 *) (((s8 *) (&D_003FE0C0)) + 0x20))), (s32 *) (*((s64 *) (((s8 *) (&D_003FE0C0)) + 0x28))), (s64) (&D_003FE0C0)) * 4));
            case 0x1000:
                block_132:
            var_s1_3 = 0;
                if (((s32) sp7C) > 0) {
                temp_s4_2 = ((s32) var_s7) >> 1;
                temp_fp = ((u32) (var_s7 - sp80)) >> 1;
                do {
                    var_s3_3 = 0;
                    if (sp80 != 0) {
                        var_s5_3 = var_s1_3 + 2;
                        do {
                            if (var_t5 >= ((u32) sp74)) {
                                sp110 = var_t5;
                                ;
                                var_t5 = sp110;
                                switch (sp84) {
                                    case 0:
                                        temp_s0 = var_s6 + (pvrTwiddleToLinear(((s32) ((var_s1_3 * temp_s4_2) + var_s3_3)) >> 1, (u32) temp_s4_2) * 4);
                                        *((u8 *) (((s8 *) temp_s0) + 0)) = sp30;
                                        *((u8 *) (((s8 *) temp_s0) + 1)) = sp31;
                                        *((u8 *) (((s8 *) temp_s0) + 2)) = sp32;
                                        *((u8 *) (((s8 *) temp_s0) + 3)) = sp33;
                                        block_142:
                                    var_t5 = sp110;
                                        break;
                                    case 2:
                                        temp_a0_7 = (((sp32 << 7) & 0x7C00) | ((sp31 * 4) & 0x3E0)) | (sp30 >> 3);
                                        ;
                                        goto block_142;
                                }
                            }
                            var_s3_3 += 2;
                            var_s2 += 1;
                            var_t5 += 1;
                        }
                        while (var_s3_3 < sp80);
                    } else {
                        var_s5_3 = var_s1_3 + 2;
                    }
                    if (sp80 != var_s7) {
                        var_s2 += temp_fp;
                        var_t5 += temp_fp;
                    }
                    var_s1_3 = var_s5_3;
                }
                while (var_s1_3 < ((s32) sp7C));
            }
                break;
        }
        goto block_232;
    }
    if (sp80 != var_s7) {
        scePrintf(&D_003FE120, sp80, (s32) var_s7, temp_a3);
        loop_195:
        goto loop_195;
    }
    if (temp_v1 != temp_a0_2) {
        if (((s32) sp7C) < ((s32) var_s7)) {
            var_lo_3 = ((s32) var_s7) / ((s32) sp7C);
            var_s7 = sp7C;
            goto block_201;
        }
        if (((s32) var_s7) < ((s32) sp7C)) {
            var_lo_3 = ((s32) sp7C) / ((s32) var_s7);
            sp7C = var_s7;
            block_201:
            var_s5 = var_lo_3;
        }
    }
    if (var_s5 != 0) {
        var_a2_3 = var_s7 * sp7C;
        do {
            var_s3_4 = 0;
            if (var_a2_3 > 0) {
                sp90 = var_s5 - 1;
                var_s1_4 = 0;
                do {
                    var_t0_2 = 2;
                    var_a3_2 = 1;
                    loop_207:
                    if (var_t5 >= ((u32) sp74)) {
                        if (var_s1_4 == 0) {
                            spA0 = var_a2_3;
                            spB0 = var_a3_2;
                            spC0 = var_t0_2;
                            sp110 = var_t5;
                            var_s4 = pvrTwiddleToLinear(var_s3_4, var_s7, var_a2_3, var_a3_2);
                            ;
                        } else
                            if (var_s1_4 != var_t0_2) {
                            if (var_s1_4 < 3) {
                                if (var_s1_4 != var_a3_2) {
                                } else {
                                    ;
                                }
                            } else
                                if (var_s1_4 != 3) {
                            } else {
                                var_v0_6 = var_s6 + (var_s7 + var_s4);
                                goto block_219;
                            }
                        } else {
                            var_v0_6 = var_s6 + var_s4;
                            block_219:
                            *((u8 *) (((s8 *) var_v0_6) + 1)) = *var_s2;
                        }
                    }
                    var_s1_4 += 1;
                    var_s2 += 1;
                    var_t5 += 1;
                    if (var_s1_4 < 4) {
                        goto loop_207;
                    }
                    var_s3_4 += 4;
                    var_s1_4 = 0;
                }
                while (var_s3_4 < var_a2_3);
            } else {
                sp90 = var_s5 - 1;
            }
            if ((*((u32 *) (((s8 *) arg0) + 0x10))) != ((u32) (*((s32 *) (((s8 *) arg0) + 0x14))))) {
                if (((u32) (*((s32 *) (((s8 *) arg0) + 0x14)))) < (*((u32 *) (((s8 *) arg0) + 0x10)))) {
                    var_s6 += (u32) (*((s32 *) (((s8 *) arg0) + 0x14)));
                } else
                    if ((*((u32 *) (((s8 *) arg0) + 0x10))) < ((u32) (*((s32 *) (((s8 *) arg0) + 0x14))))) {
                    var_s6 += (*((u32 *) (((s8 *) arg0) + 0x10))) * (*((u32 *) (((s8 *) arg0) + 0x10)));
                }
            }
            var_s5 = sp90;
        }
        while (var_s5 != 0);
    } else {
        block_232:
        ;
        ;
    }
    return 1;
}
