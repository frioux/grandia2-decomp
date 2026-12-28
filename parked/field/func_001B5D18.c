/* Score 30986: m2c draft, only repaired until it compiles. Types and control
   flow are not worked out yet. */
#include "common.h"

#define M2C_FIELD(base, type, offset) (*(type)((u8 *)(base) + (offset)))
#define M2C_UNK s32
#define M2C_BITWISE(type, x) ((type)(x))
#define M2C_ERROR(msg) 0
#ifndef NULL
#define NULL 0
#endif

M2C_UNK DrawSprite2D(void *, M2C_UNK, M2C_UNK, M2C_UNK); /* extern */
M2C_UNK func_001A14E8(s32, s32);                    /* extern */
M2C_UNK MenuSortByRank(s32, s32 *, M2C_UNK);         /* extern */
M2C_UNK func_001B4E10(u32, f32, f32);               /* extern */
M2C_UNK func_001B4FD0(s64, s32, s32, s8);           /* extern */
M2C_UNK func_001BBC70(M2C_UNK *, M2C_UNK, f32, f32); /* extern */
s32 func_001BBCC8();
M2C_UNK func_001BBEA8(M2C_UNK, M2C_UNK, f32, f32);  /* extern */
M2C_UNK func_001BE7E0(s32, void *, M2C_UNK, M2C_UNK, M2C_UNK); /* extern */
s32 func_001BEDE0(s32, M2C_UNK, M2C_UNK *, s64);    /* extern */
extern s32 D_00237298;
extern M2C_UNK gMenuState;
extern s32 D_0023739C;
extern M2C_UNK D_002373A0;
extern s32 D_002378C0;
extern M2C_UNK D_00237EA8;
extern M2C_UNK gMenuTexList;
extern M2C_UNK gMenuTextTexList;
extern M2C_UNK gMenuHeadingTexList;
extern u16 gMenuPage;
extern s32 *gSaveData;
extern s32 gMembers;
extern s32 *D_0023A390;
extern M2C_UNK D_00240B50;
extern M2C_UNK D_00240BC0;
extern M2C_UNK D_002410E0;
extern M2C_UNK D_00241DF0;

