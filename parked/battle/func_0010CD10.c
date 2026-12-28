/* Parked: score 8428. m2c's draft made to compile; not worked over yet. */
#include "common.h"

extern s32 D_00161B18;
extern s32 D_00164EC8;
extern s32 gItems;
extern s32 D_00164ECC;
extern u8 *gPartyMoves;

s32 func_0010CD10(void *arg0) {
    f32 saved_reg_f20;
    s32 saved_reg_s6;
    u8 sp[96];
    f32 spC;
    s32 sp10;
    f32 sp14;
    f32 sp20;
    s32 sp24;
    f32 sp28;
    f32 sp30;
    s32 sp34;
    f32 sp38;
    f32 sp40;
    s32 sp44;
    f32 sp48;
    f32 sp50;
    s32 sp54;
    f32 sp58;
    f32 temp_f0;
    f32 temp_f0_2;
    f32 temp_f0_3;
    f32 temp_f12;
    f32 temp_f12_2;
    f32 temp_f12_3;
    f32 temp_f2;
    f32 temp_f3;
    f32 var_f20;
    s32 temp_a2;
    s32 temp_v0;
    s32 temp_v0_2;
    s32 temp_v0_3;
    s32 temp_v0_4;
    s32 temp_v1;
    s32 var_s1;
    s32 var_s1_2;
    s32 var_s1_3;
    s32 var_s1_4;
    s32 var_s1_5;
    s32 var_s1_6;
    s32 var_s4;
    s32 var_s5;
    s32 var_v0;
    s8 temp_a1_2;
    s8 temp_v1_3;
    s8 var_s6;
    u32 temp_a1_3;
    void *temp_a1;
    void *temp_s0;
    void *temp_s0_2;
    void *temp_s0_3;
    void *temp_s0_4;
    void *temp_s2;
    void *temp_v1_2;
    void *temp_v1_4;
    void *var_a0;
    void *var_s0;
    void *var_s0_2;
    void *var_s0_3;
    void *var_s0_4;
    void *var_s0_5;
    void *var_s0_6;
    void *var_s0_7;
    var_s6 = saved_reg_s6;
    var_f20 = saved_reg_f20;
    temp_a2 = *((s32 *) (((u8 *) arg0) + 0));
    var_s5 = 0x40;
    if (temp_a2 < 4) {
        temp_v1 = *((s32 *) (((u8 *) arg0) + 0x48));
        if (temp_v1 >= 0xA0) {
            if (temp_v1 < 0xA3) {
                temp_v1_2 = gPartyMoves + ((*((s32 *) (((u8 *) arg0) + 0x78))) * 0x6C);
                var_f20 = (f32) (*((s16 *) (((u8 *) temp_v1_2) + 0x1C)));
                var_s6 = *((s8 *) (((u8 *) temp_v1_2) + 0x17));
                if ((*((u8 *) (((u8 *) temp_v1_2) + 0x30))) & 0x80) {
                    temp_v1_3 = *((s8 *) (((u8 *) temp_v1_2) + 0x16));
                    if (temp_v1_3 < 5) {
                        var_s5 = 2;
                    } else
                        if (temp_v1_3 == 8) {
                        var_s5 = 2;
                    }
                }
            } else
                if (temp_v1 == 0xA3) {
                temp_a1 = gItems + (*((s32 *) (((u8 *) (((*((s32 *) (((u8 *) arg0) + 0x78))) * 0x50) + gItems)) + 0x48)));
                var_f20 = (f32) (*((s16 *) (((u8 *) temp_a1) + 4)));
                var_s6 = *((s8 *) (((u8 *) temp_a1) + 1));
                if ((*((s8 *) (((u8 *) temp_a1) + 0x16))) & 0x80) {
                    temp_a1_2 = *((s8 *) (((u8 *) temp_a1) + 0));
                    if (temp_a1_2 < 5) {
                        var_s5 = 2;
                    } else
                        if (temp_a1_2 == 8) {
                        var_s5 = 2;
                    }
                }
            }
        }
    } else {
        temp_v1_4 = (*((s32 *) (((u8 *) arg0) + 0x120))) + (((*((s32 *) (((u8 *) arg0) + 0x74))) * 0x3C) + 0xDC);
        var_s6 = *((s8 *) (((u8 *) temp_v1_4) + 0x1E));
        var_f20 = (f32) (*((s16 *) (((u8 *) temp_v1_4) + 0x24)));
    }
    temp_a1_3 = var_s6 - 1;
    var_s4 = 0;
    temp_s2 = ((*((s32 *) (((u8 *) arg0) + 0x58))) * 0x254) + (&D_00161B18);
    if (temp_a1_3 < 0xFU) {
        switch (var_s6) {
            case 1:
            case 4:
            case 8:
                var_s4 = 1 << (*((s32 *) (((u8 *) temp_s2) + 0)));
                break;
            case 2:
            case 5:
                temp_v0 = *((s32 *) (((u8 *) temp_s2) + 0));
                temp_s0 = (&D_00161B18) + 0x1B18;
                var_s1 = (temp_v0 <= 3) ? (3) : (7);
                var_s0 = (temp_v0 >= 4) ? (temp_s0 + 0x950) : (temp_s0);
                if (var_s1 >= 0) {
                do {
                    if ((*((s32 *) (((u8 *) var_s0) + 0x48))) >= var_s5) {
                        temp_f0 = (*((f32 *) (((u8 *) var_s0) + 0x80))) - (*((f32 *) (((u8 *) temp_s2) + 0x80)));
                        temp_f12 = (*((f32 *) (((u8 *) var_s0) + 0x88))) - (*((f32 *) (((u8 *) temp_s2) + 0x88)));
                        if ((*((f32 (**)(f32)) 0x100A4C))((temp_f0 * temp_f0) + (temp_f12 * temp_f12)) <= var_f20) {
                            var_s4 |= 1 << (*((s32 *) (((u8 *) var_s0) + 0)));
                        }
                    }
                    var_s1 -= 1;
                    var_s0 += 0x254;
                }
                while (var_s1 >= 0);
            }
                break;
            case 3:
            case 6:
                temp_v0_2 = *((s32 *) (((u8 *) temp_s2) + 0));
                temp_s0_2 = (&D_00161B18) + 0x1B18;
                var_s1_2 = (temp_v0_2 <= 3) ? (3) : (7);
                var_s0_2 = (temp_v0_2 >= 4) ? (temp_s0_2 + 0x950) : (temp_s0_2);
                if (var_s1_2 >= 0) {
                do {
                    var_s1_2 -= 1;
                    if ((*((s32 *) (((u8 *) var_s0_2) + 0x48))) >= var_s5) {
                        var_s4 |= 1 << (*((s32 *) (((u8 *) var_s0_2) + 0)));
                    }
                    var_s0_2 += 0x254;
                }
                while (var_s1_2 >= 0);
            }
                break;
            case 7:
                temp_f2 = *((f32 *) (((u8 *) arg0) + 0x80));
                temp_f3 = *((f32 *) (((u8 *) arg0) + 0x88));
                temp_s0_3 = (&D_00161B18) + 0x1B18;
                sp20 = (*((f32 *) (((u8 *) temp_s2) + 0x80))) - temp_f2;
                sp28 = (*((f32 *) (((u8 *) temp_s2) + 0x88))) - temp_f3;
                sp24 = 0;
                (*((s32 (**)(f32 *, u32, s32, f32, s32, f32)) 0x100AA4))(&sp20, temp_a1_3, temp_a2, temp_f2, 0, temp_f3);
                temp_v0_3 = *((s32 *) (((u8 *) temp_s2) + 0));
                var_s0_3 = (temp_v0_3 >= 4) ? (temp_s0_3 + 0x950) : (temp_s0_3);
                var_s1_3 = (temp_v0_3 <= 3) ? (3) : (7);
                spC = sp20;
                sp10 = sp24;
                sp14 = sp28;
                if (var_s1_3 >= 0) {
                do {
                    if ((*((s32 *) (((u8 *) var_s0_3) + 0x48))) >= var_s5) {
                        sp30 = *((f32 *) (((u8 *) var_s0_3) + 0x80));
                        sp34 = 0;
                        sp38 = *((f32 *) (((u8 *) var_s0_3) + 0x88));
                        if ((*((f32 (**)(f32 *, void *, s32)) 0x1005C0))(&sp30, sp, 0) <= var_f20) {
                            sp44 = 0;
                            sp40 = (*((f32 *) (((u8 *) var_s0_3) + 0x80))) - (*((f32 *) (((u8 *) arg0) + 0x80)));
                            sp50 = spC;
                            sp54 = sp10;
                            sp58 = sp14;
                            sp48 = (*((f32 *) (((u8 *) var_s0_3) + 0x88))) - (*((f32 *) (((u8 *) arg0) + 0x88)));
                            if ((*((f32 (**)(f32 *, f32 *)) 0x100730))(&sp40, &sp50) > 0.0f) {
                                var_s4 |= 1 << (*((s32 *) (((u8 *) var_s0_3) + 0)));
                            }
                        }
                    }
                    var_s1_3 -= 1;
                    var_s0_3 += 0x254;
                }
                while (var_s1_3 >= 0);
            }
                break;
            case 9:
            case 10:
            case 11:
            case 12:
                if (var_s6 == 0xA) {
                var_s0_4 = (&D_00161B18) + 0x1B18;
                var_v0 = temp_a2 > 3;
                var_a0 = var_s0_4 + 0x950;
                var_s1_4 = (var_v0 == 0) ? (7) : (3);
                goto block_53;
            }
                if (var_s6 != 0xC) {
                temp_v0_4 = *((s32 *) (((u8 *) temp_s2) + 0));
                var_s0_4 = (&D_00161B18) + 0x1B18;
                var_a0 = var_s0_4;
                var_a0 += 0x950;
                var_v0 = temp_v0_4 < 4;
                var_s1_4 = (temp_v0_4 <= 3) ? (3) : (7);
                block_53:
                var_s0_5 = (var_v0 == 0) ? (var_a0) : (var_s0_4);
            } else {
                temp_s0_4 = (&D_00161B18) + 0x1B18;
                var_s0_5 = (temp_a2 >= 4) ? (temp_s0_4 + 0x950) : (temp_s0_4);
                var_s1_4 = (temp_a2 <= 3) ? (3) : (7);
            }
                if (var_s1_4 >= 0) {
                do {
                    if ((*((s32 *) (((u8 *) var_s0_5) + 0x48))) >= var_s5) {
                        temp_f0_2 = (*((f32 *) (((u8 *) var_s0_5) + 0x80))) - (*((f32 *) (((u8 *) temp_s2) + 0x80)));
                        temp_f12_2 = (*((f32 *) (((u8 *) var_s0_5) + 0x88))) - (*((f32 *) (((u8 *) temp_s2) + 0x88)));
                        if ((*((s32 (**)()) 0x100A4C))((temp_f0_2 * temp_f0_2) + (temp_f12_2 * temp_f12_2)) <= var_f20) {
                            var_s4 |= 1 << (*((s32 *) (((u8 *) var_s0_5) + 0)));
                        }
                    }
                    var_s1_4 -= 1;
                    var_s0_5 += 0x254;
                }
                while (var_s1_4 >= 0);
            }
                break;
            case 13:
                var_s0_6 = (&D_00161B18) + 0x1B18;
                var_s1_5 = 0xB;
                do {
                if ((*((s32 *) (((u8 *) var_s0_6) + 0x48))) < var_s5) {
                    var_s1_5 -= 1;
                } else {
                    temp_f0_3 = (*((f32 *) (((u8 *) var_s0_6) + 0x80))) - (*((f32 *) (((u8 *) temp_s2) + 0x80)));
                    temp_f12_3 = (*((f32 *) (((u8 *) var_s0_6) + 0x88))) - (*((f32 *) (((u8 *) temp_s2) + 0x88)));
                    var_s1_5 -= 1;
                    if ((*((s32 (**)()) 0x100A4C))((temp_f0_3 * temp_f0_3) + (temp_f12_3 * temp_f12_3)) <= var_f20) {
                        var_s4 |= 1 << (*((s32 *) (((u8 *) var_s0_6) + 0)));
                    }
                }
                var_s0_6 += 0x254;
            }
            while (var_s1_5 >= 0);
                break;
            case 15:
                var_s0_7 = (&D_00161B18) + 0x1B18;
                var_s1_6 = 0xB;
                do {
                var_s1_6 -= 1;
                if ((*((s32 *) (((u8 *) var_s0_7) + 0x48))) >= var_s5) {
                    var_s4 |= 1 << (*((s32 *) (((u8 *) var_s0_7) + 0)));
                }
                var_s0_7 += 0x254;
            }
            while (var_s1_6 >= 0);
                break;
        }
    }
    D_00164ECC = (s32) var_s6;
    D_00164EC8 = var_s4;
    return var_s4;
}
