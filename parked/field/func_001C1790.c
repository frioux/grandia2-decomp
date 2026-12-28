/* Score 25336: m2c draft, only repaired until it compiles. Types and control
   flow are not worked out yet. */
#include "common.h"

#define M2C_FIELD(base, type, offset) (*(type)((u8 *)(base) + (offset)))
#define M2C_UNK s32
#define M2C_ERROR(msg) 0
#ifndef NULL
#define NULL 0
#endif

s32 MsgPlaySound();
M2C_UNK TextDrawSjisProportional(s32, M2C_UNK *, M2C_UNK, M2C_UNK); /* extern */
M2C_UNK func_001A3E50(M2C_UNK);                     /* extern */
M2C_UNK MenuDrawItemName(s32, M2C_UNK);                /* extern */
M2C_UNK MenuDrawItemDescription(s32, M2C_UNK);                /* extern */
M2C_UNK func_001AA908(s32, s32, s32, s32);          /* extern */
M2C_UNK func_001C2A88();                            /* extern */
s32 func_001C2C08();
M2C_UNK func_001C3388(M2C_UNK);                     /* extern */
s32 func_001C3698();
s32 func_001C3DC0();
s32 func_001C5698(s32, s32, M2C_UNK, M2C_UNK);      /* extern */
s32 func_001C57C0();
s32 func_001C8838(s32, s32);                        /* extern */
M2C_UNK func_001C8998(s32, M2C_UNK, s16, M2C_UNK);  /* extern */
extern s32 D_0023739C;
extern M2C_UNK D_002373A0;
extern s32 D_00238268;
extern s32 D_00238970;
extern s32 D_00238974;
extern M2C_UNK gMenuTextTexList;
extern s32 D_00239830;
extern s32 gMembers;
extern M2C_UNK D_246BC8;
extern M2C_UNK D_246BF8;
extern u8 *gFieldPad;
extern u8 gFieldShopOpen;