void func_001B5D18(void) {
    s32 sp24;
    u8 sp[0x200];
    s32 sp2C;
    s32 sp30;
    f32 sp0;
    f32 sp4;
    s32 sp8;
    f32 spC;
    f32 sp10;
    s32 sp14;
    M2C_UNK *sp18;
    M2C_UNK *sp1C;
    M2C_UNK sp20;
    s32 sp90;
    f32 spB0;
    f32 spB4;
    s64 spC0;
    s64 spC8;
    s64 spD0;
    s64 spD8;
    s32 spE0;
    M2C_UNK *var_a1;
    M2C_UNK *var_s5;
    M2C_UNK *var_s6;
    M2C_UNK *var_v1;
    f32 temp_f0;
    f32 var_f1;
    f32 var_f1_2;
    s32 *temp_s0;
    s32 *var_a1_2;
    s32 *var_s1;
    s32 *var_s3;
    s32 *var_s4;
    s32 temp_a0;
    s32 temp_a1;
    s32 temp_a1_2;
    s32 temp_a2;
    s32 temp_hi;
    s32 temp_t0;
    s32 temp_v0;
    s32 temp_v0_4;
    s32 temp_v1_2;
    s32 temp_v1_3;
    s32 var_s0_2;
    s32 var_s0_3;
    s32 var_s2;
    s32 var_s2_2;
    s32 var_s2_3;
    s32 var_s3_2;
    s32 var_s5_2;
    s32 var_s6_2;
    s32 var_t0;
    s8 var_a3;
    u32 var_s0;
    u8 *temp_v0_2;
    u8 *temp_v0_3;
    u8 *temp_v1;
    u8 *temp_v1_4;

    var_v1 = &D_00240B50;
    var_a1 = &sp20;
    if ((s32) &D_00240B50 & 7) {
        var_s4 = (s32 *)0x240000;
        var_s5 = (M2C_UNK *)0x240000;
        var_s6 = (M2C_UNK *)0x240000;
        var_s3 = (s32 *)0x230000;
        do {
            M2C_FIELD(var_a1, s64 *, 0) = (s64) M2C_FIELD(var_v1, s64 *, 0);
            M2C_FIELD(var_a1, s64 *, 8) = (s64) M2C_FIELD(var_v1, s64 *, 8);
            M2C_FIELD(var_a1, s64 *, 0x10) = (s64) M2C_FIELD(var_v1, s64 *, 0x10);
            M2C_FIELD(var_a1, s64 *, 0x18) = (s64) M2C_FIELD(var_v1, s64 *, 0x18);
            var_v1 += 0x20;
            var_a1 += 0x20;
        } while (var_v1 != (&D_00240B50 + 0x60));
    } else {
        var_s4 = &gMembers;
        var_s5 = &gMenuHeadingTexList;
        var_s6 = &gMenuTextTexList;
        var_s3 = &D_00237298;
        do {
            M2C_FIELD(var_a1, s64 *, 0) = (s64) M2C_FIELD(var_v1, s64 *, 0);
            M2C_FIELD(var_a1, s64 *, 8) = (s64) M2C_FIELD(var_v1, s64 *, 8);
            M2C_FIELD(var_a1, s64 *, 0x10) = (s64) M2C_FIELD(var_v1, s64 *, 0x10);
            M2C_FIELD(var_a1, s64 *, 0x18) = (s64) M2C_FIELD(var_v1, s64 *, 0x18);
            var_v1 += 0x20;
            var_a1 += 0x20;
        } while (var_v1 != (&D_00240B50 + 0x60));
    }
    M2C_FIELD(var_a1, s64 *, 0) = (s64) M2C_FIELD(var_v1, s64 *, 0);
    M2C_FIELD(var_a1, s64 *, 8) = (s64) M2C_FIELD(var_v1, s64 *, 8);
    temp_s0 = gSaveData;
    spC0 = M2C_FIELD(&D_00240BC0, s64 *, 0);
    spC8 = M2C_FIELD(&D_00240BC0, s64 *, 8);
    spD0 = M2C_FIELD(&D_00240BC0, s64 *, 0x10);
    spD8 = M2C_FIELD(&D_00240BC0, s64 *, 0x18);
    sp18 = &gMenuTexList;
    sp1C = &D_00237EA8;
    sp10 = 1.0f;
    sp14 = 0;
    spC = 1.0f;
    sp8 = 0;
    spE0 = M2C_FIELD(&gMenuState, s32 *, 0xC0);
    if ((gMenuPage == 0xE800) || (gMenuPage == 0xE810)) {
        var_s2 = 0;
        temp_v1 = (spE0 * 0x3C) + D_0023A390;
        D_0023739C = 0;
        var_s0 = (u32) M2C_FIELD(temp_v1, u32 *, 8) / 30U;
        do {
            temp_v1_2 = 7 - var_s2;
            if ((((s32) M2C_FIELD(temp_v1, u8 *, 0x2C) >> temp_v1_2) & 1) && !(((s32) M2C_FIELD(temp_v1, u8 *, 0x35) >> temp_v1_2) & 1)) {
                *((D_0023739C * 4) + &D_002373A0) = var_s2;
                D_0023739C += 1;
            }
            var_s2 += 1;
        } while (var_s2 < 8);
    } else {
        var_s0 = ((s32) *temp_s0 / 30) + func_001BEDE0(M2C_FIELD(&gMenuState, s32 *, 0xC0), 0xE800, &D_00240BC0, M2C_FIELD(&D_00240BC0, s64 *, 0x18));
    }
    sp18 = var_s5;
    sp1C = &D_00237EA8;
    sp4 = sp30 + 216.0f;
    sp0 = sp2C + 24.0f + 12.0f;
    DrawSprite2D(sp, 7, 0x22, 0xC1800000);
    if (D_0023739C != 0) {
        func_001B4E10(var_s0, sp2C + 456.0f + 12.0f, sp30 + 216.0f);
    }
    var_s2_2 = 0;
    if (D_0023739C > 0) {
        do {
            if ((gMenuPage == 0xE800) || (gMenuPage == 0xE810)) {
                var_t0 = *((var_s2_2 * 4) + &D_002373A0);
                var_a3 = M2C_FIELD(((spE0 * 0x3C) + D_0023A390 + var_t0), s8 *, 0x2D);
            } else {
                var_t0 = *((var_s2_2 * 4) + &D_002373A0);
                var_a3 = M2C_FIELD((*var_s4 + (var_t0 * 0x6C)), s8 *, 0x12);
            }
            temp_a1 = var_s2_2;
            spB4 = sp30 + 240.0f;
            spB0 = sp2C + 48.0f + ((f32) var_s2_2 * 132.0f);
            var_s2_2 += 1;
            func_001B4FD0(M2C_BITWISE(s64, spB0), temp_a1, var_t0, var_a3);
        } while (var_s2_2 < D_0023739C);
    }
    sp18 = var_s6;
    sp1C = &D_00237EA8;
    M2C_FIELD(&D_00237EA8, u16 *, 0xB0) = 0U;
    temp_v0 = *var_s3;
    if (temp_v0 != 0) {
        if (temp_v0 < 3) {
            func_001A14E8((s32) (sp2C + 72.0f), (s32) (sp30 + 48.0f + 12.0f));
        }
    } else {
        temp_v1_3 = *D_0023A390;
        if ((u32) (temp_v1_3 - 1) >= 2U) {
            switch (temp_v1_3) {                    /* irregular */
            case 0x4:
            case 0x3:
                goto block_31;
            case 0xFFFFFF01:
            case 0xFFFFFF03:
                func_001A14E8((s32) (sp2C + 72.0f), (s32) (sp30 + 48.0f + 12.0f));
block_61:
                func_001BBCC8(&D_00241DF0, 0, (sp2C - 24.0f) - fabsf((f32) ((s32) D_002378C0 % 24) - 12.0f), sp30);
                temp_hi = (s32) D_002378C0 % 24;
                func_001BBCC8(&D_00241DF0, 1, M2C_BITWISE(f32, temp_hi), ((sp2C + (f32) sp24) - 12.0f) + fabsf((f32) temp_hi - 12.0f), sp30);
                return;
            default:
                var_s2_3 = 0;
                var_s6_2 = 0;
                var_s5_2 = 0;
loop_38:
                sp18 = &gMenuTexList;
                sp1C = &D_002410E0;
                sp0 = sp2C;
                if (gMenuPage & 1) {
                    var_f1 = (f32) var_s5_2;
                } else {
                    var_f1 = (f32) var_s6_2;
                }
                sp4 = sp30 + 48.0f + var_f1;
                func_001BE7E0(*(s32 *)0x24683C + var_s2_3 + 1, sp, 1, 2, 0xC1800000);
                func_001BBCC8(&D_002410E0, 0x13, sp0, sp4);
                func_001BBC70(&D_00237EA8, 8, sp0 + 12.0f, sp4);
                temp_v0_2 = ((*(s32 *)(s32)0x24683C + var_s2_3) * 0x3C) + D_0023A390;
                if (M2C_FIELD(temp_v0_2, s32 *, 0) == 0) {
                    if (gMenuPage & 1) {
                        var_f1_2 = (f32) var_s5_2;
                    } else {
                        var_f1_2 = (f32) var_s6_2;
                    }
                    sp4 = sp30 + 48.0f + var_f1_2;
                    func_001B4E10((u32) M2C_FIELD(temp_v0_2, u32 *, 8) / 30U, sp2C + 456.0f + 12.0f, sp4);
                }
                if (gMenuPage & 1) {
                    var_s1 = &sp90;
                    var_s3_2 = 0;
                    var_s0_2 = 0;
                    var_a1_2 = var_s1;
                    temp_v1_4 = ((*(s32 *)(s32)0x24683C + var_s2_3) * 0x3C) + D_0023A390;
                    do {
                        temp_a0 = 7 - var_s0_2;
                        if ((((s32) M2C_FIELD(temp_v1_4, u8 *, 0x2C) >> temp_a0) & 1) && !(((s32) M2C_FIELD(temp_v1_4, u8 *, 0x35) >> temp_a0) & 1)) {
                            *var_a1_2 = var_s0_2;
                            var_s3_2 += 1;
                            var_a1_2 += 4;
                        }
                        var_s0_2 += 1;
                    } while (var_s0_2 < 8);
                    MenuSortByRank(var_s3_2, var_s1, 7);
                    var_s0_3 = 0;
                    if (var_s3_2 > 0) {
                        do {
                            temp_a1_2 = var_s0_3;
                            temp_f0 = sp2C + 48.0f + ((f32) var_s0_3 * 132.0f);
                            temp_t0 = *var_s1;
                            spB4 = sp4 + 24.0f;
                            var_s0_3 += 1;
                            temp_a2 = temp_t0;
                            spB0 = temp_f0;
                            temp_v0_3 = ((*(s32 *)(s32)0x24683C + var_s2_3) * 0x3C) + D_0023A390 + temp_t0;
                            var_s1 += 4;
                            func_001B4FD0(M2C_BITWISE(s64, spB0), temp_a1_2, temp_a2, M2C_FIELD(temp_v0_3, s8 *, 0x2D));
                        } while (var_s0_3 < var_s3_2);
                    }
                    if (var_s2_3 <= 0) {
                        goto block_56;
                    }
                } else {
block_56:
                    var_s2_3 += 1;
                    var_s6_2 += 0x18;
                    var_s5_2 += 0x48;
                    M2C_FIELD(&D_00237EA8, u16 *, 0xB0) = (u16) (M2C_FIELD(&D_00237EA8, u16 *, 0xB0) + 1);
                    if (var_s2_3 >= 6) {

                    } else {
                        goto loop_38;
                    }
                }
                temp_v0_4 = *(s32 *)(s32)0x24683C;
                if (gMenuPage & 1) {
                    func_001BBEA8(0x240, 0x48, sp2C, sp30 + 48.0f + (f32) ((spE0 - temp_v0_4) * 0x48));
                } else {
                    func_001BBEA8(0x240, 0x18, sp2C, sp30 + 48.0f + (f32) ((spE0 - temp_v0_4) * 0x18));
                }
                goto block_61;
            }
        } else {
block_31:
            if (*var_s3 < 3) {
                func_001A14E8((s32) (sp2C + 72.0f), (s32) (sp30 + 48.0f + 12.0f));
            }
            func_001BBCC8(&D_002410E0, 0x20, sp2C + 480.0f, (sp30 + 312.0f) - 4.0f);
            func_001BBC70(&D_00237EA8, 0xC, sp2C + 432.0f, (sp30 + 312.0f) - 4.0f);
        }
    }
}
