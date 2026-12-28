/* Score 42425: m2c draft, only repaired until it compiles. Types and control
   flow are not worked out yet. */
#include "common.h"

#define M2C_FIELD(base, type, offset) (*(type)((u8 *)(base) + (offset)))
#define M2C_UNK s32
#define M2C_BITWISE(type, x) ((type)(x))
#define M2C_ERROR(msg) 0
#ifndef NULL
#define NULL 0
#endif

s32 DrawSprite2D();
M2C_UNK MenuDrawItemDescription(s16, M2C_UNK, s32 *);         /* extern */
M2C_UNK MenuDrawListedItemDescription(u32, s32, s32 *);             /* extern */
M2C_UNK MenuDrawEquipment(s32, M2C_UNK);                /* extern */
M2C_UNK func_001B8C08();                            /* extern */
M2C_UNK func_001BA118(s16, M2C_UNK, f32, f32);      /* extern */
M2C_UNK func_001BA210(s32, s32, f32, f32);          /* extern */
M2C_UNK func_001BB378(s16, s16, f32, f32);          /* extern */
M2C_UNK func_001BBBC8(s8, void *, M2C_UNK, M2C_UNK); /* extern */
s32 func_001BBCC8();
M2C_UNK func_001BBEA8(s32, M2C_UNK, f32, f32);      /* extern */
M2C_UNK func_001BE7E0(s32, void *, M2C_UNK, M2C_UNK, M2C_UNK); /* extern */
extern M2C_UNK gMenuState;
extern s32 D_00237398;
extern s32 D_0023739C;
extern M2C_UNK D_002373A0;
extern M2C_UNK D_002373C0;
extern s32 D_002373E4;
extern s32 D_002378C0;
extern M2C_UNK D_00237BE8;
extern M2C_UNK D_00237FC0;
extern void *gMovingWindows;
extern M2C_UNK gMenuTexList;
extern M2C_UNK gMenuTextTexList;
extern u16 gMenuPage;
extern s32 gMembers;
extern void *mapModelTable;
extern M2C_UNK D_00240300;
extern M2C_UNK D_002410E0;
extern M2C_UNK D_00241D60;
extern M2C_UNK D_00241DF0;
extern M2C_UNK D_2468A8;

