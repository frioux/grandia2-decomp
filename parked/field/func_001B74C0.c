/* Score 17174: m2c draft, only repaired until it compiles. Types and control
   flow are not worked out yet. */
#include "common.h"

#define M2C_FIELD(base, type, offset) (*(type)((u8 *)(base) + (offset)))
#define M2C_UNK s32
#define M2C_ERROR(msg) 0
#ifndef NULL
#define NULL 0
#endif

s32 FieldGetState();                                /* extern */
M2C_UNK MsgClose(u16);                              /* extern */
s32 MsgTextCopy(s32, s32, M2C_UNK);                 /* extern */
s32 dpadd(s32, s64);                                /* extern */
s32 dpdiv(s32, s64);                                /* extern */
s32 dpmul(s32, s64);                                /* extern */
f32 dptofp(s32);                                    /* extern */
s32 dptoli(s32);                                    /* extern */
s32 fptodp(f32);                                    /* extern */
s32 func_00192360();
M2C_UNK func_00196190(s32, s32);                    /* extern */
void *func_001CCAD0(M2C_UNK, s32 *);                /* extern */
void *func_001CEE38(M2C_UNK);                       /* extern */
void *func_001FCDD8();                              /* extern */
s32 func_001FCDE8();                                /* extern */
s32 func_002220D8();                                /* extern */
M2C_UNK func_00222518(M2C_UNK *, f32 *);            /* extern */
extern u16 D_00236CC0;
extern s32 D_00236E1C;
extern s16 D_00236EA4;
extern f32 D_002373EC;
extern f32 D_002373F0;
extern s32 D_002373F8;
extern s32 D_00239424;
extern void *D_00239DB4;
extern M2C_UNK D_00239DB8;
extern void *D_0023A358;
extern s32 D_0023A394;
extern M2C_UNK D_00240BE0;
extern s64 D_00240C98;
extern s64 D_00240CA0;
extern s64 D_00240CA8;
extern s64 D_00240CB0;
extern u8 gFieldMenuOpen;
extern u8 *gFieldPad;
extern u8 gFieldShopOpen;

