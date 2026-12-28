/* Parked: score 70922. m2c draft made to compile, not worked on by hand. Do not trust its logic, one call has lost its argument. */
#include "common.h"

extern s32 D_00161880;
extern u8 D_00161AC0;
extern s32 D_00164F50;
extern s32 D_00165DF8;
extern s32 D_00166058;
extern s32 D_001680B0;
extern s32 D_001680D0;
extern s32 D_00168E00;
extern s32 D_00168E40;
extern s32 D_00168E60;
extern s32 D_00168E80;
extern s32 D_00168EA0;
extern s32 D_00168FE0;
extern s32 D_00169220;
extern s32 D_0016A0D8;
extern s32 D_0016A268;
extern s32 D_0016B098;
extern s32 D_1703C8;
extern u8 *gItems;
extern u8 * D_00161AD4;
extern u8 * D_00161AF4;
extern f32 D_00166028[];
extern s32  func_0010BD78();
extern s32  func_00118B08();
extern s32  func_0013D898();
extern s32  func_0013DDD0();
extern u8 * gPartyMoves;

void func_0013FC50(void) {
    u8 sp[208];
    f32 sp0;
    f32 sp4;
    f32 sp8;
    f32 spC;
    s32 sp10;
    s32 sp14;
    f32 sp18;
    f32 sp1C;
    f32 sp20;
    f32 sp24;
    f32 sp28;
    f32 sp2C;
    f32 sp30;
    s32 sp34;
    f32 sp38;
    f32 sp40;
    f32 sp44;
    f32 sp48;
    f32 sp4C;
    f32 sp50;
    f32 sp54;
    f32 sp60;
    f32 sp64;
    f32 sp68;
    f32 sp6C;
    f32 sp80;
    f32 sp84;
    s32 sp88;
    s32 sp8C;
    u8 *spA0;
    u8 *spA4;
    u8 *spA8;
    f32 *spAC;
    s64 *spB0;
    s32 spC0;
    f32 (*temp_a2_4)(s32 *, u8 *, u8 *, s32, f32);
    f32 (*temp_a2_5)(s32 *, u8 *, u8 *, s32, f32);
    f32 (*temp_a3_2)(s32 *, u8 *, u8 *, s32, f32);
    f32 temp_f0;
    f32 temp_f0_2;
    f32 temp_f0_3;
    f32 temp_f0_4;
    f32 temp_f0_5;
    f32 temp_f0_6;
    f32 temp_f13;
    f32 temp_f13_2;
    f32 temp_f1;
    f32 temp_f1_2;
    f32 temp_f20;
    f32 temp_f20_2;
    f32 temp_f2;
    f32 temp_f3;
    f32 var_f20;
    f32 var_f20_2;
    f32 var_f21;
    f32 var_f23;
    s32 var_a3;
    s16 temp_a0_6;
    s16 temp_a0_7;
    s16 temp_a1_5;
    s32 *temp_a0_4;
    s32 *var_s1;
    s32 *var_s1_3;
    s32 *var_s3;
    s32 temp_a0_2;
    s32 temp_a0_3;
    s32 temp_a0_5;
    s32 temp_a0_8;
    s32 temp_a1;
    s32 temp_a1_2;
    s32 temp_a1_3;
    s32 temp_a1_6;
    s32 temp_a2;
    s32 temp_a2_3;
    s32 temp_a2_6;
    s32 temp_a3;
    s32 temp_a3_3;
    s32 temp_s0;
    s32 temp_s0_2;
    s32 temp_s1_3;
    s32 temp_s2;
    s32 temp_s7;
    s32 temp_v0_2;
    s32 temp_v0_3;
    s32 temp_v0_4;
    s32 temp_v0_5;
    s32 temp_v0_6;
    s32 temp_v0_7;
    s32 temp_v1;
    s32 temp_v1_10;
    s32 temp_v1_3;
    s32 temp_v1_4;
    s32 temp_v1_6;
    s32 temp_v1_7;
    s32 temp_v1_8;
    s32 temp_v1_9;
    s32 var_a0_2;
    s32 var_a0_3;
    s32 var_s0_2;
    s32 var_s0_3;
    s32 var_s0_4;
    s32 var_s1_4;
    s32 var_s1_5;
    s32 var_s2;
    s8 temp_a1_7;
    s8 temp_s0_3;
    s8 temp_s0_4;
    s8 temp_v1_5;
    s8 var_lo;
    u8 *temp_a1_4;
    u8 *temp_a2_2;
    u8 *temp_a0;
    u8 *temp_a1_8;
    u8 *temp_fp;
    u8 *temp_s0_5;
    u8 *temp_s0_6;
    u8 *temp_s1;
    u8 *temp_s1_2;
    u8 *temp_s3;
    u8 *temp_s4;
    u8 *temp_s5;
    u8 *temp_s6;
    u8 *temp_v0;
    u8 *temp_v1_2;
    u8 *var_a0;
    u8 *var_a1;
    u8 *var_s0;
    u8 *var_s1_2;

    temp_s4 = *(void **)0x1703C0;
    if (temp_s4 != 0) {
        temp_v1 = (*(s32 *)((u8 *)(temp_s4) + 0));
        if (temp_v1 >= 0x10) {
            temp_v1_2 = temp_s4 + 0x180;
            if (temp_v1 < 0x20) {
                spA0 = temp_v1_2;
                spA8 = temp_v1_2;
                var_a0 = temp_s4 + 0x154;
                if (*(spA0 + ((*(s32 *)((u8 *)((*(s32 *)0x170004 * 4)) + 0x17001C)) * 4)) > 0) {
                    func_0013D898(temp_s4 + 0x128);
                    var_a0 = *(s32 *)0x1703C0 + 0x154;
                }
                func_0013D898(var_a0);
                temp_v0 = *(s32 *)0x1703C0;
                temp_s6 = temp_v0 + 0x128;
                temp_fp = temp_v0 + 0x154;
                temp_s7 = ((s32) ((*(f32 *)((u8 *)(temp_s6) + 0x10)) * 255.0f) << 0x18) | 0xFFFFFF;
                (*(s32 (**)())0x100884)(1);
                sp18 = 0.93359375f;
                sp1C = 0.75f;
                sp10 = 0;
                sp14 = 0;
                if (*(spA0 + ((*(s32 *)((u8 *)((*(s32 *)0x170004 * 4)) + 0x17001C)) * 4)) > 0) {
                    (*(s32 (**)())0x100A14)(temp_s4 + 0x40);
                    (*(s32 (**)())0x1009F4)((*(s32 *)((u8 *)(temp_s4) + 0x18)) * 2, temp_s7);
                    temp_f0 = (*(f32 *)((u8 *)(temp_s6) + 8)) + 8.0f;
                    sp0 = temp_f0;
                    sp8 = temp_f0 + 240.0f;
                    temp_f2 = (*(f32 *)((u8 *)(temp_s6) + 0xC)) + 32.0f;
                    temp_f1 = temp_f2 + 24.0f;
                    sp4 = temp_f2;
                    spC = temp_f1;
                    if (D_00165DF8 != 0) {
                        spC = temp_f1 + 50.0f;
                        sp4 = temp_f2 + 50.0f;
                    }
                    (*(s32 (**)())0x100600)(sp, (s32 *)0x3F014AFD);
                    (*(s32 (**)())0x1009F4)(((*(s32 *)((u8 *)(temp_s4) + 0x18)) * 2) | 1, temp_s7);
                    sp4 += 24.0f;
                    spC += 24.0f;
                    (*(s32 (**)())0x100600)(sp, (s32 *)0x3F014AFD);
                }
                (*(s32 (**)())0x100A14)(temp_s4 + 0x38);
                if ((*(s32 *)0x1703C8 == 0) && (*(s32 *)0x170004 != 4)) {
                    (*(s32 (**)())0x1009F4)(0, temp_s7);
                    sp10 = 0x3F380000;
                    sp18 = 0.99609375f;
                    temp_f0_2 = (*(f32 *)((u8 *)(temp_s6) + 8)) + 72.0f;
                    sp0 = temp_f0_2;
                    sp8 = temp_f0_2 + 72.0f;
                    temp_f0_3 = (*(f32 *)((u8 *)(temp_s6) + 0xC)) + 4.0f;
                    sp4 = temp_f0_3;
                    spC = temp_f0_3 + 24.0f;
                    (*(s32 (**)())0x100600)(sp, (s32 *)0x3F014AFD);
                }
                sp0 = (((f32) (*(s32 *)((u8 *)(temp_s4) + 0x7C8)) * 0.6666667f) + 484.0f) - ((f32) (0x100 - (*(s32 *)((u8 *)(temp_s4) + 0x7C4))) * 1.3333334f);
                (*(s32 (**)())0x1009F4)((*(s32 *)((u8 *)(temp_s4) + 0x14)), temp_s7);
                temp_f0_4 = (f32) (0x100 - (*(s32 *)((u8 *)(temp_s4) + 0x7C4)));
                sp4 = 80.0f;
                spC = 116.0f;
                sp10 = 0;
                sp18 = temp_f0_4 * 0.00390625f;
                sp1C = 0.84375f;
                sp8 = sp0 + (temp_f0_4 * 1.3333334f);
                (*(s32 (**)())0x100600)(sp, (s32 *)0x3F014AFD);
                (*(s32 (**)())0x100A14)(temp_s4 + 0x48);
                temp_a1 = *(s32 *)0x170004 * 4;
                temp_a3 = (*(s32 *)((u8 *)(temp_a1) + 0x17001C));
                sp40 = 0.0f;
                sp48 = 0.84375f;
                sp54 = 0.75f;
                sp2C = 216.0f;
                sp34 = 0xC1000000;
                sp30 = 0.0f;
                sp50 = 0.0f;
                sp4C = 0.0f;
                sp44 = 0.0f;
                sp38 = 24.0f;
                if (*(spA0 + (temp_a3 * 4)) > 0) {
                    var_s0 = (s32 *)0x170000 + 8;
                    temp_a2 = (*(s32 *)((u8 *)(temp_s4) + 0x18)) * 6;
                    (*(s32 (**)())0x1009F4)((temp_a3 - *(temp_a1 + var_s0)) + temp_a2, temp_s7, temp_a2, temp_a3);
                    sp24 = 108.0f;
                    sp28 = 0.5319149f;
                    sp20 = (((*(f32 *)((u8 *)(temp_s6) + 8)) + 24.0f) - (*(f32 *)((u8 *)(temp_s4) + 0xC))) + 8.0f;
                    (*(s32 (**)())0x100604)(&sp20);
                } else {
                    var_s0 = (s32 *)0x170000 + 8;
                }
                sp34 = 0;
                temp_v1_3 = *(s32 *)0x170004 * 4;
                temp_a0 = temp_s4 + 0x24;
                spA4 = temp_a0;
                temp_a0_2 = *(temp_v1_3 + var_s0);
                var_s0_2 = (*(s32 *)((u8 *)(temp_s4) + 0x18)) * 6;
                sp20 = (*(f32 *)((u8 *)(temp_fp) + 8)) + 4.0f + 24.0f;
                temp_v0_2 = *(temp_a0 + temp_v1_3) - temp_a0_2;
                temp_s2 = (temp_v0_2 <= 5) ? (temp_v0_2 + var_s0_2) : (var_s0_2 + 6);
                sp28 = 0.5714286f;
                var_s1 = temp_s4 + ((temp_a0_2 * 4) + 0x4A0);
                sp24 = (*(f32 *)((u8 *)(temp_fp) + 0xC)) + 8.0f;
                if (var_s0_2 < temp_s2) {
                    spAC = &sp60;
                    spB0 = (sp + 0x70);
                    do {
                        if (*var_s1 & 0x100) {
                            (*(s32 (**)())0x1009F4)(var_s0_2, (temp_s7 & 0xFF000000) | 0x7F7F7F);
                        } else {
                            (*(s32 (**)())0x1009F4)(var_s0_2, temp_s7);
                        }
                        var_s0_2 += 1;
                        var_s1 += 4;
                        (*(s32 (**)())0x100604)(&sp20);
                        sp24 += 28.0f;
                    } while (var_s0_2 < temp_s2);
                } else {
                    spAC = &sp60;
                    spB0 = (sp + 0x70);
                }
                (*(s32 (**)())0x100A14)(D_00161AD4);
                (*(s32 (**)())0x1009F4)(3, temp_s7);
                sp60 = (*(f32 *)((u8 *)(temp_s6) + 8)) + 96.0f + 40.0f;
                sp64 = ((*(f32 *)((u8 *)(temp_s6) + 0xC)) + 12.0f) - 8.0f;
                if (*(s32 *)0x1703C8 == 0) {
                    temp_v1_4 = *(s32 *)0x170004;
                    if (temp_v1_4 != 4) {
                        var_s1_2 = (s32 *)0x170000 + 0x1C;
                        func_0010BD78((*(s8 *)((u8 *)((&D_00164F50 + *(spA0 + (*((temp_v1_4 * 4) + var_s1_2) * 4)))) + 0x24)), 2, spAC, &D_0016A0D8, 0x3F014AFD);
                    } else {
                        var_s1_2 = (s32 *)0x170000 + 0x1C;
                    }
                    temp_a1_2 = *(spA0 + (*((*(s32 *)0x170004 * 4) + var_s1_2) * 4));
                    if ((u32) (temp_a1_2 - 0x2BD) < 0xAU) {
                        var_lo = 0;
                        var_a0_2 = 0x11;
                        var_a1 = D_00161AF4 + ((temp_a1_2 * 0x48) + 0xFFFF3B20);
                        do {
                            var_a0_2 -= 1;
                            if ((*(s8 *)((u8 *)(var_a1) + 0)) > 0) {
                                temp_v1_5 = (*(s8 *)((u8 *)(var_a1) + 1));
                                var_lo += (temp_v1_5 > 0) * temp_v1_5;
                            }
                            var_a1 += 4;
                        } while (var_a0_2 >= 0);
                        sp60 = (*(f32 *)((u8 *)(temp_s6) + 8)) + 188.0f + 28.0f;
                        func_0010BD78(var_lo, 2, spAC, &D_0016A0D8, 0x3F014AFD);
                    }
                } else {
                    temp_a1_3 = *(s32 *)0x170004;
                    temp_a0_3 = *(spA0 + ((*(s32 *)((u8 *)((temp_a1_3 * 4)) + 0x17001C)) * 4));
                    if (temp_a0_3 > 0) {
                        if (temp_a1_3 == 0) {
                            temp_a2_2 = (*(u8 **)((u8 *)(temp_s4) + 0x10));
                            temp_a0_4 = spA8 + (*(s32 *)0x17001C * 4);
                            temp_a1_4 = (*temp_a0_4 * 0x6C) + gPartyMoves;
                            func_0010BD78((s8) (s32) (*(f32 (**)())0x10193C)(temp_a0_4, temp_a1_4, temp_a2_2, (f32 (*)(s32 *, u8 *, u8 *, s32, f32))0x6C, ((f32) (*(s16 *)((u8 *)(temp_a1_4) + 0x14)) * D_00166028[*temp_a2_2]) + 0.001f), 2, spAC, &D_0016A0D8, 0x3F014AFD);
                        } else {
                            temp_a3_2 = *(s32 *)0x10193C;
                            temp_a1_5 = (*(s16 *)((u8 *)(((temp_a0_3 * 0x6C) + gPartyMoves)) + 0x14));
                            func_0010BD78((s8) (s32) temp_a3_2(&D_00166058, (u8 *) temp_a1_5, gPartyMoves, temp_a3_2, ((f32) temp_a1_5 * ((f32) ((&D_00166058)[*(*(u8 **)((u8 *)(temp_s4) + 0x10))]))) + 0.001f), 2, spAC, &D_0016A0D8, 0x3F014AFD);
                        }
                    }
                }
                temp_s0 = (*(s32 *)((u8 *)(temp_s4) + 0x18)) * 6;
                temp_v1_6 = *(s32 *)0x170004 * 4;
                temp_a1_6 = (*(s32 *)((u8 *)(temp_v1_6) + 0x170008));
                temp_v0_3 = *(spA4 + temp_v1_6) - temp_a1_6;
                temp_a2_3 = (temp_v0_3 <= 5) ? (temp_v0_3 + temp_s0) : (temp_s0 + 6);
                sp64 = (*(f32 *)((u8 *)(temp_fp) + 0xC)) + 8.0f;
                var_s1_3 = temp_s4 + ((temp_a1_6 * 4) + 0x180);
                if (*(s32 *)0x1703C8 == 0) {
                    if (temp_s0 < temp_a2_3) {
                        var_s0_3 = temp_a2_3 - temp_s0;
                        do {
                            if ((*(s32 *)((u8 *)(&D_1703C8) + 4)) != 4) {
                                temp_s5 = &D_00164F50 + 0x24;
                                if (*(*var_s1_3 + temp_s5) >= 2) {
                                    (*(s32 *)(sp + 0x70)) = (*(s64 *)((u8 *)(&D_0016A268) + 0));
                                    (*(s32 *)(sp + 0x78)) = (*(s64 *)((u8 *)(&D_0016A268) + 8));
                                    temp_f20 = (*(f32 *)((u8 *)(&D_0016A0D8) + 0x18C));
                                    temp_f3 = sp64 - temp_f20;
                                    sp60 = ((*(f32 *)((u8 *)(temp_fp) + 8)) + 4.0f + 24.0f + 212.0f) - (*(f32 *)((u8 *)(&D_0016A0D8) + 0x180));
                                    sp6C = temp_f3 + (*(f32 *)((u8 *)(&D_0016A0D8) + 0x184));
                                    sp64 = temp_f3;
                                    sp68 = (*(f32 *)((u8 *)(temp_fp) + 8)) + 4.0f + 24.0f + 212.0f;
                                    (*(s32 (**)())0x100600)(spAC, &D_0016A268, (*(s64 *)((u8 *)(&D_0016A268) + 0)), 0x3F124925);
                                    sp64 += temp_f20;
                                    sp60 = (*(f32 *)((u8 *)(temp_fp) + 8)) + 4.0f + 24.0f + 212.0f;
                                    func_0010BD78(*(*var_s1_3 + temp_s5), 2, spAC, &D_0016A0D8, 0x3F124925);
                                }
                            }
                            var_s0_3 -= 1;
                            var_s1_3 += 4;
                            sp64 += 28.0f;
                        } while (var_s0_3 != 0);
                    }
                } else {
                    var_s0_4 = temp_a2_3 - temp_s0;
                    if (temp_s0 < temp_a2_3) {
                        do {
                            temp_a0_5 = *var_s1_3;
                            sp60 = (*(f32 *)((u8 *)(temp_fp) + 8)) + 4.0f + 24.0f + 212.0f + 24.0f;
                            if (temp_a0_5 > 0) {
                                temp_v1_7 = temp_a0_5 * 0x6C;
                                if ((*(s32 *)((u8 *)(&D_1703C8) + 4)) == 0) {
                                    temp_a2_4 = *(s32 *)0x10193C;
                                    temp_a0_6 = (*(s16 *)((u8 *)((temp_v1_7 + gPartyMoves)) + 0x14));
                                    func_0010BD78(0);
                                } else {
                                    temp_a2_5 = *(s32 *)0x10193C;
                                    temp_a0_7 = (*(s16 *)((u8 *)((temp_v1_7 + gPartyMoves)) + 0x14));
                                    func_0010BD78(0);
                                }
                            }
                            var_s0_4 -= 1;
                            var_s1_3 += 4;
                            sp64 += 28.0f;
                        } while (var_s0_4 != 0);
                    }
                }
                sp88 = 0;
                sp8C = 0;
                sp80 = 1.0f;
                sp84 = 1.0f;
                if ((*(s32 *)((u8 *)(temp_s4) + 4)) >= 2) {
                    spC0 = (s32) &D_00161880;
                    func_00118B08(&sp80, &D_00168E00, 312.0f - fabsf((f32) (D_00161880 & 0x1F) - 16.0f), 80.0f, 0.5714286f);
                    func_00118B08(&sp80, &D_00168E00 + 0x20, fabsf((f32) ((*(s32 *)((u8 *)(spC0) + 0x1880)) & 0x1F) - 16.0f) + 584.0f, 80.0f, 0.5714286f);
                }
                temp_a2_6 = (*(s32 *)((u8 *)(&D_1703C8) + 4));
                temp_s1 = &D_1703C8 + 8;
                if (*((temp_a2_6 * 4) + temp_s1) > 0) {
                    func_00118B08(&sp80, &D_00168E40, (((*(f32 *)((u8 *)(temp_fp) + 8)) - 32.0f) + 8.0f) - (f32) (D_00161880 & 0xF), ((*(f32 *)((u8 *)(temp_fp) + 0xC)) + 88.0f) - 16.0f, 0.5780347f);
                }
                temp_v1_8 = temp_a2_6 * 4;
                if ((*(temp_v1_8 + temp_s1) + 6) < *(spA4 + temp_v1_8)) {
                    func_00118B08(&sp80, &D_00168E60, (((*(f32 *)((u8 *)(temp_fp) + 8)) + 272.0f) - 8.0f) + (f32) (D_00161880 & 0xF), ((*(f32 *)((u8 *)(temp_fp) + 0xC)) + 88.0f) - 16.0f, 0.5780347f);
                }
                temp_v0_4 = temp_a2_6 * 4;
                if (*(s32 *)0x1703C8 == 0) {
                    temp_s1_2 = &D_1703C8 + 0x1C;
                    temp_v0_5 = (*(s32 *)((u8 *)(((*(spA0 + (*(temp_v0_4 + temp_s1_2) * 4)) * 0x50) + gItems)) + 0x48));
                    if (temp_v0_5 != 0xFFFFFFFF) {
                        func_00118B08(&sp80, (*(((*(s8 *)((u8 *)((gItems + temp_v0_5)) + 1)) * 4) + &D_00169220) << 5) + &D_00168EA0, (*(f32 *)((u8 *)(temp_s6) + 8)) + 176.0f, (*(f32 *)((u8 *)(temp_s6) + 0xC)) + 4.0f, 0.5050505f);
                    }
                    if ((u32) (*(spA8 + (*((temp_a2_6 * 4) + temp_s1_2) * 4)) - 0x2BD) < 0xAU) {
                        (*(s32 (**)())0x100A14)(&D_00161AC0);
                        (*(s32 (**)())0x1009F4)(4, temp_s7);
                        func_00118B08(&sp80, &D_00168E80, (*(f32 *)((u8 *)(temp_s6) + 8)) + 188.0f, (*(f32 *)((u8 *)(temp_s6) + 0xC)) + 4.0f, 0.5263158f);
                        (*(s32 (**)())0x100A14)(D_00161AD4);
                    }
                } else {
                    temp_a0_8 = *(spA0 + ((*(s32 *)((u8 *)((&D_1703C8 + temp_v0_4)) + 0x1C)) * 4));
                    if (temp_a0_8 > 0) {
                        func_00118B08(&sp80, (*(((*(s8 *)((u8 *)(((temp_a0_8 * 0x6C) + gPartyMoves)) + 0x17)) * 4) + &D_00169220) << 5) + &D_00168EA0, (*(f32 *)((u8 *)(temp_s6) + 8)) + 176.0f, (*(f32 *)((u8 *)(temp_s6) + 0xC)) + 4.0f, 0.5050505f);
                        temp_f1_2 = (*(f32 *)((u8 *)(temp_s6) + 8));
                        if ((*(s32 *)((u8 *)(&D_1703C8) + 4)) == 0) {
                            func_00118B08(&sp80, &D_001680D0, temp_f1_2 + 96.0f, (*(f32 *)((u8 *)(temp_s6) + 0xC)) + 12.0f, 0.5050505f);
                        } else {
                            func_00118B08(&sp80, &D_001680B0, temp_f1_2 + 96.0f, (*(f32 *)((u8 *)(temp_s6) + 0xC)) + 12.0f, 0.5050505f);
                        }
                        temp_s3 = temp_s4 + 0x4A0;
                        (*(s32 (**)())0x100A14)(&D_00161AC0);
                        var_f23 = -1.9f;
                        var_s2 = 0;
                        (*(s32 (**)())0x1009F4)(4, temp_s7);
                        var_f21 = (*(f32 *)((u8 *)(temp_s6) + 8)) + 8.0f;
                        if (*(temp_s3 + ((*(s32 *)((u8 *)((&D_1703C8 + ((*(s32 *)((u8 *)(&D_1703C8) + 4)) * 4))) + 0x1C)) * 4)) & 0xF) {
                            do {
                                temp_s1_3 = ((*(s32 *)((u8 *)(temp_s4) + 0x20)) << 0xA) - (var_s2 * 0x3000);
                                if (((*(f32 *)((u8 *)(temp_s4) + 0x1C)) >= 1.0f) && (temp_s1_3 > 0)) {
                                    temp_f20_2 = var_f21 + ((*(f32 (**)())0x100A44)(temp_s1_3) * 1.5f);
                                    func_00118B08(&sp80, &D_00168E80, temp_f20_2, (*(f32 *)((u8 *)(temp_s6) + 0xC)) + 4.0f + (((*(f32 (**)())0x100598)(temp_s1_3) - 1.0f) * 4.0f), -1.0f / var_f23);
                                } else {
                                    func_00118B08(&sp80, &D_00168E80, var_f21, (*(f32 *)((u8 *)(temp_s6) + 0xC)) + 4.0f, -1.0f / var_f23);
                                }
                                var_s2 += 1;
                                var_f23 -= 0.02f;
                                var_f21 += (*(s32 (**)())0x100A44)((s32) ((*(f32 *)((u8 *)(temp_s4) + 0x1C)) * 16384.0f)) * 14.0f;
                            } while (var_s2 < (*(temp_s3 + ((*(s32 *)((u8 *)((&D_1703C8 + ((*(s32 *)((u8 *)(&D_1703C8) + 4)) * 4))) + 0x1C)) * 4)) & 0xF));
                        }
                        (*(s32 (**)())0x100A14)(D_00161AD4);
                    }
                }
                temp_v1_9 = (*(s32 *)((u8 *)(&D_1703C8) + 4)) * 4;
                var_s1_4 = (*(s32 *)((u8 *)(temp_s4) + 0x18)) * 6;
                temp_a3_3 = (*(s32 *)((u8 *)((&D_1703C8 + temp_v1_9)) + 8));
                temp_v0_6 = *(spA4 + temp_v1_9) - temp_a3_3;
                temp_s0_2 = (temp_v0_6 <= 5) ? (temp_v0_6 + var_s1_4) : (var_s1_4 + 6);
                var_s3 = temp_s4 + ((temp_a3_3 * 4) + 0x180);
                if (*(s32 *)0x1703C8 == 0) {
                    var_f20 = (*(f32 *)((u8 *)(temp_fp) + 0xC)) + 8.0f;
                    (*(s32 (**)())0x1009F4)(4, temp_s7, 0x170000, temp_a3_3);
                    if (var_s1_4 < temp_s0_2) {
                        var_a3 = 0x160000;
                        do {
                            var_s1_4 += 1;
                            temp_a1_7 = (*(s8 *)((u8 *)(((*var_s3 * 0x50) + gItems)) + 0x3E));
                            var_s3 += 4;
                            spC0 = var_a3;
                            func_00118B08(&sp80, (temp_a1_7 << 5) + &D_0016B098, (*(f32 *)((u8 *)(temp_fp) + 8)) + 4.0f, var_f20, 0.5714286f);
                            var_a3 = spC0;
                            var_f20 += 28.0f;
                        } while (var_s1_4 < temp_s0_2);
                        var_a0_3 = (*(s32 *)((u8 *)(var_a3) + 0x1880));
                    } else {
                        var_a0_3 = D_00161880;
                    }
                    temp_f0_5 = (((*(s32 (**)())0x100598)(var_a0_3 << 9) - 1.0f) * -0.15f) + 1.5f;
                    sp84 = temp_f0_5;
                    temp_f13 = temp_f0_5 - 1.0f;
                    sp80 = temp_f0_5;
                    func_00118B08(&sp80, ((*(s8 *)((u8 *)(((*(spA0 + ((*(s32 *)((u8 *)((&D_1703C8 + ((*(s32 *)((u8 *)(&D_1703C8) + 4)) * 4))) + 0x1C)) * 4)) * 0x50) + gItems)) + 0x3E)) << 5) + &D_0016B098, ((((*(f32 *)((u8 *)(temp_s6) + 8)) + 24.0f) - (*(f32 *)((u8 *)(temp_s4) + 0xC))) - (temp_f13 * 12.0f)) - 18.0f, 108.0f - (temp_f13 * 24.0f), 0.5050505f);
                } else {
                    var_f20_2 = (*(f32 *)((u8 *)(temp_fp) + 0xC)) + 8.0f;
                    if (var_s1_4 < temp_s0_2) {
                        var_s1_5 = temp_s0_2 - var_s1_4;
                        do {
                            temp_v0_7 = *var_s3;
                            if (temp_v0_7 > 0) {
                                temp_s0_3 = (*(s8 *)((u8 *)(((temp_v0_7 * 0x6C) + gPartyMoves)) + 1));
                                if (temp_s0_3 < 0xB) {
                                    (*(s32 (**)())0x1009F4)(1, temp_s7);
                                } else {
                                    (*(s32 (**)())0x1009F4)(4, temp_s7);
                                }
                                func_00118B08(&sp80, (temp_s0_3 << 5) + &D_00168FE0, (*(f32 *)((u8 *)(temp_fp) + 8)) + 4.0f, var_f20_2, 0.5714286f);
                            }
                            var_f20_2 += 28.0f;
                            var_s1_5 -= 1;
                            var_s3 += 4;
                        } while (var_s1_5 != 0);
                    }
                    temp_v1_10 = *(spA0 + ((*(s32 *)((u8 *)((&D_1703C8 + ((*(s32 *)((u8 *)(&D_1703C8) + 4)) * 4))) + 0x1C)) * 4));
                    if (temp_v1_10 > 0) {
                        temp_s0_4 = (*(s8 *)((u8 *)(((temp_v1_10 * 0x6C) + gPartyMoves)) + 1));
                        if (temp_s0_4 < 0xB) {
                            (*(s32 (**)())0x1009F4)(1, temp_s7);
                        } else {
                            (*(s32 (**)())0x1009F4)(4, temp_s7);
                        }
                        temp_f0_6 = (((*(s32 (**)())0x100598)(D_00161880 << 9) - 1.0f) * -0.15f) + 1.5f;
                        sp84 = temp_f0_6;
                        temp_f13_2 = temp_f0_6 - 1.0f;
                        sp80 = temp_f0_6;
                        func_00118B08(&sp80, (temp_s0_4 << 5) + &D_00168FE0, ((((*(f32 *)((u8 *)(temp_s6) + 8)) + 24.0f) - (*(f32 *)((u8 *)(temp_s4) + 0xC))) - (temp_f13_2 * 12.0f)) - 18.0f, 108.0f - (temp_f13_2 * 24.0f), 0.5050505f);
                    }
                }
                sp84 = 1.0f;
                sp80 = 1.0f;
                (*(s32 (**)())0x100880)();
                temp_s0_5 = *(s32 *)0x1703C0;
                temp_s0_6 = temp_s0_5 + 0x154;
                sp6C = 1.0f;
                sp60 = (*(f32 *)((u8 *)(temp_s0_5) + 0x138));
                sp68 = 1.0f;
                sp64 = 1.0f;
                (*(s32 (**)())0x100980)(spAC);
                temp_a1_8 = &D_1703C8 + ((*(s32 *)((u8 *)(&D_1703C8) + 4)) * 4);
                func_0013DDD0((*(f32 *)((u8 *)(temp_s0_6) + 8)) + 136.0f, (((*(f32 *)((u8 *)(temp_s0_6) + 0xC)) + 8.0f) - 4.0f) + ((f32) ((*(s32 *)((u8 *)(temp_a1_8) + 0x1C)) - (*(s32 *)((u8 *)(temp_a1_8) + 8))) * 28.0f) + 14.0f, 136.0f, 14.0f, (*(f32 *)((u8 *)(temp_s0_6) + 0x10)), -1.7099999f);
                (*(s32 *)(sp + 0x70)) = 1.0f;
                (*(s32 *)(sp + 0x7C)) = 1.0f;
                (*(s32 *)(sp + 0x78)) = 1.0f;
                (*(s32 *)(sp + 0x74)) = 1.0f;
                (*(s32 (**)())0x100980)((f32 *) spB0);
            }
        }
    }
}