void func_001AF778(void) {
    s32 jtbl_00240460;
    u8 sp[0x200];
    s32 sp30;
    s32 saved_reg_s3;
    s32 sp2C;
    f32 sp0;
    f32 sp4;
    s32 sp8;
    f32 spC;
    f32 sp10;
    s32 sp14;
    M2C_UNK *sp18;
    M2C_UNK *sp1C;
    M2C_UNK sp20;
    s32 sp140;
    s32 sp144;
    M2C_UNK *var_a3;
    M2C_UNK *var_t0;
    f32 temp_f0;
    f32 temp_f0_2;
    f32 temp_f1;
    f32 temp_f2;
    f32 var_f20;
    f32 var_f20_2;
    s16 var_s3;
    s32 *temp_s0_2;
    s32 temp_a0;
    s32 temp_a0_2;
    s32 temp_a1;
    s32 temp_fp;
    s32 temp_hi;
    s32 temp_hi_2;
    s32 temp_s0;
    s32 temp_s5;
    s32 temp_s6;
    s32 temp_v1;
    s32 var_s0;
    s32 var_s1;
    s32 var_s1_2;
    s32 var_s1_3;
    s32 var_s5;
    s32 var_v0;
    u32 temp_s7;
    u32 var_s1_4;
    u8 *temp_s2;
    u8 *temp_s4;
    u8 *var_a1;
    u8 *var_lo;

    var_s3 = saved_reg_s3;
    var_t0 = &D_00240300;
    var_a3 = &sp20;
    if ((s32) &D_00240300 & 7) {
        do {
            M2C_FIELD(var_a3, s64 *, 0) = (s64) M2C_FIELD(var_t0, s64 *, 0);
            M2C_FIELD(var_a3, s64 *, 8) = (s64) M2C_FIELD(var_t0, s64 *, 8);
            M2C_FIELD(var_a3, s64 *, 0x10) = (s64) M2C_FIELD(var_t0, s64 *, 0x10);
            M2C_FIELD(var_a3, s64 *, 0x18) = (s64) M2C_FIELD(var_t0, s64 *, 0x18);
            var_t0 += 0x20;
            var_a3 += 0x20;
        } while (var_t0 != (&D_00240300 + 0x100));
    } else {
        do {
            M2C_FIELD(var_a3, s64 *, 0) = (s64) M2C_FIELD(var_t0, s64 *, 0);
            M2C_FIELD(var_a3, s64 *, 8) = (s64) M2C_FIELD(var_t0, s64 *, 8);
            M2C_FIELD(var_a3, s64 *, 0x10) = (s64) M2C_FIELD(var_t0, s64 *, 0x10);
            M2C_FIELD(var_a3, s64 *, 0x18) = (s64) M2C_FIELD(var_t0, s64 *, 0x18);
            var_t0 += 0x20;
            var_a3 += 0x20;
        } while (var_t0 != (&D_00240300 + 0x100));
    }
    sp144 = M2C_FIELD(&gMenuState, s32 *, 0x3C);
    temp_s0 = M2C_FIELD(&gMenuState, s32 *, 0x30);
    temp_s7 = M2C_FIELD(&gMenuState, u32 *, 0x34);
    temp_a0 = temp_s0 * 4;
    sp140 = M2C_FIELD(&gMenuState, s32 *, 0x38);
    M2C_FIELD(var_a3, s64 *, 0) = (s64) M2C_FIELD(var_t0, s64 *, 0);
    M2C_FIELD(var_a3, s64 *, 8) = (s64) M2C_FIELD(var_t0, s64 *, 8);
    M2C_FIELD(var_a3, s64 *, 0x10) = (s64) M2C_FIELD(var_t0, s64 *, 0x10);
    temp_s6 = *(temp_a0 + &D_002373A0);
    temp_s2 = gMovingWindows;
    sp18 = &gMenuTexList;
    sp10 = 1.0f;
    sp1C = &D_00237BE8;
    sp14 = 0;
    spC = 1.0f;
    sp8 = 0;
    temp_s5 = *(temp_a0 + &D_002373C0);
    temp_s4 = gMembers + (temp_s6 * 0x6C);
    switch (gMenuPage) {                           /* switch 1; irregular */
    case 0x2000:                                    /* switch 1 */
        sp0 = sp2C;
        sp4 = sp30 - 56.0f;
        DrawSprite2D(sp, 0, 0x22, var_a3, 0xC1800000);
        sp18 = &gMenuTextTexList;
        sp1C = &D_00237BE8;
        sp0 = sp2C + 48.0f;
        sp4 = (sp30 - 48.0f) - 4.0f;
        DrawSprite2D(sp, 1, 0x22, (M2C_UNK *)0xC1800000);
        sp4 = sp30;
        sp0 = sp2C + 24.0f;
        DrawSprite2D(sp, 3, 0x22, (M2C_UNK *)0xC1800000);
        func_001BBCC8(&D_00241D60, temp_s5, M2C_FIELD(temp_s2, f32 *, 0xC), M2C_FIELD(temp_s2, f32 *, 0x10) - 48.0f);
        func_001BBCC8(&D_00237FC0, temp_s5, M2C_FIELD(temp_s2, f32 *, 0xC) + 32.0f, M2C_FIELD(temp_s2, f32 *, 0x10) - 48.0f);
        if (!(D_002373E4 & 0x30)) {
            var_s1 = 0;
            if (M2C_FIELD(temp_s2, s32 *, 0x24) < 6) {
                var_f20 = (f32) temp_s0;
                var_v0 = 0U < 6U;
                do {
                    if (var_v0 != 0) {
                        switch (var_s1) {           /* switch 2 */
                        case 0:                     /* switch 2 */
                            var_s3 = M2C_FIELD(temp_s4, s16 *, 0x40);
                            break;
                        case 1:                     /* switch 2 */
                            var_s3 = M2C_FIELD(temp_s4, s16 *, 0x42);
                            break;
                        case 2:                     /* switch 2 */
                            var_s3 = M2C_FIELD(temp_s4, s16 *, 0x44);
                            break;
                        case 3:                     /* switch 2 */
                            var_s3 = M2C_FIELD(temp_s4, s16 *, 0x46);
                            break;
                        case 4:                     /* switch 2 */
                            var_s3 = M2C_FIELD(temp_s4, s16 *, 0x48);
                            break;
                        case 5:                     /* switch 2 */
                            var_s3 = M2C_FIELD(temp_s4, s16 *, 0x4A);
                            break;
                        }
                    }
                    if (var_s3 != -1) {
                        func_001BB378(var_s3, var_s1 + 0xE, M2C_FIELD(temp_s2, f32 *, 0xC) + 24.0f, M2C_FIELD(temp_s2, f32 *, 0x10) + ((f32) var_s1 * 24.0f));
                    }
                    var_s1 += 1;
                    var_v0 = (u32) var_s1 < 6U;
                } while (var_s1 < 6);
            } else {
                goto block_31;
            }
        } else if (D_002373E4 & 0x20) {
            var_f20 = (f32) temp_s0;
            D_002373E4 = (D_002373E4 & 0xFFFFFFDF) | 0x10;
        } else if (D_002373E4 & 0x10) {
            MenuDrawEquipment(temp_s6, 0xE);
            var_f20 = (f32) temp_s0;
            D_002373E4 &= 0xFFFFFFEF;
        } else {
block_31:
            var_f20 = (f32) temp_s0;
        }
        temp_hi = (s32) D_002378C0 % 24;
        func_001BBCC8(&D_00241DF0, 2, M2C_BITWISE(f32, temp_hi), (var_f20 * 148.0f) + 40.0f, 120.0f - fabsf((f32) temp_hi - 12.0f));
        break;
    case 0x2200:                                    /* switch 1 */
        /* fallthrough */
    case 0x2100:                                    /* switch 1 */
        if (gMenuPage != 0x2100) {
            sp0 = M2C_FIELD(temp_s2, f32 *, 0xAC);
            sp18 = &gMenuTextTexList;
            M2C_FIELD(&D_00237BE8, u16 *, 0x74) = (u16) (temp_s7 + 8);
            sp1C = &D_00237BE8;
            temp_fp = temp_s7 * 4;
            sp4 = M2C_FIELD(temp_s2, f32 *, 0xB0);
            DrawSprite2D(sp, 5, 0x22, var_a3, 0xC1800000);
            sp18 = &gMenuTexList;
            sp1C = &D_002410E0;
            temp_f0 = M2C_FIELD(temp_s2, f32 *, 0xAC) + 168.0f + 12.0f;
            var_s1_2 = 0;
            sp0 = temp_f0;
            sp4 = M2C_FIELD(temp_s2, f32 *, 0xB0);
            func_001BE7E0(sp140 + 1, sp, 1, 3, 0xC1800000);
            DrawSprite2D(sp, 0xC, 0x22, (M2C_UNK *)0xC1800000);
            temp_s0_2 = temp_fp + &D_2468A8;
            sp0 = temp_f0 + 12.0f;
            func_001BE7E0(*temp_s0_2, sp, 1, 3, 0xC1800000);
            if (*(s32 *)0x246838 < *temp_s0_2) {
                var_s5 = temp_s7 < 6U;
loop_61:
                temp_a1 = var_s1_2 + 0xE;
                temp_f2 = (f32) var_s1_2 * 28.0f;
                temp_a0_2 = *(s32 *)((((temp_s7 << 8) + (*(s32 *)(s32)0x246838 + var_s1_2)) * 4) + D_00237398);
                var_s1_2 += 1;
                func_001BA210(temp_a0_2, temp_a1, M2C_FIELD(temp_s2, f32 *, 0xAC), M2C_FIELD(temp_s2, f32 *, 0xB0) + 48.0f + temp_f2);
                if (var_s1_2 < 8) {
                    if ((*(s32 *)(s32)0x246838 + var_s1_2) >= *(s32 *)(temp_fp + &D_2468A8)) {

                    } else {
                        goto loop_61;
                    }
                }
            } else {
                var_s5 = temp_s7 < 6U;
            }
            if (var_s5 != 0) {
                switch (*(temp_fp + &jtbl_00240460)) { /* switch 4; unable to parse jump table */
                case 0:                             /* switch 4 */
                    var_s3 = M2C_FIELD(temp_s4, s16 *, 0x40);
                    break;
                case 1:                             /* switch 4 */
                    var_s3 = M2C_FIELD(temp_s4, s16 *, 0x42);
                    break;
                case 2:                             /* switch 4 */
                    var_s3 = M2C_FIELD(temp_s4, s16 *, 0x44);
                    break;
                case 3:                             /* switch 4 */
                    var_s3 = M2C_FIELD(temp_s4, s16 *, 0x46);
                    break;
                case 4:                             /* switch 4 */
                    var_s3 = M2C_FIELD(temp_s4, s16 *, 0x48);
                    break;
                case 5:                             /* switch 4 */
                    var_s3 = M2C_FIELD(temp_s4, s16 *, 0x4A);
                    break;
                }
            }
            func_001BA118(var_s3, 7, M2C_FIELD(temp_s2, f32 *, 0x84), M2C_FIELD(temp_s2, f32 *, 0x88));
            func_001BBEA8(M2C_FIELD(temp_s2, s32 *, 0xA4), 0x18, M2C_FIELD(temp_s2, f32 *, 0xAC), M2C_FIELD(temp_s2, f32 *, 0xB0) + 48.0f + (f32) ((sp140 - *(s32 *)(s32)0x246838) * 0x1C));
            sp1C = &D_00241DF0;
            sp0 = M2C_FIELD(temp_s2, f32 *, 0xAC) + 240.0f;
            if (*(s32 *)(s32)0x246838 > 0) {
                sp4 = (M2C_FIELD(temp_s2, f32 *, 0xB0) - 32.0f) - fabsf((f32) ((s32) D_002378C0 % 24) - 12.0f);
                DrawSprite2D(sp, 2, 0x22, (M2C_UNK *)0xC1700000);
            }
            if ((*(s32 *)(s32)0x246838 + 8) < *(s32 *)(temp_fp + &D_2468A8)) {
                sp4 = ((M2C_FIELD(temp_s2, f32 *, 0xB0) + (f32) M2C_FIELD(temp_s2, s32 *, 0xA8)) - 12.0f) + fabsf((f32) ((s32) D_002378C0 % 24) - 12.0f);
                DrawSprite2D(sp, 3, 0x22, (M2C_UNK *)0xC1700000);
            }
        } else {
            sp1C = &D_00241DF0;
            if (D_0023739C >= 2) {
                sp0 = (M2C_FIELD(temp_s2, f32 *, 0x34) - 24.0f) - fabsf((f32) ((s32) D_002378C0 % 24) - 12.0f);
                sp4 = M2C_FIELD(temp_s2, f32 *, 0x38) - 56.0f;
                DrawSprite2D(sp, 0, 0x22, var_a3, 0xC1700000);
                temp_hi_2 = (s32) D_002378C0 % 24;
                sp0 = M2C_FIELD(temp_s2, f32 *, 0x34) + 96.0f + fabsf((f32) temp_hi_2 - 12.0f);
                sp4 = M2C_FIELD(temp_s2, f32 *, 0x38) - 56.0f;
                DrawSprite2D(sp, 1, 0x22, (M2C_UNK *) temp_hi_2, 0xC1700000);
            }
            sp18 = &gMenuTextTexList;
            sp1C = &D_00237BE8;
            sp0 = M2C_FIELD(temp_s2, f32 *, 0x5C) + 48.0f;
            sp4 = M2C_FIELD(temp_s2, f32 *, 0x60) + 1.0f;
            DrawSprite2D(sp, 3, 0x22, (M2C_UNK *)0xC1800000);
            func_001BBEA8(0x48, 0x18, M2C_FIELD(temp_s2, f32 *, 0x5C) + ((f32) sp144 * 84.0f) + 48.0f, M2C_FIELD(temp_s2, f32 *, 0x60) + 1.0f);
            if (!(D_002373E4 & 0x30)) {
                var_f20_2 = (f32) temp_s7;
                M2C_FIELD(&D_00237BE8, u16 *, 0x74) = 8U;
                var_s0 = 0;
                var_s1_3 = 5;
                do {
                    temp_f1 = (f32) var_s0;
                    sp0 = M2C_FIELD(temp_s2, f32 *, 0x5C);
                    var_s0 += 0x30;
                    var_s1_3 -= 1;
                    sp4 = M2C_FIELD(temp_s2, f32 *, 0x60) + 24.0f + temp_f1 + 16.0f;
                    DrawSprite2D(sp, 5, 0x22, (M2C_UNK *)0xC1800000);
                    M2C_FIELD(&D_00237BE8, u16 *, 0x74) = (u16) (M2C_FIELD(&D_00237BE8, u16 *, 0x74) + 1);
                } while (var_s1_3 >= 0);
                var_s1_4 = 0;
                M2C_FIELD(&D_00237BE8, s16 *, 0x88) = 0xE;
                do {
                    switch (var_s1_4) {             /* switch 3 */
                    case 0:                         /* switch 3 */
                        var_s3 = M2C_FIELD(temp_s4, s16 *, 0x40);
                        break;
                    case 1:                         /* switch 3 */
                        var_s3 = M2C_FIELD(temp_s4, s16 *, 0x42);
                        break;
                    case 2:                         /* switch 3 */
                        var_s3 = M2C_FIELD(temp_s4, s16 *, 0x44);
                        break;
                    case 3:                         /* switch 3 */
                        var_s3 = M2C_FIELD(temp_s4, s16 *, 0x46);
                        break;
                    case 4:                         /* switch 3 */
                        var_s3 = M2C_FIELD(temp_s4, s16 *, 0x48);
                        break;
                    case 5:                         /* switch 3 */
                        var_s3 = M2C_FIELD(temp_s4, s16 *, 0x4A);
                        break;
                    }
                    temp_f0_2 = (f32) (var_s1_4 * 0x30);
                    var_s1_4 += 1;
                    func_001BB378(var_s3, M2C_FIELD(&D_00237BE8, s16 *, 0x88), M2C_FIELD(temp_s2, f32 *, 0x5C), M2C_FIELD(temp_s2, f32 *, 0x60) + 48.0f + temp_f0_2 + 16.0f);
                    M2C_FIELD(&D_00237BE8, s16 *, 0x88) = (s16) ((u16) M2C_FIELD(&D_00237BE8, s16 *, 0x88) + 1);
                } while ((s32) var_s1_4 < 6);
            } else if (D_002373E4 & 0x20) {
                var_f20_2 = (f32) temp_s7;
                D_002373E4 = (D_002373E4 & 0xFFFFFFDF) | 0x10;
            } else if (D_002373E4 & 0x10) {
                MenuDrawEquipment(temp_s6, 0xE);
                var_f20_2 = (f32) temp_s7;
                D_002373E4 &= 0xFFFFFFEF;
            } else {
                var_f20_2 = (f32) temp_s7;
            }
            func_001BBEA8(M2C_FIELD(temp_s2, s32 *, 0x54), 0x18, M2C_FIELD(temp_s2, f32 *, 0x5C), M2C_FIELD(temp_s2, f32 *, 0x60) + 48.0f + (var_f20_2 * 48.0f) + 16.0f);
        }
        break;
    }
    if (gMenuPage != 0x2000) {
        func_001B8C08();
        if (D_002373E4 & 0x40) {
            D_002373E4 &= 0xFFFFFFBF;
            if (gMenuPage == 0x2100) {
                switch (temp_s7) {                  /* switch 5 */
                case 0:                             /* switch 5 */
                    var_s3 = M2C_FIELD(temp_s4, s16 *, 0x40);
                    break;
                case 1:                             /* switch 5 */
                    var_s3 = M2C_FIELD(temp_s4, s16 *, 0x42);
                    break;
                case 2:                             /* switch 5 */
                    var_s3 = M2C_FIELD(temp_s4, s16 *, 0x44);
                    break;
                case 3:                             /* switch 5 */
                    var_s3 = M2C_FIELD(temp_s4, s16 *, 0x46);
                    break;
                case 4:                             /* switch 5 */
                    var_s3 = M2C_FIELD(temp_s4, s16 *, 0x48);
                    break;
                case 5:                             /* switch 5 */
                    var_s3 = M2C_FIELD(temp_s4, s16 *, 0x4A);
                    break;
                }
                MenuDrawItemDescription(var_s3, 0, &D_002373E4);
            } else if (gMenuPage == 0x2200) {
                MenuDrawListedItemDescription(temp_s7, sp140, &D_002373E4);
            }
        } else if (D_002373E4 & 0x80) {
            D_002373E4 = (D_002373E4 & 0xFFFFFF7F) | 0x40;
        }
        if (gMenuPage != 0x2000) {
            var_a1 = mapModelTable;
            var_lo = var_a1;
            if (gMenuPage == 0x2100) {
                switch (temp_s7) {                  /* switch 6 */
                case 0:                             /* switch 6 */
                    var_s3 = M2C_FIELD(temp_s4, s16 *, 0x40);
                    break;
                case 1:                             /* switch 6 */
                    var_s3 = M2C_FIELD(temp_s4, s16 *, 0x42);
                    break;
                case 2:                             /* switch 6 */
                    var_s3 = M2C_FIELD(temp_s4, s16 *, 0x44);
                    break;
                case 3:                             /* switch 6 */
                    var_s3 = M2C_FIELD(temp_s4, s16 *, 0x46);
                    break;
                case 4:                             /* switch 6 */
                    var_s3 = M2C_FIELD(temp_s4, s16 *, 0x48);
                    break;
                case 5:                             /* switch 6 */
                    var_s3 = M2C_FIELD(temp_s4, s16 *, 0x4A);
                    break;
                }
                if (var_s3 != 0) {
                    var_lo += var_s3 * 0x50;
                    goto block_109;
                }
            } else {
                if (gMenuPage == 0x2200) {
                    var_a1 = (s32)0x50;
                    var_lo += *(s32 *)((((temp_s7 << 8) + sp140) * 4) + D_00237398) * 0x50;
                }
block_109:
                temp_v1 = M2C_FIELD(var_lo, s32 *, 0x48);
                if (temp_v1 != 0xFFFFFFFF) {
                    func_001BBBC8(M2C_FIELD((mapModelTable + temp_v1), s8 *, 1), var_a1, 0x42200000, 0x43CC0000);
                } else {
                    func_001BBBC8(0, var_a1, 0x42200000, 0x43CC0000);
                }
            }
        }
    }
}