s32 func_001B74C0(void) {
    u8 sp[0x200];
    s32 saved_reg_s6;
    f32 sp0;
    s32 sp4;
    f32 sp8;
    M2C_UNK sp10;
    M2C_UNK spD0;
    f32 spD4;
    M2C_UNK **var_v0_2;
    M2C_UNK *var_a1;
    M2C_UNK *var_v1;
    M2C_UNK temp_a3;
    M2C_UNK var_a1_2;
    f32 *var_s7;
    f32 temp_f0;
    f32 temp_f0_2;
    f32 temp_f0_3;
    f32 temp_f0_4;
    f32 temp_f12;
    f32 temp_f12_2;
    f32 temp_f1;
    f32 temp_f21;
    f32 temp_f22;
    f32 var_f0;
    s32 temp_s2;
    s32 temp_v0_3;
    s32 var_s1;
    s32 var_s1_2;
    s32 var_s1_3;
    s32 var_s2_2;
    s32 var_s6;
    s32 var_v0;
    s64 temp_a2;
    u16 temp_a0;
    u8 *temp_s0;
    u8 *temp_s0_2;
    u8 *temp_s1;
    u8 *temp_s1_2;
    u8 *temp_v0;
    u8 *temp_v0_2;
    u8 *temp_v1;
    u8 *var_s2;

    var_s6 = saved_reg_s6;
    var_v1 = &D_00240BE0;
    temp_s2 = D_0023A394;
    var_a1 = &sp10;
    if ((s32) &D_00240BE0 & 7) {
        do {
            M2C_FIELD(var_a1, s64 *, 0) = (s64) M2C_FIELD(var_v1, s64 *, 0);
            M2C_FIELD(var_a1, s64 *, 8) = (s64) M2C_FIELD(var_v1, s64 *, 8);
            M2C_FIELD(var_a1, s64 *, 0x10) = (s64) M2C_FIELD(var_v1, s64 *, 0x10);
            M2C_FIELD(var_a1, s64 *, 0x18) = (s64) M2C_FIELD(var_v1, s64 *, 0x18);
            var_v1 += 0x20;
            var_a1 += 0x20;
        } while (var_v1 != (&D_00240BE0 + 0xA0));
    } else {
        do {
            M2C_FIELD(var_a1, s64 *, 0) = (s64) M2C_FIELD(var_v1, s64 *, 0);
            M2C_FIELD(var_a1, s64 *, 8) = (s64) M2C_FIELD(var_v1, s64 *, 8);
            M2C_FIELD(var_a1, s64 *, 0x10) = (s64) M2C_FIELD(var_v1, s64 *, 0x10);
            M2C_FIELD(var_a1, s64 *, 0x18) = (s64) M2C_FIELD(var_v1, s64 *, 0x18);
            var_v1 += 0x20;
            var_a1 += 0x20;
        } while (var_v1 != (&D_00240BE0 + 0xA0));
    }
    temp_a2 = M2C_FIELD(var_v1, s64 *, 8);
    temp_a3 = M2C_UNALIGNED32(M2C_FIELD(var_v1, M2C_UNK *, 0x10));
    M2C_FIELD(var_a1, s64 *, 0) = (s64) M2C_FIELD(var_v1, s64 *, 0);
    M2C_FIELD(var_a1, s64 *, 8) = temp_a2;
    M2C_FIELD(var_a1, M2C_UNK *, 0x10) = temp_a3;
    if ((func_00192360(0x8C5, var_a1, temp_a2, temp_a3) == 0) && (FieldGetState() == 2) && (gFieldMenuOpen == 0)) {
        var_v0 = -1;
        if (gFieldShopOpen == 0) {
            var_v0 = -1;
            if (func_001FCDE8() != 1) {
                var_v0 = -1;
                if (func_00192360(0x8F3) == 0) {
                    var_v0 = -1;
                    if (func_00192360(0x8F0) == 0) {
                        var_v0 = -1;
                        if (func_00192360(0x8F7) == 0) {
                            if ((D_00236CC0 != 0xFFFF) && ((D_00236CC0 & 0xF000) != 0xE000)) {
                                goto block_16;
                            }
                            (*(M2C_UNK (**)(M2C_UNK))0x100A68)(0);
                            (*(M2C_UNK (**)(M2C_UNK, M2C_UNK))0x100588)(0, 8);
                            (*(M2C_UNK (**)(M2C_UNK, M2C_UNK))0x100588)(1, 6);
                            (*(M2C_UNK (**)(M2C_UNK))0x100594)(0);
                            if (func_002220D8() != 0) {
                                (*(M2C_UNK (**)())0x10066C)();
                            }
                            var_s1 = 0xF;
                            var_v0_2 = D_00239DB4 + 0x1FC;
                            do {
                                *var_v0_2 = &sp10;
                                var_s1 -= 1;
                                var_v0_2 -= 0x20;
                            } while (var_s1 >= 0);
                            temp_s1 = D_00239DB4;
                            M2C_FIELD(temp_s1, s32 *, 0x194) = (s32) (M2C_FIELD(&D_00239DB8, s32 *, 0x58) - dptoli(dpdiv(dpmul(fptodp(M2C_FIELD(func_001FCDD8(), f32 *, 0xC)), 0x81E0 << 0x2F), D_00240C98)));
                            (*(M2C_UNK (**)(void *, M2C_UNK, M2C_UNK, M2C_UNK))0x100614)(temp_s1 + 0x180, 7, 0x21, 0xC180CCCD);
                            (*(M2C_UNK (**)(void *, M2C_UNK, M2C_UNK, M2C_UNK))0x100614)(D_00239DB4 + 0x1A0, 8, 0x21, 0xC181999A);
                            if (D_002373F8 == 0) {
                                if (func_002220D8() == 0) {
                                    return 1;
                                }
                                (*(M2C_UNK (**)())0x100670)();
                                return 1;
                            }
                            var_s2 = (M2C_FIELD((&D_002373F8 + M2C_FIELD(D_0023A358, s8 *, 0x669)), s8 *, 4) * 0x18) + temp_s2;
                            temp_v0 = func_001CCAD0(0x18, &D_002373F8);
                            temp_f22 = M2C_FIELD(temp_v0, f32 *, 0);
                            temp_f21 = -M2C_FIELD(temp_v0, f32 *, 8);
                            M2C_FIELD(D_00239DB4, s32 *, 0x14) = (s32) M2C_FIELD(&D_00239DB8, s32 *, 0x58);
                            func_00222518(&spD0, &spD4);
                            if (((M2C_FIELD(gFieldPad, s32 *, 0x10) & 0x208) == 0x200) && (spD4 == 0.0f)) {
                                temp_a0 = D_00236CC0;
                                if ((temp_a0 & 0xF000) == 0xE000) {
                                    MsgClose(temp_a0);
                                }
                                var_s1_2 = 0;
                                if (temp_a0 == 0xEF00) {
                                    var_s7 = (f32 *)0x230000;
                                    temp_v1 = D_0023A358;
loop_32:
                                    M2C_FIELD(temp_v1, u8 *, 0x669) = (u8) (M2C_FIELD(temp_v1, u8 *, 0x669) + 1);
                                    if (M2C_FIELD(D_0023A358, s8 *, 0x669) >= D_002373F8) {
                                        M2C_FIELD(D_0023A358, s8 *, 0x669) = 0;
                                    }
                                    if (func_00192360(((s8) (u8) M2C_FIELD(D_0023A358, s8 *, 0x669) + 0x860) & 0xFFFF) != 0) {
                                        var_s1_2 += 1;
                                        if (var_s1_2 >= D_002373F8) {

                                        } else {
                                            goto loop_32;
                                        }
                                    }
                                } else {
                                    var_s7 = (f32 *)0x230000;
                                }
                                D_002373F0 = 99999.0f;
                                var_s2 = D_0023A394 + (M2C_FIELD((&D_002373F8 + M2C_FIELD(D_0023A358, s8 *, 0x669)), s8 *, 4) * 0x18);
                            } else {
                                var_s7 = &D_002373EC;
                            }
                            sp4 = 0;
                            sp0 = M2C_FIELD(var_s2, f32 *, 0xC) - temp_f22;
                            sp8 = -M2C_FIELD(var_s2, f32 *, 0x14) - temp_f21;
                            temp_f0 = (*(f32 (**)(f32))0x100A4C)((*(f32 (**)(void *, void *))0x100730)(sp, sp));
                            if (temp_f0 > 0.0f) {
                                var_s6 = dptoli(dpdiv(dpmul(fptodp((*(f32 (**)(f32))0x101908)(sp0 / temp_f0)), 0x81E0 << 0x2F), D_00240CA0));
                                if (sp8 < 0.0f) {
                                    var_s6 = 0x8000 - var_s6;
                                }
                            }
                            temp_v0_2 = func_001CEE38(0);
                            if ((M2C_FIELD(temp_v0_2, f32 *, 0x14) == 0.0f) && (M2C_FIELD(temp_v0_2, f32 *, 0x18) == 0.0f) && (M2C_FIELD(temp_v0_2, f32 *, 0x1C) == 0.0f)) {
                                if (((f32) M2C_FIELD(gFieldPad, u16 *, 0x1A) == 0.0f) && ((f32) M2C_FIELD(gFieldPad, u16 *, 0x18) == 0.0f)) {
                                    temp_f0_2 = (*(f32 (**)(f32))0x101978)((f32) D_00239424);
                                    *(f32 *)0x246A7C = temp_f0_2;
                                    temp_s0 = D_00239DB4;
                                    M2C_FIELD(temp_s0, s32 *, 0x14) = (s32) (M2C_FIELD(temp_s0, s32 *, 0x14) + (var_s6 + dptoli(dpdiv(dpmul(fptodp(temp_f0_2), 0x81E0 << 0x2F), D_00240CA8))));
                                } else {
                                    goto block_50;
                                }
                            } else {
block_50:
                                M2C_FIELD(D_00239DB4, s32 *, 0x14) = (s32) (M2C_FIELD(D_00239DB4, s32 *, 0x14) + var_s6);
                            }
                            temp_f0_3 = temp_f22 - M2C_FIELD(var_s2, f32 *, 0xC);
                            temp_f12 = temp_f21 - -M2C_FIELD(var_s2, f32 *, 0x14);
                            *var_s7 = (*(s32 (**)())0x100A4C)((temp_f0_3 * temp_f0_3) + (temp_f12 * temp_f12));
                            if (D_002373F0 == 99999.0f) {
                                (*(M2C_UNK (**)(s32, M2C_UNK, M2C_UNK))0x10199C)(D_00236E1C, 0, 0x400);
                                temp_v0_3 = MsgTextCopy((M2C_FIELD(var_s2, u16 *, 4) - 0x3000) & 0xFFFF, D_00236E1C, 0);
                                if (temp_v0_3 != 0) {
                                    func_00196190(D_00236E1C, temp_v0_3);
                                    D_00236EA4 = 0x3C;
                                }
                            }
                            temp_f1 = *var_s7;
                            if (func_001FCDE8() >= 2) {
                                temp_f12_2 = *var_s7;
                                if (temp_f12_2 <= 1000.0f) {
                                    var_f0 = 0.0f;
                                    goto block_67;
                                }
                                temp_s0_2 = D_00239DB4;
                                if (temp_f12_2 <= 12000.0f) {
                                    temp_s1_2 = temp_s0_2 + 0x40;
                                    temp_f0_4 = dptofp(dpadd(fptodp(((temp_f12_2 - 1000.0f) / 11000.0f) * 0.7f), D_00240CB0));
                                    M2C_FIELD(temp_s1_2, f32 *, 0x10) = temp_f0_4;
                                    M2C_FIELD(temp_s0_2, f32 *, 0x4C) = temp_f0_4;
                                } else {
                                    goto block_66;
                                }
                            } else {
                                if (temp_f1 <= 7500.0f) {
                                    if (!(temp_f1 <= 1600.0f)) {
                                        var_f0 = (((temp_f1 - 1600.0f) / 5900.0f) * 0.2f) + 0.8f;
                                    } else {
                                        var_f0 = (temp_f1 / 1600.0f) * 0.8f;
                                    }
                                } else {
block_66:
                                    var_f0 = 1.0f;
                                }
block_67:
                                M2C_FIELD(D_00239DB4, f32 *, 0x4C) = var_f0;
                                M2C_FIELD(D_00239DB4, f32 *, 0x50) = var_f0;
                            }
                            D_002373F0 = *var_s7;
                            var_s1_3 = 0;
                            (*(s32 (**)())0x100614)(D_00239DB4, 1, 0x21, 0xC1800000);
                            var_s2_2 = 0x80;
                            (*(s32 (**)())0x100614)(D_00239DB4 + 0x40, 0, 0x21, 0xC181999A);
                            do {
                                if (var_s1_3 < D_002373F8) {
                                    if (func_00192360((var_s1_3 + 0x860) & 0xFFFF) != 0) {
                                        var_a1_2 = 6;
                                        goto block_77;
                                    }
                                    if (var_s1_3 == M2C_FIELD(D_0023A358, s8 *, 0x669)) {
                                        var_a1_2 = 5;
                                        goto block_77;
                                    }
                                    (*(s32 (**)())0x100614)(D_00239DB4 + var_s2_2, 2, 0x21, 0xC1800000);
                                } else {
                                    var_a1_2 = 6;
block_77:
                                    (*(s32 (**)())0x100614)(D_00239DB4 + var_s2_2, var_a1_2, 0x21, 0xC1800000);
                                }
                                var_s1_3 += 1;
                                var_s2_2 += 0x20;
                            } while (var_s1_3 < 8);
                            var_v0 = 0;
                            if (func_002220D8() != 0) {
                                (*(s32 (**)())0x100670)();
                                var_v0 = 0;
                            }
                            /* Duplicate return node #82. Try simplifying control flow for better match */
                            return var_v0;
                        }
                    }
                }
            }
        }
        return var_v0;
    }
block_16:
    D_00236EA4 = 0;
    return -1;
}
