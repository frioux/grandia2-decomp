/* score 54248: m2c's draft made to compile; a third of the code is missing from it */
#include "common.h"

extern u8 __fixunsdfsi(s32);
extern s32 __floatsidf(u8);
extern void *func_0017B1A0(s32);
extern s32 func_0017B1D0(s32, s32);
extern void func_0017BF10(s32, s32 *);
extern void func_0017CB00(u32, f32, f32);
extern void func_0017CCC0(s64, s32, s32, s32);
extern void func_0017FDE8(s32 *, s32, s32 *, s32 *);
extern void func_00180640(s32 *, s32);
extern void func_00180BE0(u32, void *, s32, s32, s32);
extern void func_001815E0(s32 **, s32, s32, s32);
extern s32 func_00181A08(void *, s32, s32, s32);
extern void func_00182930();
extern s32 func_00182988();
extern void func_001829E0(s32, s32, s32);
extern void func_00182AB8(s32, f32, s32);
extern void func_00182B50();
extern s32 D_00187B64;
extern volatile s32 D_00187B68;
extern s32 D_00187C48;
extern s32 D_00187C50;
extern s32 D_00187C70;
extern volatile s32 D_00187CB8;
extern s32 *D_0018BA80;
extern s32 D_0018BF60;
extern s32 D_0018CE08;
extern s32 D_0018D130;
extern s32 D_0018DE40;

