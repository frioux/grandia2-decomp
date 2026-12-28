/* Parked: score 17679. m2c draft made to compile, not worked on by hand. Do not trust its logic, some case labels are missing. */
#include "common.h"

extern u8 jtbl_0016BFE0[];
extern s32 func_0015A538(void *, s32, s32, s32);
extern s32 D_00161B18;
extern f32 D_00166128;
extern s32 func_00159F08(void *, s32, s32);
extern s32 func_0015A028(void *, s32, s32);
extern s32 func_0015A0F8(void *, s32, s32, s32);
extern s32 func_0015A338(void *, s32, s32, s32);
extern s32 func_0015A698(void *, s32, s32, s32);

s32 func_00159610(void *arg0, s32 arg1, s32 arg2) {
    u8 sp[16];
    s32 sp4;
    s32 sp8;
    s32 spC;
    s32 var_a3_2;
    f32 *temp_a0_2;
    f32 *var_a0;
    f32 temp_f1;
    f32 temp_f1_2;
    f32 var_f20;
    f32 var_f20_2;
    f32 var_f2;
    s32 *var_v1;
    s32 temp_a1;
    s32 temp_a2;
    s32 temp_v0;
    s32 var_a1;
    s32 var_a1_2;
    s32 var_a1_3;
    s32 var_a1_4;
    s32 var_a2;
    s32 var_a2_2;
    s32 var_a3;
    s32 var_s0;
    s32 var_s2;
    s32 var_v0;
    s32 var_v1_2;
    u32 temp_a0;
    u8 *temp_v1;
    u8 *temp_v1_2;
    u8 *var_a0_2;
    u8 *var_a0_3;
    if (((*((s32 *) (((u8 *) arg0) + 0))) >= 4) && (arg1 != 1)) {
        var_f20 = 0.0f;
        var_a0 = &D_00166128;
        var_v1 = (s32 *) (((u8 *) (&D_00161B18)) + 0x48);
        var_a1 = 3;
        do {
            if ((*var_v1) >= 0x40) {
                var_f20 += *var_a0;
            }
            var_a0 += 0x1;
            var_a1 -= 1;
            var_v1 += 0x95;
        }
        while (var_a1 >= 0);
        if ((var_f20 > 0.0f) && ((((f32) (*((s32 (**)()) 0x101970))(var_a0, var_a1)) * 0.000030517578f) <= var_f20)) {
            var_a1_2 = 0;
            var_f20_2 = var_f20 * (((f32) (*((s32 (**)()) 0x101970))()) * 0.000030517578f);
            if (((*((s32 *) (((u8 *) (&D_00161B18)) + 0x48))) < 0x40) || ((var_f20_2 -= D_00166128, var_a2 = 1, !(var_f20_2 <= 0.0f)))) {
                loop_10:
                var_a1_2 += 1;
                var_a2 = var_a1_2 < 4;
                if (var_a2 != 0) {
                    if ((*((s32 *) (((u8 *) ((s32 *) (((u8 *) (&D_00161B18)) + (var_a1_2 * 0x254)))) + 0x48))) >= 0x40) {
                        var_f20_2 -= (&D_00166128)[var_a1_2];
                        if (var_f20_2 <= 0.0f) {
                            goto block_13;
                        }
                    }
                    goto loop_10;
                }
                goto block_16;
            }
            block_13:
            if (var_a2 != 0) {
                goto block_14;
            }
            goto block_17;
        }
        goto block_17;
    }
    block_16:
    block_17:
    if (arg1 == 2) {
        var_s2 = 0;
        goto block_25;
    }
    if ((arg1 != 1) || ((var_s2 = 0, ((*((s32 *) (((u8 *) arg0) + 0))) < 4) == 0))) {
        var_s2 = 4;
        if (arg1 == 0) {
            var_s0 = 0xC;
            if ((*((s32 *) (((u8 *) arg0) + 0))) >= 4) {
                var_s2 = 0;
                goto block_24;
            }
        } else {
            block_25:
            var_s0 = 0xC;
        }
    } else {
        block_24:
        var_s0 = 4;
    }
    var_a2_2 = 0;
    var_f2 = ((f32) (*((s32 (**)()) 0x101970))()) * 0.000030517578f;
    var_a0_2 = (s32 *) ((var_s2 * 0x254) + ((u8 *) (&D_00161B18)));
    if (var_s2 < var_s0) {
        var_a1_3 = var_s0 - var_s2;
        do {
            temp_v0 = *((s32 *) (((u8 *) var_a0_2) + 0x48));
            var_a1_3 -= 1;
            var_a0_2 += 0x254;
            var_a2_2 = (temp_v0 >= 0x40) ? (var_a2_2 + 1) : (var_a2_2);
        }
        while (var_a1_3 != 0);
    }
    if (var_a2_2 == 0) {
        goto block_30;
    }
    temp_a2 = var_s0 - 1;
    temp_f1 = 1.0f / ((f32) var_a2_2);
    var_a1_4 = var_s2;
    var_a0_3 = (s32 *) ((var_s2 * 0x254) + ((u8 *) (&D_00161B18)));
    if (var_s2 < temp_a2) {
        var_v1_2 = arg2 & 0xFF;
        if ((*((s32 *) (((u8 *) var_a0_3) + 0x48))) >= 0x40) {
            var_f2 -= temp_f1;
            if (!(var_f2 <= 0.0f)) {
                var_v1_2 = arg2 & 0xFF;
                goto loop_35;
            }
        } else {
            loop_35:
            var_a1_4 += 1;
            var_a0_3 += 0x254;
            if (var_a1_4 < temp_a2) {
                if (((*((s32 *) (((u8 *) var_a0_3) + 0x48))) >= 0x40) && ((var_f2 -= temp_f1, var_f2 <= 0.0f))) {
                } else {
                    goto loop_35;
                }
            }
        }
    } else {
        var_v1_2 = arg2 & 0xFF;
    }
    temp_a0 = var_v1_2 - 1;
    spC = var_a1_4;
    sp4 = -1;
    sp8 = -1;
    if (temp_a0 < 0x29U) {
        temp_a0_2 = *((s32 *) ((temp_a0 * 4) + jtbl_0016BFE0));
        switch (var_v1_2) {
            case 3:
                block_30:
            var_v0 = *((s32 *) (((u8 *) arg0) + 0));
                goto block_104;
            case 4:
                func_00159F08(sp, var_s2, var_s0);
                block_97:
            temp_f1_2 = ((f32) (*((s32 (**)()) 0x101970))()) * 0.000030517578f;
                if ((arg2 >= 0x1000) || (temp_f1_2 < 0.5f)) {
                if (sp4 >= 0) {
                    return sp4;
                }
                goto block_103;
            }
                var_v0 = sp8;
                if ((!(temp_f1_2 < 0.8f)) || (var_v0 < 0)) {
                goto block_103;
            }
                return var_v0;
            case 5:
                func_0015A028(sp, var_s2, var_s0);
                goto block_97;
            case 6:
                var_v0 = spC;
                if ((((f32) (*((s32 (**)()) 0x101970))(temp_a0_2, var_a1_4, temp_a2)) * 0.000030517578f) < 0.6f) {
                var_a1_2 = *((s32 *) (((u8 *) arg0) + 0x5C));
                var_v0 = spC;
                if (var_a1_2 >= var_s2) {
                    if (var_a1_2 < var_s0) {
                        var_v0 = spC;
                        if ((*((s32 *) (((u8 *) (((s32 *) (((u8 *) (&D_00161B18)) + 0x1B18)) + (var_a1_2 * 0x254))) + 0x48))) < 0x40) {
                        } else {
                            block_14:
                            var_v0 = var_a1_2;
                        }
                    } else {
                        goto block_103;
                    }
                }
            }
                goto block_104;
            case 7:
                func_0015A0F8(sp, var_s2, var_s0, 0);
                goto block_97;
            case 8:
                func_0015A0F8(sp, var_s2, var_s0, 1);
                goto block_97;
            case 9:
                var_a3 = 0;
                block_96:
            func_0015A338(sp, var_s2, var_s0, var_a3);
                goto block_97;
            case 10:
                var_a3 = 0x100;
                goto block_96;
            case 11:
                var_a3 = 1;
                goto block_96;
            case 12:
                var_a3 = 0x101;
                goto block_96;
            case 13:
                var_a3 = 2;
                goto block_96;
            case 14:
                var_a3 = 0x102;
                goto block_96;
            case 15:
                var_a3 = 3;
                goto block_96;
            case 16:
                var_a3 = 0x103;
                goto block_96;
            case 17:
                var_a3 = 4;
                goto block_96;
            case 18:
                var_a3 = 0x104;
                goto block_96;
            case 19:
                func_0015A538(sp, var_s2, var_s0, 1);
                goto block_97;
            case 20:
                var_a3_2 = 1;
                block_83:
            func_0015A538(sp, var_s2, var_s0, var_a3_2);
                goto block_97;
            case 21:
                func_0015A698(sp, var_s2, var_s0, 0);
                goto block_97;
            case 22:
                func_0015A698(sp, var_s2, var_s0, 0x100);
                goto block_97;
            case 23:
                func_0015A698(sp, var_s2, var_s0, 1);
                goto block_97;
            case 24:
                func_0015A698(sp, var_s2, var_s0, 0x101);
                goto block_97;
            case 25:
                func_0015A698(sp, var_s2, var_s0, 2);
                goto block_97;
            case 26:
                func_0015A698(sp, var_s2, var_s0, 0x102);
                goto block_97;
            case 27:
                func_0015A698(sp, var_s2, var_s0, 3);
                goto block_97;
            case 28:
                func_0015A698(sp, var_s2, var_s0, 0x103);
                goto block_97;
            case 29:
                func_0015A538(sp, var_s2, var_s0, 0x40);
                func_0015A538(sp, var_s2, var_s0, 0x20);
                if ((sp4 >= 0) && ((sp4 < 0) || ((((f32) (*((s32 (**)()) 0x101970))()) * 0.000030517578f) < 0.5f))) {
                spC = sp4;
                sp8 = sp4;
            }
                goto block_97;
            case 30:
                var_a3_2 = 0x60;
                goto block_83;
            case 31:
                var_a3_2 = 0x40;
                goto block_83;
            case 32:
                var_a3_2 = 0x20;
                goto block_83;
            case 33:
                func_0015A538(sp, var_s2, var_s0, 4);
                goto block_97;
            case 34:
                var_a3_2 = 4;
                goto block_83;
            case 35:
                func_0015A538(sp, var_s2, var_s0, 2);
                goto block_97;
            case 36:
                var_a3_2 = 2;
                goto block_83;
            case 37:
                var_v0 = spC;
                if ((*((s32 *) (((u8 *) ((s32 *) (((u8 *) (&D_00161B18)) + 0x1B18))) + 0x48))) >= 0x40) {
                var_v0 = 0;
            }
                goto block_104;
            case 38:
                temp_v1 = (s32 *) (((u8 *) (&D_00161B18)) + 0x1B18);
                var_a1_2 = *((s32 *) (((u8 *) (temp_v1 + (spC * 0x254))) + 4));
                if (var_a1_2 > 0) {
                var_v0 = spC;
                if ((*((s32 *) (((u8 *) ((var_a1_2 * 0x254) + temp_v1)) + 0x48))) < 0x40) {
                } else {
                    goto block_14;
                }
            } else {
                block_93:
                var_v0 = spC;
            }
                goto block_104;
            case 39:
                if (((((f32) (*((s32 (**)()) 0x101970))(temp_a0_2, var_a1_4, temp_a2)) * 0.000030517578f) < 0.6f) && ((temp_v1_2 = (s32 *) (((u8 *) (&D_00161B18)) + 0x1B18), temp_a1 = *((s32 *) (((u8 *) (temp_v1_2 + (spC * 0x254))) + 4)), temp_a1 > 0))) {
                var_v0 = spC;
                if ((*((s32 *) (((u8 *) ((temp_a1 * 0x254) + temp_v1_2)) + 0x48))) >= 0x40) {
                    var_v0 = temp_a1;
                }
            } else {
                goto block_93;
            }
                goto block_104;
            case 40:
                var_a3 = 5;
                goto block_96;
            case 41:
                var_a3 = 6;
                goto block_96;
        }
    } else {
        ;
        ;
        block_103:
        var_v0 = spC;
        block_104:
        return var_v0;
    }
}
