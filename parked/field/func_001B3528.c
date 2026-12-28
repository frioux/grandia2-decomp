/* Score 36190: m2c draft, only repaired until it compiles. Types and control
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
M2C_UNK TextDrawSjisProportional(s32, M2C_UNK *, M2C_UNK, M2C_UNK); /* extern */
M2C_UNK MenuDrawSetSkillName(s8, s8);                      /* extern */
M2C_UNK MenuDrawMemberSets(s32, M2C_UNK, s8);            /* extern */
M2C_UNK func_001B8C08();                            /* extern */
M2C_UNK func_001BA118(s32, M2C_UNK, f32, f32);      /* extern */
M2C_UNK func_001BA838(f32 *, s32, s32);             /* extern */
s32 func_001BA9B8();
M2C_UNK func_001BBC70(M2C_UNK *, M2C_UNK, f32, f32); /* extern */
s32 func_001BBCC8();
M2C_UNK func_001BBD20(M2C_UNK, s32, M2C_UNK *, s32 *, f32, f32); /* extern */
M2C_UNK func_001BBEA8(M2C_UNK, M2C_UNK, f32, f32);  /* extern */
s32 func_001BE7E0();
extern M2C_UNK gMenuState;
extern s32 D_0023739C;
extern M2C_UNK D_002373A0;
extern M2C_UNK D_002373C0;
extern s32 D_002373E4;
extern s32 D_002378C0;
extern M2C_UNK D_00237E08;
extern M2C_UNK D_00237FC0;
extern void *gMovingWindows;
extern s32 D_002388E4;
extern M2C_UNK gMenuTexList;
extern M2C_UNK gMenuTextTexList;
extern M2C_UNK gMenuHeadingTexList;
extern u16 gMenuPage;
extern s32 gMembers;
extern M2C_UNK D_00240798;
extern M2C_UNK D_002410E0;
extern M2C_UNK D_00241D60;
extern M2C_UNK D_00241DF0;
extern M2C_UNK D_246908;
extern M2C_UNK D_246930;