void func_001C1790(void) {
    s32 sp0;
    s32 sp4;
    s32 sp8;
    s32 spC;
    s32 sp10 = M2C_FIELD(&D_246BC8, s32 *, 0x28);
    s32 sp20;
    M2C_UNK *var_a0;
    M2C_UNK *var_a0_2;
    s32 *temp_s0_2;
    s32 *temp_s6_2;
    s32 *var_a2;
    s32 temp_a0;
    s32 temp_a0_2;
    s32 temp_a0_3;
    s32 temp_a0_4;
    s32 temp_a0_5;
    s32 temp_a0_6;
    s32 temp_a0_7;
    s32 temp_a0_8;
    s32 temp_a0_9;
    s32 temp_a1;
    s32 temp_a1_2;
    s32 temp_a1_3;
    s32 temp_a1_4;
    s32 temp_a1_5;
    s32 temp_a2;
    s32 temp_a2_2;
    s32 temp_a3;
    s32 temp_a3_2;
    s32 temp_fp = *((spC * 4) + &D_002373A0);
    s32 temp_s0;
    s32 temp_s0_3;
    s32 temp_s3;
    s32 temp_s3_2;
    s32 temp_s3_3;
    s32 temp_s3_4;
    s32 temp_s4;
    s32 temp_s4_2;
    s32 temp_s4_3;
    s32 temp_s5;
    s32 temp_s6;
    s32 temp_v0;
    s32 temp_v0_2;
    s32 temp_v0_3;
    s32 temp_v0_4;
    s32 temp_v0_5;
    s32 temp_v0_6;
    s32 temp_v1;
    s32 temp_v1_2;
    s32 temp_v1_4;
    s32 temp_v1_5;
    s32 temp_v1_6;
    s32 var_a1;
    s32 var_s0;
    s32 var_s0_2;
    s32 var_s2;
    s32 var_s2_2;
    s32 var_s2_3;
    s32 var_s3;
    s32 var_s4;
    s32 var_s5;
    s32 var_v0;
    s32 var_v0_2;
    s32 var_v0_3;
    s32 var_v0_4;
    s32 var_v0_5;
    s32 var_v0_6;
    u8 *temp_v1_3;

    spC = M2C_FIELD(&D_246BC8, s32 *, 0x1C);
    temp_a0 = *(s32 *)0x246BC8;
    sp0 = temp_a0;
    sp4 = M2C_FIELD(&D_246BC8, s32 *, 4);
    temp_a2 = temp_fp * 0x6C;
    var_s2 = M2C_FIELD(&D_246BC8, s32 *, 0x10);
    var_s5 = M2C_FIELD(&D_246BC8, s32 *, 0x14);
    sp8 = M2C_FIELD(&D_246BC8, s32 *, 0x18);
    temp_s6 = gMembers + temp_a2;
    var_s4 = M2C_FIELD(&D_246BC8, s32 *, 0x20);
    var_s3 = M2C_FIELD(&D_246BC8, s32 *, 0x24);
    func_001AA908(temp_a0, M2C_FIELD(&D_246BC8, s32 *, 4), temp_a2, M2C_FIELD(&D_246BC8, s32 *, 0x18));
    switch (D_00239830) {                           /* switch 1; irregular */
    case 0xA000:                                    /* switch 1 */
        temp_a2_2 = M2C_FIELD(gFieldPad, s32 *, 0x10);
        if (temp_a2_2 & 4) {
            M2C_FIELD(&D_00238268, s32 *, 0) = 0;
            var_s3 = 0;
            var_s5 = 0;
            switch (sp0) {                          /* switch 2; irregular */
            case 0:                                 /* switch 2 */
                var_s5 = 0;
                MsgPlaySound(2, D_00239830, temp_a2_2);
                D_00239830 = 0xA100;
                break;
            case 1:                                 /* switch 2 */
                MsgPlaySound(2);
                D_00239830 = 0xA200;
                break;
            case 2:                                 /* switch 2 */
                MsgPlaySound(2, D_00239830, temp_a2_2);
                gFieldShopOpen = 3;
                func_001A3E50(1);
                func_001C3698(0x11);
                func_001C3388(0x11);
                break;
            }
            if (((M2C_UNK *) D_00239830 != (M2C_UNK *)0xA000) || (gFieldShopOpen == 3)) {
                func_001C2C08((M2C_UNK *) D_00239830, (M2C_UNK *) D_00239830);
            }
        } else if (temp_a2_2 & 2) {
            MsgPlaySound(3, sp0, temp_a2_2);
            gFieldShopOpen = 3;
            func_001A3E50(1);
            func_001C3698(0x11);
            func_001C3388(0x11);
        } else {
            temp_a1 = (temp_a2_2 & 0x20) ? (sp0 + 1) : sp0;
            sp0 = temp_a1;
            sp0 = (temp_a2_2 & 0x10) ? (temp_a1 - 1) : temp_a1;
            temp_a3 = (sp0 <= -1) ? 2 : sp0;
            sp0 = temp_a3;
            sp0 = (temp_a3 >= 3) ? 0 : temp_a3;
            if (temp_a2_2 & 0x30) {
block_143:
                MsgPlaySound(1);
            }
        }
        break;
    case 0xA100:                                    /* switch 1 */
        temp_a0_2 = M2C_FIELD(gFieldPad, s32 *, 0x10);
        if (temp_a0_2 & 4) {
            if (var_s2 != 5) {
                if (*((var_s2 * 4) + &D_246BF8) != 0) {
                    MsgPlaySound(2);
                    var_v0 = 0xA110;
                    var_a0 = (M2C_UNK *)0xA110;
                    goto block_129;
                }
block_165:
                MsgPlaySound(4);
            } else {
                goto block_128;
            }
        } else if (!(temp_a0_2 & 2)) {
            if (temp_a0_2 & 0x30) {
                MsgPlaySound(1);
                temp_v0 = M2C_FIELD(gFieldPad, s32 *, 0x10);
                if (temp_v0 & 0x20) {
                    var_s2_2 = var_s2 + 1;
                    if (*((var_s2_2 * 4) + &D_246BF8) == 0) {
                        var_v0_2 = var_s2_2 < 6;
                        if (var_s2_2 < 5) {
                            var_s2_2 += 1;
loop_45:
                            if (*((var_s2_2 * 4) + &D_246BF8) == 0) {
                                if (var_s2_2 < 5) {
                                    var_s2_2 += 1;
                                    goto loop_45;
                                }
                            }
                            goto block_50;
                        }
                    } else {
block_50:
                        var_v0_2 = var_s2_2 < 6;
                    }
                    M2C_FIELD(&D_00238268, s32 *, 0) = 0;
                    var_s2 = (var_v0_2 == 0) ? 0 : var_s2_2;
                    goto block_63;
                }
                if (temp_v0 & 0x10) {
                    var_s2_3 = var_s2 - 1;
                    if (*((var_s2_3 * 4) + &D_246BF8) == 0) {
                        if (var_s2_3 >= 0) {
                            var_s2_3 -= 1;
loop_56:
                            if (*((var_s2_3 * 4) + &D_246BF8) == 0) {
                                if (var_s2_3 >= 0) {
                                    var_s2_3 -= 1;
                                    goto loop_56;
                                }
                            }
                        }
                    }
                    M2C_FIELD(&D_00238268, s32 *, 0) = 0;
                    var_s2 = (var_s2_3 <= -1) ? 5 : var_s2_3;
block_63:
                    var_s5 = 0;
                    func_001C3DC0(0, var_s2, &D_00238268);
                }
            }
        } else {
block_128:
            MsgPlaySound(3);
            var_v0 = 0xA000;
            var_a0 = (M2C_UNK *)0xA000;
block_129:
            D_00239830 = var_v0;
            func_001C2C08(var_a0);
        }
        break;
    case 0xA110:                                    /* switch 1 */
        temp_a0_3 = M2C_FIELD(gFieldPad, s32 *, 0x10);
        if (temp_a0_3 & 4) {
            sp8 = 0;
            if (func_001C5698(var_s2, var_s5, 1, 1) != -1) {
                MsgPlaySound(2);
                D_00239830 = 0xA120;
                func_001C2C08((M2C_UNK *)0xA120);
                func_001C3698(0x20);
                func_001C3388(0x20);
            } else {
                MsgPlaySound(4);
            }
            var_a2 = &D_00238268;
            var_s0 = var_s2 * 4;
            M2C_FIELD(gFieldPad, s32 *, 0x10) = 0;
        } else if (temp_a0_3 & 2) {
            sp20 = 0x240000;
            MsgPlaySound(3);
            D_00239830 = 0xA100;
            func_001C2C08((M2C_UNK *)0xA100);
            var_s0 = var_s2 * 4;
            M2C_FIELD(gFieldPad, s32 *, 0x10) = 0;
            var_a2 = (s32 *)0x240000;
        } else {
            if (temp_a0_3 & 0x20) {
                var_s5 += 1;
                goto block_80;
            }
            if (temp_a0_3 & 0x10) {
                var_s5 -= 1;
                goto block_80;
            }
            if (temp_a0_3 & 0x80) {
                var_s0 = var_s2 * 4;
                var_a2 = &D_00238268;
                if (*(var_s0 + &D_246BF8) >= 7) {
                    M2C_FIELD(&D_00238268, s32 *, 0) = 6;
                    var_s5 = 6;
                    sp20 = (s32) &D_00238268;
                    func_001C3DC0(6, var_s2, &D_00238268);
                    var_a2 = &D_00238268;
                }
            } else if (temp_a0_3 & 0x40) {
                M2C_FIELD(&D_00238268, s32 *, 0) = 0;
                sp20 = (s32) &D_00238268;
                func_001C3DC0(0, var_s2, &D_00238268);
                var_s5 = 0;
                var_s0 = var_s2 * 4;
                var_a2 = &D_00238268;
            } else {
block_80:
                var_a2 = &D_00238268;
                var_s0 = var_s2 * 4;
            }
        }
        temp_a0_4 = *(var_s0 + &D_246BF8);
        temp_s5 = (var_s5 <= -1) ? 0 : var_s5;
        temp_a1_2 = M2C_FIELD(var_a2, s32 *, 0);
        var_s5 = (temp_s5 >= temp_a0_4) ? (temp_a0_4 - 1) : temp_s5;
        var_v0_3 = var_s5 < temp_a1_2;
        if (var_s5 >= (temp_a1_2 + 6)) {
            temp_v0_2 = var_s5 - 5;
            M2C_FIELD(var_a2, s32 *, 0) = temp_v0_2;
            sp20 = (s32) var_a2;
            func_001C3DC0(temp_v0_2, var_s2, var_a2);
            var_v0_3 = var_s5 < M2C_FIELD(var_a2, s32 *, -0x7D98);
        }
        if (var_v0_3 != 0) {
            *var_a2 = var_s5;
            func_001C3DC0(var_s5, var_s2, var_a2);
        }
        if (M2C_FIELD(gFieldPad, s32 *, 0x10) & 0xF0) {
            if (var_s5 != M2C_FIELD(&D_246BC8, s32 *, 0x14)) {
                MsgPlaySound(1);
                var_s0_2 = ((var_s2 << 8) + var_s5) * 4;
                MenuDrawItemName(*(s32 *)((s32)var_s0_2 + *(s32 *)0x246C0C), 9);
                var_v0_4 = *(s32 *)0x246C0C;
block_195:
                MenuDrawItemDescription(*(s32 *)((s32)var_s0_2 + (s32)var_v0_4), 0);
            } else {
                goto block_165;
            }
        }
        break;
    case 0xA120:                                    /* switch 1 */
        if (sp4 != 0) {
            if (M2C_FIELD(gFieldPad, s32 *, 0x10) & 6) {
                sp4 = 0;
                MsgPlaySound(2);
                sp8 = 0;
                var_a0_2 = (M2C_UNK *)0xA110;
                D_00239830 = 0xA110;
                goto block_198;
            }
        } else {
            temp_v1 = M2C_FIELD(gFieldPad, s32 *, 0x10);
            if (temp_v1 & 4) {
                if ((u32) var_s2 < 2U) {
                    if (sp8 != 0) {
                        if (func_001C5698(var_s2, var_s5, 0, 1) != -1) {
                            sp4 = 1;
                            goto block_103;
                        }
                        goto block_100;
                    }
                    MsgPlaySound(2, sp8);
                    D_00239830 = 0xA130;
                    func_001C2C08((M2C_UNK *)0xA130);
                    func_001C3698(0x30);
                    func_001C3388(0x30);
                } else if (sp8 != 0) {
                    if (func_001C5698(var_s2, var_s5, 0, 5) != -1) {
                        sp4 = 1;
                        goto block_103;
                    }
block_100:
                    MsgPlaySound(4);
                } else if (func_001C5698(var_s2, var_s5, 0, 1) != -1) {
                    sp4 = 1;
block_103:
                    MsgPlaySound(0xB);
                    func_001C3DC0(M2C_FIELD(&D_00238268, s32 *, 0), var_s2);
                } else {
                    MsgPlaySound(4, 1);
                }
                if (sp4 != 0) {
block_118:
                    TextDrawSjisProportional(D_00238970, &gMenuTextTexList, 0xA, 0x100);
                }
            } else if (temp_v1 & 2) {
                sp8 = 0;
                MsgPlaySound(3);
                var_a0_2 = (M2C_UNK *)0xA110;
                D_00239830 = 0xA110;
block_198:
                func_001C2C08(var_a0_2);
block_199:
                func_001C3698(0x21);
block_200:
                func_001C3388(0x21);
            } else if (temp_v1 & 0x30) {
                sp8 ^= 1;
                MsgPlaySound(1);
            }
        }
        break;
    case 0xA130:                                    /* switch 1 */
        if (sp4 != 0) {
            if (M2C_FIELD(gFieldPad, s32 *, 0x10) & 6) {
                sp4 = 0;
                MsgPlaySound(2);
                D_00239830 = 0xA110;
                func_001C2C08((M2C_UNK *)0xA110);
                func_001C3698(0x32);
                func_001C3388(0x32);
            }
        } else {
            temp_a1_3 = M2C_FIELD(gFieldPad, s32 *, 0x10);
            if (temp_a1_3 & 4) {
                temp_s0 = ((var_s2 << 8) + var_s5) * 4;
                if (func_001C8838(temp_fp, *(s32 *)(temp_s0 + *(s32 *)(s32)0x246C0C)) != 0) {
                    if (func_001C5698(var_s2, var_s5, 0, 1) != -1) {
                        sp4 = 1;
                        MsgPlaySound(0xB, 1);
                        func_001C3DC0(M2C_FIELD(&D_00238268, s32 *, 0), var_s2);
                        func_001C8998(temp_s6, -1, *(s32 *)(temp_s0 + *(s32 *)(s32)0x246C0C), 1);
                        goto block_118;
                    }
                    goto block_165;
                }
                TextDrawSjisProportional(D_00238974, &gMenuTextTexList, 0xA, 0x100);
                sp4 = 2;
                MsgPlaySound(4);
            } else if (temp_a1_3 & 2) {
                MsgPlaySound(3, temp_a1_3);
                D_00239830 = 0xA120;
                func_001C2C08((M2C_UNK *)0xA120);
                func_001C3698(0x31);
                func_001C3388(0x31);
            } else {
                spC = (temp_a1_3 & 0x40) ? (spC - 1) : spC;
                temp_a3_2 = (temp_a1_3 & 0x80) ? (spC + 1) : spC;
                spC = temp_a3_2;
                if (temp_a3_2 < 0) {
                    spC = D_0023739C - 1;
                }
                spC = (spC >= D_0023739C) ? 0 : spC;
                if (temp_a1_3 & 0xC0) {
                    goto block_143;
                }
            }
        }
        break;
    case 0xA200:                                    /* switch 1 */
        temp_a0_5 = M2C_FIELD(gFieldPad, s32 *, 0x10);
        if (temp_a0_5 & 2) {
            goto block_128;
        }
        if (temp_a0_5 & 4) {
            if (var_s4 != 5) {
                if (*((var_s4 * 4) + &D_246BF8) != 0) {
                    MsgPlaySound(2);
                    var_v0_5 = 0xA210;
                    goto block_136;
                }
                MsgPlaySound(4);
            } else {
                MsgPlaySound(3);
                var_v0_5 = 0xA000;
block_136:
                D_00239830 = var_v0_5;
            }
            func_001C2C08((M2C_UNK *) D_00239830);
        } else {
            if (temp_a0_5 & 0x20) {
                temp_s4 = var_s4 + 1;
                M2C_FIELD(&D_00238268, s32 *, 0) = 0;
                var_s4 = (temp_s4 >= 6) ? 0 : temp_s4;
                var_s3 = 0;
                func_001C3DC0(0, var_s4);
            } else if (temp_a0_5 & 0x10) {
                temp_s4_2 = var_s4 - 1;
                M2C_FIELD(&D_00238268, s32 *, 0) = 0;
                var_s4 = (temp_s4_2 <= -1) ? 5 : temp_s4_2;
                var_s3 = 0;
                func_001C3DC0(0, var_s4);
            }
            if (M2C_FIELD(gFieldPad, s32 *, 0x10) & 0x30) {
                goto block_143;
            }
        }
        break;
    case 0xA210:                                    /* switch 1 */
        temp_a0_6 = M2C_FIELD(gFieldPad, s32 *, 0x10);
        if (temp_a0_6 & 2) {
            MsgPlaySound(3);
            D_00239830 = 0xA200;
            func_001C2C08((M2C_UNK *)0xA200);
        } else if (temp_a0_6 & 4) {
            if (func_001C57C0(*(s32 *)((((var_s4 << 8) + var_s3) * 4) + *(s32 *)(s32)0x246C0C), 1, 0) != -1) {
                D_00239830 = 0xA220;
                func_001C2C08((M2C_UNK *)0xA220);
                MsgPlaySound(2);
                func_001C3698(0x20);
                func_001C3388(0x20);
            } else {
                MsgPlaySound(4);
            }
        } else {
            temp_s3 = (temp_a0_6 & 0x20) ? (var_s3 + 1) : var_s3;
            var_s3 = (temp_a0_6 & 0x10) ? (temp_s3 - 1) : temp_s3;
        }
        temp_s0_2 = (var_s4 * 4) + &D_246BF8;
        temp_v1_2 = *temp_s0_2;
        temp_s3_2 = (var_s3 <= -1) ? 0 : var_s3;
        var_a1 = M2C_FIELD(&D_00238268, s32 *, 0);
        var_s3 = (temp_s3_2 >= temp_v1_2) ? (temp_v1_2 - 1) : temp_s3_2;
        if (var_s3 >= (var_a1 + 6)) {
            temp_v0_3 = var_a1 + 1;
            sp20 = (s32) &D_00238268;
            M2C_FIELD(&D_00238268, s32 *, 0) = temp_v0_3;
            func_001C3DC0(temp_v0_3, var_s4, &D_00238268);
            var_a1 = M2C_FIELD(&D_00238268, s32 *, -0x7D98);
        }
        temp_a0_7 = var_a1 - 1;
        if (var_s3 < var_a1) {
            M2C_FIELD(&D_00238268, s32 *, 0) = temp_a0_7;
            func_001C3DC0(temp_a0_7, var_s4, &D_00238268);
        }
        temp_v1_3 = gFieldPad;
        if (M2C_FIELD(temp_v1_3, s32 *, 0x10) & 0x80) {
            temp_v1_4 = *temp_s0_2;
            temp_s3_3 = var_s3 + 6;
            if (temp_v1_4 < 7) {
                var_s3 = 0;
            } else {
                temp_v1_5 = temp_v1_4 - 6;
                var_s3 = (temp_s3_3 >= temp_v1_5) ? temp_v1_5 : temp_s3_3;
            }
            M2C_FIELD(&D_00238268, s32 *, 0) = var_s3;
            func_001C3DC0(var_s3, var_s4);
        }
        if (M2C_FIELD(temp_v1_3, s32 *, 0x10) & 0x40) {
            temp_s3_4 = var_s3 - 6;
            var_s3 = (temp_s3_4 <= -1) ? 0 : temp_s3_4;
            M2C_FIELD(&D_00238268, s32 *, 0) = var_s3;
            func_001C3DC0(var_s3, var_s4);
        }
        if (M2C_FIELD(temp_v1_3, s32 *, 0x10) & 0xF0) {
            if (var_s3 != M2C_FIELD(&D_246BC8, s32 *, 0x24)) {
                MsgPlaySound(1, (s32) &D_246BC8);
                var_s0_2 = ((var_s4 << 8) + var_s3) * 4;
                MenuDrawItemName(*(s32 *)(var_s0_2 + *(s32 *)(s32)0x246C0C), 9);
                var_v0_4 = *(s32 *)(s32)0x246C0C;
                goto block_195;
            }
            goto block_165;
        }
        break;
    case 0xA220:                                    /* switch 1 */
        if (sp4 != 0) {
            if (M2C_FIELD(gFieldPad, s32 *, 0x10) & 6) {
                sp4 = 0;
                MsgPlaySound(2);
                temp_v0_4 = *((var_s4 * 4) + &D_246BF8);
                if (var_s3 < temp_v0_4) {
                    D_00239830 = 0xA210;
                    func_001C3698(0x21, &D_246BF8);
                    sp10 = 0;
                    goto block_200;
                }
                if (temp_v0_4 == 0) {
                    do {
                        temp_s4_3 = var_s4 + 1;
                        var_s4 = (temp_s4_3 >= 6) ? 0 : temp_s4_3;
                    } while (*((var_s4 * 4) + &D_246BF8) == 0);
                    D_00239830 = 0xA200;
                    var_s3 = 0;
                    sp20 = 0x240000;
                    func_001C2C08((M2C_UNK *)0xA200, &D_246BF8, 0x240000);
                    *(s32 *)0x238268 = 0;
                    func_001C3DC0(0, var_s4, (s32 *)0x240000);
                    goto block_199;
                }
            }
        } else {
            temp_v1_6 = M2C_FIELD(gFieldPad, s32 *, 0x10);
            if (temp_v1_6 & 4) {
                temp_s0_3 = var_s4 << 8;
                if (sp10 == 0) {
                    var_v0_6 = func_001C57C0(*(s32 *)(((temp_s0_3 + var_s3) * 4) + *(s32 *)(s32)0x246C0C), 0, 0, sp4);
                } else {
                    var_v0_6 = func_001C57C0(*(s32 *)(((temp_s0_3 + var_s3) * 4) + *(s32 *)(s32)0x246C0C), 0, 1, sp4);
                }
                if (var_v0_6 != -1) {
                    TextDrawSjisProportional(D_00238970, &gMenuTextTexList, 0xA, 0x100);
                    sp4 = 1;
                    func_001C2A88();
                    MsgPlaySound(0xB);
                } else {
                    MsgPlaySound(4);
                }
                temp_s6_2 = (var_s4 * 4) + &D_246BF8;
                temp_a0_8 = *temp_s6_2;
                var_s3 = (var_s3 <= -1) ? 0 : var_s3;
                if (var_s3 >= temp_a0_8) {
                    if (temp_a0_8 != 0) {
                        var_s3 = temp_a0_8 - 1;
                        goto block_186;
                    }
                } else {
block_186:
                    temp_a1_4 = M2C_FIELD(&D_00238268, s32 *, 0);
                    temp_v0_5 = temp_a1_4 + 1;
                    if ((temp_a1_4 + 6) < var_s3) {
                        M2C_FIELD(&D_00238268, s32 *, 0) = temp_v0_5;
                        func_001C3DC0(temp_v0_5, var_s4);
                    }
                    temp_v0_6 = temp_a1_4 - 1;
                    if (var_s3 < temp_a1_4) {
                        M2C_FIELD(&D_00238268, s32 *, 0) = temp_v0_6;
                        func_001C3DC0(temp_v0_6, var_s4);
                    }
                    temp_a0_9 = M2C_FIELD(&D_00238268, s32 *, 0);
                    if (*temp_s6_2 < (temp_a1_4 + 6)) {
                        if (temp_a1_4 != 0) {
                            M2C_FIELD(&D_00238268, s32 *, 0) = temp_a1_4 - 1;
                        }
                        func_001C3DC0(temp_a0_9, var_s4);
                    }
                    func_001C3DC0(temp_a0_9, var_s4);
                    var_s0_2 = (temp_s0_3 + var_s3) * 4;
                    MenuDrawItemName(*(s32 *)(var_s0_2 + *(s32 *)(s32)0x246C0C), 9);
                    var_v0_4 = *(s32 *)(s32)0x246C0C;
                    goto block_195;
                }
            } else {
                if (temp_v1_6 & 2) {
                    sp10 = 0;
                    MsgPlaySound(3);
                    D_00239830 = 0xA210;
                    var_a0_2 = (M2C_UNK *)0xA210;
                    goto block_198;
                }
                if (temp_v1_6 & 0x30) {
                    temp_a1_5 = sp10 ^ 1;
                    sp10 = temp_a1_5;
                    MsgPlaySound(1, temp_a1_5);
                }
            }
        }
        break;
    }
    *(s32 *)0x246BC8 = sp0;
    *(s32 *)0x240028 = sp10;
    *(s32 *)0x240010 = var_s2;
    *(s32 *)0x240014 = var_s5;
    *(s32 *)0x240004 = sp4;
    *(s32 *)0x240018 = sp8;
    *(s32 *)0x240020 = var_s4;
    *(s32 *)0x240024 = var_s3;
    *(s32 *)0x24001C = spC;
}