void func_0017CE88(void) {
    u8 sp[304];
    f32 sp0;
    f32 sp4;
    s32 sp8;
    f32 spC;
    f32 sp10;
    s32 sp14;
    s32 *sp18;
    s32 *sp1C;
    s32 sp20;
    s32 sp3C;
    s32 sp58;
    s32 sp74;
    s32 sp90;
    f32 spA0;
    f32 spA4;
    s32 *spB0;
    s32 *spB4;
    s32 *spB8;
    s32 spBC;
    s32 spC0;
    s32 spE0;
    s32 spF0;
    s32 sp100;
    s32 sp104;
    u32 sp108;
    s32 sp10C;
    s32 sp110;
    s32 sp114;
    s32 *sp118;
    s32 sp11C;
    s32 *sp120;
    s32 *var_a1;
    s32 *var_v1;
    s32 temp_a0;
    s32 var_a0_2;
    f32 temp_f0;
    f32 temp_f0_2;
    f32 temp_f0_3;
    f32 temp_f12;
    f32 temp_f1;
    f32 temp_f2;
    f32 var_f0;
    f32 var_f12;
    f32 var_f13;
    f32 var_f1;
    f32 var_f1_2;
    s32 *var_a1_2;
    s32 *var_s0;
    s32 temp_a1;
    s32 temp_fp;
    s32 temp_hi;
    s32 temp_hi_2;
    s32 temp_s0_2;
    s32 temp_s7;
    s32 temp_t0;
    s32 temp_v1;
    s32 temp_v1_4;
    s32 var_a0;
    s32 var_s1;
    s32 var_s2;
    s32 var_s2_2;
    s32 var_s2_3;
    s32 var_s2_4;
    s32 var_s2_5;
    s32 var_s3;
    s32 var_v1_2;
    u16 temp_a0_2;
    u32 temp_lo;
    void *temp_s0;
    void *temp_v1_2;
    void *temp_v1_3;
    var_v1 = &D_0018CE08;
    var_a1 = &sp20;
    if (((s32) (&D_0018CE08)) & 7) {
        sp118 = &spC0;
        do {
            *((s64 *) (((u8 *) var_a1) + 0)) = (s64) (*((s64 *) (((u8 *) var_v1) + 0)));
            *((s64 *) (((u8 *) var_a1) + 8)) = (s64) (*((s64 *) (((u8 *) var_v1) + 8)));
            *((s64 *) (((u8 *) var_a1) + 0x10)) = (s64) (*((s64 *) (((u8 *) var_v1) + 0x10)));
            *((s64 *) (((u8 *) var_a1) + 0x18)) = (s64) (*((s64 *) (((u8 *) var_v1) + 0x18)));
            var_v1 += 0x8;
            var_a1 += 0x8;
        }
        while (var_v1 != ((s32 *) (((u8 *) (&D_0018CE08)) + 0x60)));
    } else {
        sp118 = &spC0;
        do {
            *((s64 *) (((u8 *) var_a1) + 0)) = (s64) (*((s64 *) (((u8 *) var_v1) + 0)));
            *((s64 *) (((u8 *) var_a1) + 8)) = (s64) (*((s64 *) (((u8 *) var_v1) + 8)));
            *((s64 *) (((u8 *) var_a1) + 0x10)) = (s64) (*((s64 *) (((u8 *) var_v1) + 0x10)));
            *((s64 *) (((u8 *) var_a1) + 0x18)) = (s64) (*((s64 *) (((u8 *) var_v1) + 0x18)));
            var_v1 += 0x8;
            var_a1 += 0x8;
        }
        while (var_v1 != ((s32 *) (((u8 *) (&D_0018CE08)) + 0x60)));
    }
    *((s64 *) (((u8 *) var_a1) + 0)) = (s64) (*((s64 *) (((u8 *) var_v1) + 0)));
    *((s64 *) (((u8 *) var_a1) + 8)) = (s64) (*((s64 *) (((u8 *) var_v1) + 8)));
    sp100 = *((s32 *) (((u8 *) (&D_00187C70)) + 0));
    var_s2 = 0;
    temp_fp = *((s32 *) (((u8 *) (&D_00187C70)) + 8));
    temp_s7 = D_00187B64;
    D_00187B68 += 1;
    sp1C = &D_0018BF60;
    sp104 = *((s32 *) (((u8 *) (&D_00187C70)) + 4));
    sp18 = &D_00187C48;
    sp10 = 1.0f;
    sp14 = 0;
    spC = 1.0f;
    sp8 = 0;
    func_0017FDE8(&sp20, 0, &D_00187C48, &D_00187B64);
    func_00180640(&sp3C, 0);
    func_00180640(&sp58, 0);
    func_00180640(&sp74, 0);
    func_001829E0(8, 0x42000000, 0x42200000);
    func_00182930();
    spB4 = &spE0;
    spB0 = sp118;
    spBC = 4;
    spB8 = &spF0;
    spE0 = 0x80000040;
    *((s32 *) (((u8 *) (&spE0)) + 4)) = 0x80000040;
    *((s32 *) (((u8 *) spB4) + 8)) = 0x80000040;
    *((s32 *) (((u8 *) spB4) + 0xC)) = 0x80000040;
    *((u8 *) (((u8 *) spB4) + 3)) = __fixunsdfsi(__floatsidf(*((u8 *) (((u8 *) spB4) + 3))));
    *((u8 *) (((u8 *) (&spE0)) + 7)) = __fixunsdfsi(__floatsidf(*((u8 *) (((u8 *) (&spE0)) + 7))));
    *((u8 *) (((u8 *) spB4) + 0xB)) = __fixunsdfsi(__floatsidf(*((u8 *) (((u8 *) spB4) + 0xB))));
    *((u8 *) (((u8 *) (&spE0)) + 0xF)) = __fixunsdfsi(__floatsidf(*((u8 *) (((u8 *) (&spE0)) + 0xF))));
    do {
        if (temp_fp != var_s2) {
            *((f32 *) (((u8 *) spB0) + 0x14)) = 66.0f;
            *((f32 *) (((u8 *) spB0) + 0xC)) = 42.0f;
            temp_f1 = (f32) ((((var_s2 >> 1) * 0x60) + (((var_s2 & 1) << 5) + 4)) + 0xA0);
            *((f32 *) (((u8 *) spB0) + 4)) = 42.0f;
            *((f32 *) (((u8 *) spB0) + 0x1C)) = 66.0f;
            *((f32 *) (((u8 *) spB0) + 0)) = temp_f1;
            *((f32 *) (((u8 *) spB0) + 0x10)) = temp_f1;
            temp_f0 = temp_f1 + 21.0f;
            *((f32 *) (((u8 *) spB0) + 8)) = temp_f0;
            *((f32 *) (((u8 *) spB0) + 0x18)) = temp_f0;
            func_001815E0(&spB0, 2, 0x62, 0xC17E6666);
        }
        var_s2 += 1;
    }
    while (var_s2 < 2);
    var_s2_2 = 0;
    var_v1_2 = 0 >> 1;
    do {
        temp_a0 = (var_s2_2 == 0) ? (7) : (1);
        temp_f12 = (f32) ((((var_s2_2 & 1) << 5) + ((var_v1_2 * 0x60) + 0xE4)) - 0x40);
        var_s2_2 += 1;
        func_00182AB8(temp_a0, temp_f12, 0x42280000);
        var_v1_2 = var_s2_2 >> 1;
    }
    while (var_s2_2 < 2);
    func_00182930();
    func_00182930();
    func_00182930();
    func_00182930();
    func_00182930();
    sp4 = (*((s32 *) (sp + 0x30))) + 4.0f;
    temp_f0_2 = (((*((s32 *) (sp + 0x2C))) + 336.0f) + 132.0f) - 72.0f;
    sp0 = temp_f0_2;
    temp_s0 = func_0017B1A0(temp_fp);
    temp_a0_2 = *((u16 *) (((u8 *) temp_s0) + 0x26));
    sp18 = &D_00187C48;
    sp1C = &D_0018D130;
    func_00180BE0(temp_a0_2 >> 1, sp, 2, 4, 0xC1800000);
    temp_f0_3 = temp_f0_2 + 28.0f;
    sp0 = temp_f0_3;
    func_00181A08(sp, 0xC, 0x22, 0xC1800000);
    sp0 = temp_f0_3 + 12.0f;
    func_00180BE0(((u16) (*((u16 *) (((u8 *) temp_s0) + 0x22)))) >> 1, sp, 2, 4, 0xC1800000);
    sp1C = &D_0018BF60;
    sp18 = &D_00187C50;
    *((u16 *) (((u8 *) (&D_0018BF60)) + 0xB0)) = 4U;
    if (D_00187CB8 != 0) {
        if (D_00187CB8 < 3) {
            func_0017B1D0((s32) ((*((s32 *) (sp + 0x2C))) + 72.0f), (s32) (((*((s32 *) (sp + 0x30))) + 48.0f) + 12.0f));
        }
    } else {
        temp_v1 = *D_0018BA80;
        if (((u32) (temp_v1 - 1)) < 2U) {
            func_0017B1D0((s32) ((*((s32 *) (sp + 0x2C))) + 72.0f), (s32) (((*((s32 *) (sp + 0x30))) + 48.0f) + 12.0f));
            func_00182988();
            func_00182930();
        } else
            if (temp_v1 != 0xFFFFFF01) {
            if (temp_v1 == 0xFFFFFF03) {
                goto block_20;
            }
            var_a0 = temp_s7 & 0xd0;
            if ((*((s32 *) ((sp100 * 0x3C) + ((u8 *) D_0018BA80)))) == 0) {
                sp0 = (*((s32 *) (sp + 0x2C))) + 24.0f;
                sp4 = (*((s32 *) (sp + 0x30))) + 216.0f;
                func_00181A08(sp, 7, 0x22, 0xC1800000);
                var_a0 = temp_s7 & 0xF0;
            }
            sp11C = var_a0;
            sp120 = &sp90;
            var_s2_3 = 0;
            temp_s0_2 = temp_s7 & 0xF;
            var_s3 = 0;
            var_s1 = 0;
            loop_25:
            sp18 = &D_00187C48;
            sp1C = &D_0018D130;
            sp0 = *((s32 *) (sp + 0x2C));
            if (temp_s0_2 == 1) {
                var_f1 = (f32) var_s1;
            } else {
                var_f1 = (f32) var_s3;
            }
            sp4 = ((*((s32 *) (sp + 0x30))) + 48.0f) + var_f1;
            func_00180BE0(((*((s32 *) 0x18EF9C)) + var_s2_3) + 1, sp, 1, 2, 0xC1800000);
            func_00181A08(sp, 0x13, 0x22, 0xC1800000);
            sp18 = &D_00187C50;
            sp1C = &D_0018BF60;
            sp0 += 12.0f;
            func_00181A08(sp, 8, 0x22, 0xC1800000);
            temp_v1_2 = (s32 *) ((((*((s32 *) 0x18EF9C)) + var_s2_3) * 0x3C) + ((u8 *) D_0018BA80));
            if ((*((s32 *) (((u8 *) temp_v1_2) + 0))) == 0) {
                temp_lo = ((u32) (*((u32 *) (((u8 *) temp_v1_2) + 8)))) / 30U;
                sp108 = temp_lo;
                if (temp_s0_2 == 1) {
                    var_f1_2 = (f32) var_s1;
                } else {
                    var_f1_2 = (f32) var_s3;
                }
                sp4 = ((*((s32 *) (sp + 0x30))) + 48.0f) + var_f1_2;
                func_0017CB00(temp_lo, ((*((s32 *) (sp + 0x2C))) + 456.0f) + 12.0f, sp4);
            }
            if ((temp_s0_2 != 1) || (var_s2_3 <= 0)) {
                var_s2_3 += 1;
                var_s3 += 0x18;
                var_s1 += 0x48;
                *((u16 *) (((u8 *) (&D_0018BF60)) + 0xB0)) = (u16) ((*((u16 *) (((u8 *) (&D_0018BF60)) + 0xB0))) + 1);
                if (var_s2_3 >= 6) {
                } else {
                    goto loop_25;
                }
            }
            if (temp_s0_2 == 1) {
                func_00182B50();
            } else {
                func_00182B50();
            }
            sp18 = &D_00187C50;
            sp1C = &D_0018BF60;
            if (sp11C == 0x10) {
                func_00182930();
                if (temp_s7 == 0xE810) {
                    func_00182930();
                    var_f0 = (*((s32 *) (sp + 0x2C))) + 432.0f;
                    var_f13 = (*((s32 *) (sp + 0x30))) + 312.0f;
                    var_a0_2 = (sp104 == 0) ? (0x24) : (0x18);
                    var_f12 = (f32) (sp104 * 0x30);
                } else {
                    func_00182930();
                    var_f0 = (*((s32 *) (sp + 0x2C))) + 384.0f;
                    var_f13 = (*((s32 *) (sp + 0x30))) + 312.0f;
                    var_a0_2 = (sp104 == 0) ? (0x24) : (0x18);
                    var_f12 = (f32) (sp104 * 0x30);
                }
                func_00182B50();
            } else {
                func_00182930();
            }
            if ((temp_s7 == 0xE800) || (temp_s7 == 0xE810)) {
                var_s2_4 = 0;
                sp110 = 0;
                var_a1_2 = sp120;
                temp_v1_3 = (s32 *) ((sp100 * 0x3C) + ((u8 *) D_0018BA80));
                sp108 = ((u32) (*((u32 *) (((u8 *) temp_v1_3) + 8)))) / 30U;
                loop_49:
                temp_v1_4 = 7 - var_s2_4;
                if (((((s32) (*((u8 *) (((u8 *) temp_v1_3) + 0x2C)))) >> temp_v1_4) & 1) && (!((((s32) (*((u8 *) (((u8 *) temp_v1_3) + 0x35)))) >> temp_v1_4) & 1))) {
                    *var_a1_2 = var_s2_4;
                    var_a1_2 += 0x1;
                    sp110 += 1;
                }
                var_s2_4 += 1;
                if (var_s2_4 < 8) {
                    goto loop_49;
                }
            } else {
                sp0 = (*((s32 *) (sp + 0x2C))) + 24.0f;
                sp4 = (*((s32 *) (sp + 0x30))) + 264.0f;
                func_00181A08(sp, 5, 0x22, 0xC1800000);
            }
            if (sp110 != 0) {
                func_0017CB00(sp108, ((*((s32 *) (sp + 0x2C))) + 456.0f) + 12.0f, (*((s32 *) (sp + 0x30))) + 216.0f);
            }
            var_s2_5 = 0;
            func_0017BF10(sp110, sp120);
            if (sp110 > 0) {
                var_s0 = sp120;
                do {
                    if ((temp_s7 == 0xE800) || (temp_s7 == 0xE810)) {
                        temp_t0 = *var_s0;
                        sp10C = temp_t0;
                        sp114 = (s32) (*((s8 *) (((u8 *) (((s32 *) ((sp100 * 0x3C) + ((u8 *) D_0018BA80))) + temp_t0)) + 0x2D)));
                    }
                    temp_a1 = var_s2_5;
                    temp_f2 = ((f32) var_s2_5) * 132.0f;
                    var_s2_5 += 1;
                    spA4 = (*((s32 *) (sp + 0x30))) + 240.0f;
                    spA0 = ((*((s32 *) (sp + 0x2C))) + 48.0f) + temp_f2;
                    var_s0 += 0x1;
                    func_0017CCC0(*((s64 *) (&spA0)), temp_a1, sp10C, sp114);
                }
                while (var_s2_5 < sp110);
            }
            func_00182988();
            temp_hi = ((s32) D_00187B68) % 24;
            func_00182988();
        } else {
            block_20:
            func_0017B1D0((s32) ((*((s32 *) (sp + 0x2C))) + 72.0f), (s32) (((*((s32 *) (sp + 0x30))) + 48.0f) + 12.0f));
            if (D_00187CB8 == 0) {
                func_00182988();
                temp_hi_2 = ((s32) D_00187B68) % 24;
                func_00182988();
            }
        }
    }
}