void func_001B3528(void) {
    s32 spA0;
    s32 sp9C;
    u8 sp[0x200];
    s32 sp2C;
    s32 sp30;
    s32 sp20;
    f32 sp120;
    f32 sp124;
    u16 sp128;
    s16 sp12A;
    u16 sp12C;
    s32 sp130;
    s32 sp134;
    M2C_UNK *var_t0;
    M2C_UNK *var_t1;
    f32 temp_f13;
    f32 var_f20;
    f32 var_f20_2;
    s32 *temp_v1;
    s32 temp_a0;
    s32 temp_a1;
    s32 temp_fp;
    s32 temp_hi;
    s32 temp_hi_2;
    s32 temp_hi_3;
    s32 temp_hi_4;
    s32 temp_s1;
    s32 temp_s3;
    s32 temp_s5;
    s32 temp_s6;
    s32 temp_v0;
    s32 var_a2;
    s32 var_s0;
    s32 var_s0_3;
    s8 *temp_a1_2;
    s8 *temp_s5_2;
    s8 *var_v0;
    s8 temp_a0_2;
    s8 temp_a2;
    s8 temp_a2_2;
    s8 var_s0_2;
    u16 *var_s1;
    u8 *temp_a3;
    u8 *temp_s2;
    u8 *temp_s4;
    u8 *temp_v0_2;

    var_t1 = &D_00240798;
    var_t0 = &sp20;
    if ((s32) &D_00240798 & 7) {
        do {
            M2C_FIELD(var_t0, s64 *, 0) = (s64) M2C_FIELD(var_t1, s64 *, 0);
            M2C_FIELD(var_t0, s64 *, 8) = (s64) M2C_FIELD(var_t1, s64 *, 8);
            M2C_FIELD(var_t0, s64 *, 0x10) = (s64) M2C_FIELD(var_t1, s64 *, 0x10);
            M2C_FIELD(var_t0, s64 *, 0x18) = (s64) M2C_FIELD(var_t1, s64 *, 0x18);
            var_t1 += 0x20;
            var_t0 += 0x20;
        } while (var_t1 != (&D_00240798 + 0xE0));
    } else {
        do {
            M2C_FIELD(var_t0, s64 *, 0) = (s64) M2C_FIELD(var_t1, s64 *, 0);
            M2C_FIELD(var_t0, s64 *, 8) = (s64) M2C_FIELD(var_t1, s64 *, 8);
            M2C_FIELD(var_t0, s64 *, 0x10) = (s64) M2C_FIELD(var_t1, s64 *, 0x10);
            M2C_FIELD(var_t0, s64 *, 0x18) = (s64) M2C_FIELD(var_t1, s64 *, 0x18);
            var_t1 += 0x20;
            var_t0 += 0x20;
        } while (var_t1 != (&D_00240798 + 0xE0));
    }
    sp134 = M2C_FIELD(&gMenuState, s32 *, 0x88);
    temp_s1 = M2C_FIELD(&gMenuState, s32 *, 0x78);
    temp_s6 = M2C_FIELD(&gMenuState, s32 *, 0x7C);
    temp_fp = M2C_FIELD(&gMenuState, s32 *, 0x80);
    temp_a0 = temp_s1 * 4;
    sp130 = M2C_FIELD(&gMenuState, s32 *, 0x84);
    temp_s5 = *(temp_a0 + &D_002373A0);
    M2C_FIELD(var_t0, s64 *, 0) = (s64) M2C_FIELD(var_t1, s64 *, 0);
    M2C_FIELD(var_t0, s64 *, 8) = (s64) M2C_FIELD(var_t1, s64 *, 8);
    M2C_FIELD(var_t0, s64 *, 0x10) = (s64) M2C_FIELD(var_t1, s64 *, 0x10);
    M2C_FIELD(var_t0, s32 *, 0x18) = (s32) M2C_FIELD(var_t1, s32 *, 0x18);
    temp_a1 = temp_s5 * 0x6C;
    temp_s2 = gMovingWindows;
    temp_s4 = gMembers + temp_a1;
    temp_s3 = *(temp_a0 + &D_002373C0);
    switch (gMenuPage) {                           /* irregular */
    case 0x5000:
        func_001BBD20(5, temp_a1, &gMenuTexList, &gMembers, sp2C, sp30 - 56.0f);
        func_001BBC70(&D_00237E08, 1, sp2C + 32.0f, (sp30 - 48.0f) - 4.0f);
        func_001BBC70(&D_00237E08, 3, sp2C + 24.0f, sp30);
        temp_f13 = M2C_FIELD(temp_s2, f32 *, 0x10);
        if (temp_s5 >= 7) {
            func_001BBCC8(&D_00241D60, 0, M2C_FIELD(temp_s2, f32 *, 0xC), temp_f13 - 48.0f);
            func_001BBCC8(&D_00237FC0, 0, M2C_FIELD(temp_s2, f32 *, 0xC) + 32.0f, M2C_FIELD(temp_s2, f32 *, 0x10) - 48.0f);
        } else {
            func_001BBCC8(&D_00241D60, temp_s3, M2C_FIELD(temp_s2, f32 *, 0xC), temp_f13 - 48.0f);
            func_001BBCC8(&D_00237FC0, temp_s3, M2C_FIELD(temp_s2, f32 *, 0xC) + 32.0f, M2C_FIELD(temp_s2, f32 *, 0x10) - 48.0f);
        }
        if (!(D_002373E4 & 0x30)) {
            if ((M2C_FIELD(temp_s2, s32 *, 0x24) < 6) && (sp128 = 4, sp120 = M2C_FIELD(temp_s2, f32 *, 0xC) + 24.0f, sp124 = M2C_FIELD(temp_s2, f32 *, 0x10), var_s0 = 0, (M2C_FIELD(temp_s4, s8 *, 0x4C) > 0))) {
                var_f20 = (f32) temp_s1;
                var_a2 = 0;
                do {
                    var_s0 += 1;
                    func_001BA838(&sp120, temp_s5, var_a2);
                    sp128 += 1;
                    sp124 += 24.0f;
                    var_a2 = var_s0;
                } while (var_s0 < M2C_FIELD(temp_s4, s8 *, 0x4C));
            } else {
                goto block_25;
            }
        } else if (D_002373E4 & 0x20) {
            var_f20 = (f32) temp_s1;
            D_002373E4 = (D_002373E4 & 0xFFFFFFDF) | 0x10;
        } else if (D_002373E4 & 0x10) {
            var_f20 = (f32) temp_s1;
            MenuDrawMemberSets(temp_s5, 4, M2C_FIELD(temp_s4, s8 *, 0x4C));
            D_002373E4 &= 0xFFFFFFEF;
        } else {
block_25:
            var_f20 = (f32) temp_s1;
        }
        temp_hi = (s32) D_002378C0 % 24;
        func_001BBCC8(&D_00241DF0, 2, M2C_BITWISE(f32, temp_hi), (var_f20 * 148.0f) + 40.0f, 120.0f - fabsf((f32) temp_hi - 12.0f));
        return;
    case 0x5100:
    case 0x5200:
        if ((gMenuPage == 0x5100) && (D_0023739C >= 2)) {
            DrawSprite2D(sp, 0, 0x22, &gMembers, -15.0f, (M2C_FIELD(temp_s2, f32 *, 0x34) - 24.0f) - fabsf((f32) ((s32) D_002378C0 % 24) - 12.0f), M2C_FIELD(temp_s2, f32 *, 0x38) - 56.0f);
            temp_hi_2 = (s32) D_002378C0 % 24;
            DrawSprite2D(sp, 1, 0x22, (s32 *) temp_hi_2, -15.0f, M2C_FIELD(temp_s2, f32 *, 0x34) + 96.0f + fabsf((f32) temp_hi_2 - 12.0f), M2C_FIELD(temp_s2, f32 *, 0x38) - 56.0f);
        }
        if (gMenuPage != 0x5100) {
            var_s0_2 = 0;
            func_001BE7E0(temp_fp + 1, sp, 1, 2, 0xC1800000, M2C_FIELD(temp_s2, f32 *, 0x5C) + 216.0f, M2C_FIELD(temp_s2, f32 *, 0x60), &gMenuTexList, &D_002410E0);
            DrawSprite2D(sp, 0xC, 0x22, (s32 *)0xC1800000);
            func_001BE7E0(*(s32 *)0x246A70, sp, 1, 2, 0xC1800000);
            temp_v1 = (temp_fp * 4) + &D_246908;
            func_001BA118(*temp_v1, 3, M2C_FIELD(temp_s2, f32 *, 0x5C), M2C_FIELD(temp_s2, f32 *, 0x60));
            sp128 = 4;
            sp120 = M2C_FIELD(temp_s2, f32 *, 0x5C);
            sp12A = 1;
            var_s1 = (temp_fp << 5) + &D_246930;
            sp124 = M2C_FIELD(temp_s2, f32 *, 0x60) + 48.0f;
            do {
                temp_a2 = var_s0_2;
                sp12C = *var_s1;
                var_s0_2 += 1;
                func_001BA9B8(&sp120, *temp_v1, temp_a2);
                var_s1 += 4;
                sp128 += 1;
                sp124 += 40.0f;
            } while (var_s0_2 < 6);
            func_001BBEA8(0x108, 0x28, M2C_FIELD(temp_s2, f32 *, 0x5C), M2C_FIELD(temp_s2, f32 *, 0x60) + 48.0f + ((f32) sp130 * 40.0f));
            temp_a1_2 = temp_s4 + 0x4D + temp_s6;
            if (*temp_a1_2 != 0) {
                temp_a3 = temp_s4 + temp_s6;
                sp128 = 2;
                sp120 = sp9C;
                sp12C = 0xFF;
                sp124 = spA0 + 216.0f;
                sp12A = 0;
                func_001BA9B8(&sp120, (s32) *temp_a1_2, M2C_FIELD(temp_a3, s8 *, 0x53), temp_a3);
            }
            if (*(s32 *)(s32)0x246A70 >= 2) {
                temp_hi_3 = (s32) D_002378C0 % 24;
                DrawSprite2D(sp, 4, 0x22, (s32 *) temp_hi_3, -15.0f, (M2C_FIELD(temp_s2, f32 *, 0x5C) - 12.0f) - fabsf((f32) temp_hi_3 - 12.0f), M2C_FIELD(temp_s2, f32 *, 0x60) + (f32) ((s32) M2C_FIELD(temp_s2, s32 *, 0x58) / 2), &gMenuTexList, &D_00241DF0);
                temp_hi_4 = (s32) D_002378C0 % 24;
                temp_v0 = M2C_FIELD(temp_s2, s32 *, 0x58);
                DrawSprite2D(sp, 5, 0x22, (s32 *) temp_hi_4, -15.0f, ((M2C_FIELD(temp_s2, f32 *, 0x5C) + (f32) M2C_FIELD(temp_s2, s32 *, 0x54)) - 12.0f) + fabsf((f32) temp_hi_4 - 12.0f), M2C_FIELD(temp_s2, f32 *, 0x60) + (f32) ((s32) (temp_v0 + ((u32) temp_v0 >> 0x1F)) >> 1));
            }
        } else {
            DrawSprite2D(sp, 3, 0x22, 0xC1800000, M2C_FIELD(temp_s2, f32 *, 0x5C) + 48.0f, M2C_FIELD(temp_s2, f32 *, 0x60), (s32)&gMenuTextTexList);
            func_001BBEA8(0x48, 0x18, M2C_FIELD(temp_s2, f32 *, 0x5C) + 48.0f + ((f32) sp134 * 84.0f), M2C_FIELD(temp_s2, f32 *, 0x60));
            if (!(D_002373E4 & 0x30)) {
                sp120 = M2C_FIELD(temp_s2, f32 *, 0x5C);
                sp128 = 4;
                sp12C = 0xFF;
                sp12A = 0;
                sp124 = M2C_FIELD(temp_s2, f32 *, 0x60) + 48.0f;
                var_s0_3 = 0;
                if (M2C_FIELD(temp_s4, s8 *, 0x4C) > 0) {
                    var_f20_2 = (f32) temp_s6;
                    temp_s5_2 = temp_s4 + 0x4D;
                    var_v0 = temp_s5_2;
                    do {
                        temp_a2_2 = *(temp_s4 + 0x53 + var_s0_3);
                        var_s0_3 += 1;
                        func_001BA9B8(&sp120, (s32) *var_v0, temp_a2_2);
                        sp128 += 1;
                        sp124 += 40.0f;
                        var_v0 = temp_s5_2 + var_s0_3;
                    } while (var_s0_3 < M2C_FIELD(temp_s4, s8 *, 0x4C));
                } else {
                    goto block_42;
                }
            } else if (D_002373E4 & 0x20) {
                var_f20_2 = (f32) temp_s6;
                D_002373E4 = (D_002373E4 & 0xFFFFFFDF) | 0x10;
            } else if (D_002373E4 & 0x10) {
                var_f20_2 = (f32) temp_s6;
                MenuDrawMemberSets(temp_s5, 4, M2C_FIELD(temp_s4, s8 *, 0x4C));
                D_002373E4 &= 0xFFFFFFEF;
            } else {
block_42:
                var_f20_2 = (f32) temp_s6;
            }
            func_001BBEA8(0x108, 0x28, M2C_FIELD(temp_s2, f32 *, 0x5C), M2C_FIELD(temp_s2, f32 *, 0x60) + 48.0f + (var_f20_2 * 40.0f));
        }
        func_001B8C08();
        if (D_002373E4 & 0x40) {
            D_002373E4 &= 0xFFFFFFBF;
            if (gMenuPage == 0x5100) {
                temp_v0_2 = temp_s4 + temp_s6;
                temp_a0_2 = M2C_FIELD(temp_v0_2, s8 *, 0x4D);
                if (temp_a0_2 == 0) {
                    TextDrawSjisProportional(D_002388E4, &gMenuHeadingTexList, 0, 0x200);
                } else {
                    MenuDrawSetSkillName(temp_a0_2, M2C_FIELD(temp_v0_2, s8 *, 0x53));
                }
            } else if (gMenuPage == 0x5200) {
                MenuDrawSetSkillName((s8) *((temp_fp * 4) + &D_246908), (s8) sp130);
            }
        } else if (D_002373E4 & 0x80) {
            D_002373E4 = (D_002373E4 & 0xFFFFFF7F) | 0x40;
        }
        break;
    }
}
