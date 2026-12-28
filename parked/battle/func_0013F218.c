/* Parked: score 12002. m2c draft made to compile (levers only), not yet worked on by hand. */
#include "common.h"

extern s32 D_00161808;
extern s32 D_00164AD8;
extern s32 D_00164F50;
extern s32 D_00169260;
extern s32 D_001692B0;
extern u8 *gItems;
extern s32 BattleFree();
extern s32 SePlay();
extern s32 TextRender();
extern s32 TextWidth();
extern s32 func_0013EE38();
extern s32 func_0014A520();
extern void *D_001703C0;
extern s32 (*D_001008AC)();
extern void *D_001703C8;
extern s32 D_00170004;
extern s32 (*D_00100A14)();

void func_0013F218(void) {
    s32 *var_s0_3;
    s32 *temp_a0_9;
    s32 *temp_a1_13;
    s32 *temp_a3;
    s32 temp_a0_11;
    s32 temp_a0_12;
    s32 temp_a0_13;
    s32 temp_a0_14;
    s32 temp_a1;
    s32 temp_a1_11;
    s32 temp_a1_14;
    s32 temp_a1_15;
    s32 temp_a1_3;
    s32 temp_a1_5;
    s32 temp_a1_7;
    s32 temp_a1_9;
    s32 temp_a2;
    s32 temp_s0;
    s32 temp_s0_2;
    s32 temp_s0_3;
    s32 temp_s0_4;
    s32 temp_s1;
    s32 temp_s1_2;
    s32 temp_t0;
    s32 temp_t1_2;
    s32 temp_v0_8;
    s32 temp_v0_9;
    s32 temp_v1;
    s32 temp_v1_10;
    s32 temp_v1_2;
    s32 var_a0;
    s32 var_s0;
    s32 var_s0_2;
    s32 var_s1;
    s8 *temp_v1_3;
    s8 *temp_v1_4;
    s8 *temp_v1_5;
    s8 *temp_v1_6;
    s8 *temp_v1_7;
    s8 *temp_v1_8;
    s8 temp_v0;
    s8 temp_v0_2;
    s8 temp_v0_3;
    s8 temp_v0_4;
    s8 temp_v0_5;
    s8 temp_v0_6;
    s8 temp_v0_7;
    u8 *temp_a0_2;
    u8 *temp_a1_10;
    u8 *temp_a1_12;
    u8 *temp_a1_2;
    u8 *temp_a1_4;
    u8 *temp_a1_6;
    u8 *temp_a1_8;
    u8 *temp_v1_9;
    u8 *temp_a0;
    u8 *temp_a0_10;
    u8 *temp_a0_3;
    u8 *temp_a0_4;
    u8 *temp_a0_5;
    u8 *temp_a0_6;
    u8 *temp_a0_7;
    u8 *temp_a0_8;
    u8 *temp_a3_2;
    u8 *temp_a3_3;
    u8 *temp_s2;
    u8 *temp_s4;
    u8 *temp_t1;
    u8 *var_a1;
    u8 *var_a2;
    temp_s2 = D_001703C0;
    temp_v1 = *((s32 *) (((u8 *) temp_s2) + 0));
    if (temp_v1 == 0xFF) {
        D_001008AC(temp_s2 + 0x38);
        D_001008AC(temp_s2 + 0x40);
        D_001008AC(temp_s2 + 0x48);
        if ((*((s32 *) (((u8 *) temp_s2) + 4))) <= 0) {
            var_s0 = -1;
        } else
            if (D_001703C8 == 0) {
            temp_a0 = ((void **) 0x170000) + 0x1C;
            temp_t1 = temp_s2 + 0x180;
            temp_a3 = *((s32 **) (((u8 *) temp_s2) + 0x10));
            temp_t0 = *((s32 *) (((u8 *) temp_t1) + ((*((D_00170004 * 4) + temp_a0)) * 4)));
            *((s32 *) (((u8 *) temp_a3) + 0x78)) = temp_t0;
            temp_v1_2 = D_00170004;
            if (((u32) (temp_v1_2 - 2)) < 2U) {
                temp_t1_2 = *((s32 *) (((u8 *) temp_t1) + ((*((temp_v1_2 * 4) + temp_a0)) * 4)));
                temp_a3_2 = temp_a3 + 0x124;
                temp_a0_2 = temp_t1_2 + ((&D_00164F50) + 0x24);
                *temp_a0_2 -= 1;
                temp_v0 = (*((u8 *) (((u8 *) ((temp_t1_2 * 0x50) + gItems)) + 0x3A))) - 4;
                var_s0 = 3;
                switch (temp_v0) {
                    case 0:
                        temp_a1 = *((s32 *) (((u8 *) temp_a3_2) + 0x3C));
                        if (temp_a1 > 0) {
                        temp_a0_3 = (&D_00164F50) + 0x24;
                        temp_a1_2 = temp_a1 + temp_a0_3;
                        *temp_a1_2 += 1;
                        temp_v1_3 = (*((s32 *) (((u8 *) temp_a3_2) + 0x3C))) + temp_a0_3;
                        temp_v0_2 = *temp_v1_3;
                        if (temp_v0_2 < 0) {
                            *temp_v1_3 = 0;
                            goto block_14;
                        }
                        if (temp_v0_2 < 0x64) {
                            *((s32 *) (((u8 *) temp_a3_2) + 0x3C)) = temp_t1_2;
                        } else {
                            *temp_v1_3 = 0x63;
                            goto block_14;
                        }
                    } else {
                        block_14:
                        *((s32 *) (((u8 *) temp_a3_2) + 0x3C)) = temp_t1_2;
                    }
                        break;
                    case 1:
                        temp_a1_3 = *((s32 *) (((u8 *) temp_a3_2) + 0x40));
                        if (temp_a1_3 > 0) {
                        temp_a0_4 = ((&D_00164F50) + 0x4F50) + 0x24;
                        temp_a1_4 = temp_a1_3 + temp_a0_4;
                        *temp_a1_4 += 1;
                        temp_v1_4 = (*((s32 *) (((u8 *) temp_a3_2) + 0x40))) + temp_a0_4;
                        temp_v0_3 = *temp_v1_4;
                        if (temp_v0_3 < 0) {
                            *temp_v1_4 = 0;
                            goto block_22;
                        }
                        if (temp_v0_3 < 0x64) {
                            *((s32 *) (((u8 *) temp_a3_2) + 0x40)) = temp_t1_2;
                        } else {
                            *temp_v1_4 = 0x63;
                            goto block_22;
                        }
                    } else {
                        block_22:
                        *((s32 *) (((u8 *) temp_a3_2) + 0x40)) = temp_t1_2;
                    }
                        break;
                    case 2:
                        temp_a1_5 = *((s32 *) (((u8 *) temp_a3_2) + 0x44));
                        if (temp_a1_5 > 0) {
                        temp_a0_5 = ((&D_00164F50) + 0x4F50) + 0x24;
                        temp_a1_6 = temp_a1_5 + temp_a0_5;
                        *temp_a1_6 += 1;
                        temp_v1_5 = (*((s32 *) (((u8 *) temp_a3_2) + 0x44))) + temp_a0_5;
                        temp_v0_4 = *temp_v1_5;
                        if (temp_v0_4 < 0) {
                            *temp_v1_5 = 0;
                            goto block_30;
                        }
                        if (temp_v0_4 < 0x64) {
                            *((s32 *) (((u8 *) temp_a3_2) + 0x44)) = temp_t1_2;
                        } else {
                            *temp_v1_5 = 0x63;
                            goto block_30;
                        }
                    } else {
                        block_30:
                        *((s32 *) (((u8 *) temp_a3_2) + 0x44)) = temp_t1_2;
                    }
                        break;
                    case 3:
                        temp_a1_7 = *((s32 *) (((u8 *) temp_a3_2) + 0x48));
                        if (temp_a1_7 > 0) {
                        temp_a0_6 = ((&D_00164F50) + 0x4F50) + 0x24;
                        temp_a1_8 = temp_a1_7 + temp_a0_6;
                        *temp_a1_8 += 1;
                        temp_v1_6 = (*((s32 *) (((u8 *) temp_a3_2) + 0x48))) + temp_a0_6;
                        temp_v0_5 = *temp_v1_6;
                        if (temp_v0_5 < 0) {
                            *temp_v1_6 = 0;
                            goto block_38;
                        }
                        if (temp_v0_5 < 0x64) {
                            *((s32 *) (((u8 *) temp_a3_2) + 0x48)) = temp_t1_2;
                        } else {
                            *temp_v1_6 = 0x63;
                            goto block_38;
                        }
                    } else {
                        block_38:
                        *((s32 *) (((u8 *) temp_a3_2) + 0x48)) = temp_t1_2;
                    }
                        break;
                    case 4:
                        temp_a1_9 = *((s32 *) (((u8 *) temp_a3_2) + 0x4C));
                        if (temp_a1_9 > 0) {
                        temp_a0_7 = ((&D_00164F50) + 0x4F50) + 0x24;
                        temp_a1_10 = temp_a1_9 + temp_a0_7;
                        *temp_a1_10 += 1;
                        temp_v1_7 = (*((s32 *) (((u8 *) temp_a3_2) + 0x4C))) + temp_a0_7;
                        temp_v0_6 = *temp_v1_7;
                        if (temp_v0_6 < 0) {
                            *temp_v1_7 = 0;
                            goto block_46;
                        }
                        if (temp_v0_6 < 0x64) {
                            *((s32 *) (((u8 *) temp_a3_2) + 0x4C)) = temp_t1_2;
                        } else {
                            *temp_v1_7 = 0x63;
                            goto block_46;
                        }
                    } else {
                        block_46:
                        *((s32 *) (((u8 *) temp_a3_2) + 0x4C)) = temp_t1_2;
                    }
                        break;
                    case 5:
                        temp_a1_11 = *((s32 *) (((u8 *) temp_a3_2) + 0x50));
                        if (temp_a1_11 > 0) {
                        temp_a0_8 = ((&D_00164F50) + 0x4F50) + 0x24;
                        temp_a1_12 = temp_a1_11 + temp_a0_8;
                        *temp_a1_12 += 1;
                        temp_v1_8 = (*((s32 *) (((u8 *) temp_a3_2) + 0x50))) + temp_a0_8;
                        temp_v0_7 = *temp_v1_8;
                        if (temp_v0_7 < 0) {
                            *temp_v1_8 = 0;
                        } else
                            if (temp_v0_7 >= 0x64) {
                            *temp_v1_8 = 0x63;
                        }
                    }
                        *((s32 *) (((u8 *) temp_a3_2) + 0x50)) = temp_t1_2;
                        break;
                }
                func_0014A520(*((s32 **) (((u8 *) temp_s2) + 0x10)), temp_a3_2, *((void **) (((u8 *) (*((void **) (((u8 *) temp_a3) + 0x120)))) + 0x10)));
            } else {
                var_s0 = 2;
                if (temp_v1_2 < 4) {
                    temp_v1_9 = temp_t0 + ((&D_00164F50) + 0x24);
                    *temp_v1_9 -= 1;
                    temp_a0_9 = *((s32 **) (((u8 *) temp_s2) + 0x10));
                    *(((*((s32 *) (((u8 *) temp_a0_9) + 0))) * 4) + (&D_00164AD8)) = *((s32 *) (((u8 *) temp_a0_9) + 0x78));
                }
            }
        } else {
            temp_a0_10 = ((void **) 0x170000) + 0x1C;
            temp_a1_13 = *((s32 **) (((u8 *) temp_s2) + 0x10));
            var_s0 = 1;
            *((s32 *) (((u8 *) temp_a1_13) + 0x78)) = (s32) (*((s32 *) (((u8 *) (temp_s2 + ((*((D_00170004 * 4) + temp_a0_10)) * 4))) + 0x180)));
            *((s32 *) (((u8 *) temp_a1_13) + 0x7C)) = (s32) (*((s32 *) (((u8 *) (temp_s2 + ((*((D_00170004 * 4) + temp_a0_10)) * 4))) + 0x4A0)));
        }
        BattleFree(temp_s2);
        D_001703C0 = 0;
        return var_s0;
    }
    if (((u32) (temp_v1 - 0x10)) < 0x10U) {
        temp_v1_10 = *((s32 *) (((u8 *) temp_s2) + 0x7C0));
        if (temp_v1_10 > 0) {
            *((s32 *) (((u8 *) temp_s2) + 0x7C0)) = (s32) (temp_v1_10 - 1);
            return 0;
        }
        temp_a2 = D_00170004 * 4;
        var_s1 = *((s32 *) (((u8 *) temp_a2) + 0x17001C));
        var_s0_2 = *((s32 *) (((u8 *) temp_a2) + 0x170008));
        if ((*((s32 *) (((u8 *) (&D_00161808)) + 0x10))) & 0x30000) {
            if ((*((s32 *) (((u8 *) temp_s2) + 4))) >= 2) {
                SePlay(5, 0);
                temp_a3_3 = temp_s2 + 0x38;
                if ((*((s32 *) (((u8 *) (&D_00161808)) + 0x10))) & 0x20000) {
                    var_a2 = temp_s2 + 0x24;
                    do {
                        var_a1 = (void *) 0x170000;
                        temp_v0_8 = D_00170004 - 1;
                        D_00170004 = temp_v0_8;
                        if (temp_v0_8 < 0) {
                            D_00170004 = (s32) ((D_001703C8 == 0) ? (4) : (3));
                        }
                    }
                    while ((*(var_a2 + (D_00170004 * 4))) <= 0);
                } else {
                    var_a2 = D_001703C8;
                    var_a1 = temp_s2 + 0x24;
                    do {
                        temp_v0_9 = D_00170004 + 1;
                        D_00170004 = temp_v0_9;
                        if (var_a2 == 0) {
                            if (temp_v0_9 < 5) {
                            } else {
                                goto block_74;
                            }
                        } else
                            if (temp_v0_9 >= 4) {
                            block_74:
                            D_00170004 = 0;
                        }
                    }
                    while ((*(var_a1 + (D_00170004 * 4))) <= 0);
                }
                *((s32 *) (((u8 *) temp_s2) + 0)) = 0x30;
                *((f32 *) (((u8 *) temp_s2) + 0x138)) = 0.0f;
                *((f32 *) (((u8 *) temp_s2) + 0x164)) = 0.0f;
                D_00100A14(temp_a3_3, var_a1, var_a2, temp_a3_3);
                temp_a1_14 = (*((s32 *) (((u8 *) temp_s2) + 0x14))) ^ 1;
                *((s32 *) (((u8 *) temp_s2) + 0x14)) = temp_a1_14;
                temp_a0_11 = D_00170004;
                if (D_001703C8 == 0) {
                    var_a0 = temp_a0_11 * 0x14;
                    var_s0_3 = &D_001692B0;
                } else {
                    var_a0 = temp_a0_11 * 0x14;
                    var_s0_3 = &D_00169260;
                }
                TextRender(var_a0 + var_s0_3, temp_a1_14, 0x14);
                *((s32 *) (((u8 *) temp_s2) + 0x7C8)) = TextWidth((D_00170004 * 0x14) + var_s0_3, 0xC);
            }
        } else {
            if ((*((s32 *) (((u8 *) (&D_00161808)) + 0x10))) & 0x10) {
                if (var_s1 > 0) {
                    var_s1 -= 1;
                    if (var_s1 < var_s0_2) {
                        temp_s0 = var_s0_2 - 6;
                        var_s0_2 = (temp_s0 <= (-1)) ? (0) : (temp_s0);
                    }
                }
            } else
                if ((*((s32 *) (((u8 *) (&D_00161808)) + 0x10))) & 0x20) {
                temp_a0_12 = *((s32 *) (((u8 *) (temp_s2 + temp_a2)) + 0x24));
                if (var_s1 < (temp_a0_12 - 1)) {
                    var_s1 += 1;
                    if ((var_s0_2 + 5) < var_s1) {
                        temp_s0_2 = var_s0_2 + 6;
                        var_s0_2 = (temp_s0_2 >= temp_a0_12) ? (temp_s0_2 - 6) : (temp_s0_2);
                    }
                }
            } else
                if ((*((s32 *) (((u8 *) (&D_00161808)) + 0x10))) & 0x40) {
                if (var_s1 > 0) {
                    temp_s1 = var_s1 - 6;
                    temp_s0_3 = var_s0_2 - 6;
                    var_s1 = (temp_s1 <= (-1)) ? (0) : (temp_s1);
                    var_s0_2 = (temp_s0_3 <= (-1)) ? (0) : (temp_s0_3);
                }
            } else
                if ((*((s32 *) (((u8 *) (&D_00161808)) + 0x10))) & 0x80) {
                temp_a0_13 = *((s32 *) (((u8 *) (temp_s2 + temp_a2)) + 0x24));
                temp_a1_15 = temp_a0_13 - 1;
                if (var_s1 < temp_a1_15) {
                    temp_s0_4 = var_s0_2 + 6;
                    temp_s1_2 = var_s1 + 6;
                    var_s1 = (temp_s1_2 >= temp_a0_13) ? (temp_a1_15) : (temp_s1_2);
                    var_s0_2 = (temp_s0_4 >= temp_a0_13) ? (temp_s0_4 - 6) : (temp_s0_4);
                }
            }
            temp_s4 = ((void *) 0x170000) + 0x1C;
            if (var_s1 != (*((D_00170004 * 4) + temp_s4))) {
                SePlay(1, 0);
                *((D_00170004 * 4) + temp_s4) = var_s1;
                *((s32 *) (((u8 *) (D_00170004 * 4)) + 0x170008)) = var_s0_2;
                func_0013EE38();
                *((s32 *) (((u8 *) temp_s2) + 0x1C)) = 0;
                *((s32 *) (((u8 *) temp_s2) + 0x20)) = 0;
            }
            if ((*((s32 *) (((u8 *) (&D_00161808)) + 0x10))) & 6) {
                if ((*((s32 *) (((u8 *) (&D_00161808)) + 0x10))) & 2) {
                    SePlay(3, 0);
                    *((s32 *) (((u8 *) temp_s2) + 4)) = 0;
                    goto block_105;
                }
                temp_a0_14 = D_00170004 * 4;
                if (((*((s32 *) (((u8 *) (temp_s2 + temp_a0_14)) + 0x24))) == 0) || ((*((s32 *) (((u8 *) (temp_s2 + ((*(temp_a0_14 + temp_s4)) * 4))) + 0x4A0))) & 0x100)) {
                    SePlay(8, 0);
                } else {
                    SePlay(2, 0);
                    block_105:
                    *((s32 *) (((u8 *) temp_s2) + 0)) = 0x20;
                }
            }
        }
        return 0;
    }
    return 0;
}
