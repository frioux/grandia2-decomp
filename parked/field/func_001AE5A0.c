/* Score 33378: m2c draft, only repaired until it compiles. Types and control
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
M2C_UNK func_001A4E50(s16, s32);                    /* extern */
M2C_UNK MenuDrawSkillName(s8, u16);                     /* extern */
M2C_UNK func_001B8C08();                            /* extern */
M2C_UNK func_001B9518(f32 *, s32, s32, s8);         /* extern */
M2C_UNK func_001B97F0(s32, f32, f32);               /* extern */
M2C_UNK func_001B9CB8(void *, f32, f32);            /* extern */
M2C_UNK func_001BA398(s16, M2C_UNK, f32, f32);      /* extern */
M2C_UNK func_001BA488(f32 *, s32, s32);             /* extern */
M2C_UNK func_001BAE50(f32 *, s16, s32, s32);        /* extern */
M2C_UNK func_001BBC70(M2C_UNK *, M2C_UNK, f32, f32); /* extern */
s32 func_001BBCC8();
M2C_UNK func_001BBD20(M2C_UNK, s32, s32, M2C_UNK *, f32, f32); /* extern */
M2C_UNK func_001BBEA8(u32, M2C_UNK, f32, f32);      /* extern */
s32 func_001BE7E0();
extern M2C_UNK gMenuState;
extern s32 D_0023739C;
extern M2C_UNK D_002373A0;
extern M2C_UNK D_002373C0;
extern s32 D_002373E4;
extern s32 D_002378C0;
extern M2C_UNK D_00237B80;
extern M2C_UNK D_00237FC0;
extern void *gMovingWindows;
extern M2C_UNK gMenuTexList;
extern u16 gMenuPage;
extern s32 gMembers;
extern s32 D_0023A380;
extern s32 D_00240238;
extern M2C_UNK D_002410E0;
extern M2C_UNK D_00241D60;
extern M2C_UNK D_00241DF0;

void func_001AE5A0(void) {
    s32 spD8;
    s32 spD4;
    s32 spA0;
    s32 sp9C;
    u8 sp[0x200];
    s32 sp4C;
    s32 sp2C;
    s32 sp30;
    s32 sp20;
    f32 spF0;
    f32 spF4;
    s16 spF8;
    s16 spFA;
    s32 sp100;
    s32 sp104;
    s32 sp108;
    f32 temp_f12;
    f32 temp_f1;
    s32 *var_a2;
    s32 *var_t1;
    s32 temp_a0;
    s32 temp_a1;
    s32 temp_a1_2;
    s32 temp_a2;
    s32 temp_a2_2;
    s32 temp_a2_3;
    s32 temp_hi;
    s32 temp_hi_2;
    s32 temp_hi_3;
    s32 temp_s4;
    s32 temp_s5;
    s32 temp_s6;
    s32 temp_s6_2;
    s32 temp_s7;
    s32 temp_v1;
    s32 var_s0;
    s32 var_s0_2;
    s32 var_s0_3;
    u32 temp_v0;
    u32 temp_v1_2;
    u8 *temp_fp;
    u8 *temp_s2;
    u8 *temp_s3;
    u8 *temp_v1_3;

    var_t1 = &D_00240238;
    var_a2 = &sp20;
    if ((s32) &D_00240238 & 7) {
        do {
            M2C_FIELD(var_a2, s64 *, 0) = (s64) M2C_FIELD(var_t1, s64 *, 0);
            M2C_FIELD(var_a2, s64 *, 8) = (s64) M2C_FIELD(var_t1, s64 *, 8);
            M2C_FIELD(var_a2, s64 *, 0x10) = (s64) M2C_FIELD(var_t1, s64 *, 0x10);
            M2C_FIELD(var_a2, s64 *, 0x18) = (s64) M2C_FIELD(var_t1, s64 *, 0x18);
            var_t1 += 0x20;
            var_a2 += 0x20;
        } while (var_t1 != (&D_00240238 + 0xC0));
    } else {
        do {
            M2C_FIELD(var_a2, s64 *, 0) = (s64) M2C_FIELD(var_t1, s64 *, 0);
            M2C_FIELD(var_a2, s64 *, 8) = (s64) M2C_FIELD(var_t1, s64 *, 8);
            M2C_FIELD(var_a2, s64 *, 0x10) = (s64) M2C_FIELD(var_t1, s64 *, 0x10);
            M2C_FIELD(var_a2, s64 *, 0x18) = (s64) M2C_FIELD(var_t1, s64 *, 0x18);
            var_t1 += 0x20;
            var_a2 += 0x20;
        } while (var_t1 != (&D_00240238 + 0xC0));
    }
    temp_s4 = M2C_FIELD(&gMenuState, s32 *, 0x20);
    sp108 = M2C_FIELD(&gMenuState, s32 *, 0x18);
    temp_a0 = M2C_FIELD(&gMenuState, s32 *, 0x18) * 4;
    temp_a1 = temp_s4 * 4;
    temp_s5 = M2C_FIELD(&gMenuState, s32 *, 0x1C);
    *var_a2 = *var_t1;
    temp_s7 = *(temp_a0 + &D_002373A0);
    temp_v1 = *(temp_a1 + &D_002373A0);
    temp_a2 = temp_s7 * 0x6C;
    sp100 = temp_v1;
    temp_s3 = gMovingWindows;
    temp_fp = gMembers + temp_a2;
    temp_s2 = (temp_v1 * 0x6C) + gMembers;
    temp_s6 = *(temp_a0 + &D_002373C0);
    temp_a1_2 = *(temp_a1 + &D_002373C0);
    sp104 = temp_a1_2;
    switch (gMenuPage) {                           /* irregular */
    case 0x1000:
        func_001BBD20(1, temp_a1_2, temp_a2, &gMenuTexList, sp2C, sp30 - 56.0f);
        func_001BBC70(&D_00237B80, 1, sp2C + 48.0f, (sp30 - 48.0f) - 4.0f);
        func_001BBC70(&D_00237B80, 2, sp2C + 24.0f, sp30);
        func_001BBCC8(&D_00241DF0, 2, ((f32) sp108 * 148.0f) + 40.0f, 120.0f - fabsf((f32) ((s32) D_002378C0 % 24) - 12.0f));
        func_001BBCC8(&D_00241D60, temp_s6, M2C_FIELD(temp_s3, f32 *, 0xC), M2C_FIELD(temp_s3, f32 *, 0x10) - 48.0f);
        func_001BBCC8(&D_00237FC0, temp_s6, M2C_FIELD(temp_s3, f32 *, 0xC) + 32.0f, M2C_FIELD(temp_s3, f32 *, 0x10) - 48.0f);
        func_001B97F0(temp_s7, M2C_FIELD(temp_s3, f32 *, 0xC) + 24.0f, M2C_FIELD(temp_s3, f32 *, 0x10));
        func_001B9CB8(temp_fp, M2C_FIELD(temp_s3, f32 *, 0xC) + 24.0f, M2C_FIELD(temp_s3, f32 *, 0x10) + 72.0f);
        return;
    case 0x1100:
        func_001BBD20(1, temp_a1_2, temp_a2, &gMenuTexList, 32.0f, 40.0f);
        func_001BBC70(&D_00237B80, 1, 70.0f, 44.0f);
        if (D_0023739C >= 2) {
            func_001BBCC8(&D_00241DF0, 0, (M2C_FIELD(temp_s3, f32 *, 0x34) - 24.0f) - fabsf((f32) ((s32) D_002378C0 % 24) - 12.0f), M2C_FIELD(temp_s3, f32 *, 0x38) - 56.0f);
            temp_hi = (s32) D_002378C0 % 24;
            func_001BBCC8(&D_00241DF0, 1, M2C_BITWISE(f32, temp_hi), M2C_FIELD(temp_s3, f32 *, 0x34) + 96.0f + fabsf((f32) temp_hi - 12.0f), M2C_FIELD(temp_s3, f32 *, 0x38) - 56.0f);
        }
        spFA = 0;
        spF0 = M2C_FIELD(temp_s3, f32 *, 0x34);
        temp_s6_2 = temp_s5 < 6;
        spF4 = M2C_FIELD(temp_s3, f32 *, 0x38);
        func_001B9518(&spF0, temp_s6, sp108, M2C_FIELD(temp_fp, s8 *, 0x12));
        func_001B97F0(temp_s7, M2C_FIELD(temp_s3, f32 *, 0x34) + 120.0f, sp4C);
        func_001B9CB8(temp_fp, M2C_FIELD(temp_s3, f32 *, 0x34) + 120.0f, sp4C + 72.0f);
        temp_f12 = M2C_FIELD(temp_s3, f32 *, 0x5C);
        if (temp_s6_2 == 0) {
            func_001BA398(M2C_FIELD(temp_fp, s16 *, 0x4A), 2, temp_f12, M2C_FIELD(temp_s3, f32 *, 0x60) + 1.0f);
        } else {
            func_001BBC70(&D_00237B80, 2, temp_f12 + 32.0f, M2C_FIELD(temp_s3, f32 *, 0x60) + 1.0f);
        }
        if (temp_s6_2 == 0) {
            func_001BE7E0(temp_s5 / 6, sp, 1, 2, 0xC1800000, M2C_FIELD(temp_s3, f32 *, 0x5C) + 216.0f + 12.0f, M2C_FIELD(temp_s3, f32 *, 0x60) + 1.0f, &gMenuTexList, &D_002410E0);
            DrawSprite2D(sp, 0xC, 0x22, 0xC1800000);
            func_001BE7E0(3, sp, 1, 2, 0xC1800000);
        }
        spF0 = M2C_FIELD(temp_s3, f32 *, 0x5C);
        if (temp_s6_2 == 0) {
            var_s0 = 0;
            do {
                spF8 = var_s0 + 3;
                spF4 = (M2C_FIELD(temp_s3, f32 *, 0x60) + 48.0f + ((f32) var_s0 * 40.0f)) - 4.0f;
                temp_a2_2 = (((s32) (temp_s5 - 6) / 6) * 6) + var_s0;
                var_s0 += 1;
                func_001BAE50(&spF0, M2C_FIELD(temp_fp, s16 *, 0x4A), temp_a2_2, temp_s7);
            } while (var_s0 < 6);
        } else {
            var_s0_2 = 0;
            do {
                temp_a2_3 = var_s0_2;
                spF8 = var_s0_2 + 3;
                temp_f1 = (f32) var_s0_2 * 40.0f;
                var_s0_2 += 1;
                spF4 = (M2C_FIELD(temp_s3, f32 *, 0x60) + 48.0f + temp_f1) - 4.0f;
                func_001BA488(&spF0, temp_s7, temp_a2_3);
            } while (var_s0_2 < 6);
        }
        func_001BBEA8(M2C_FIELD(temp_s3, u32 *, 0x54), 0x28, M2C_FIELD(temp_s3, f32 *, 0x5C), (M2C_FIELD(temp_s3, f32 *, 0x60) + 48.0f + ((f32) (temp_s5 % 6) * 40.0f)) - 4.0f);
        if (temp_s6_2 == 0) {
            temp_v1_2 = M2C_FIELD(temp_s3, u32 *, 0x54);
            temp_hi_2 = (s32) D_002378C0 % 24;
            func_001BBCC8(&D_00241DF0, 4, M2C_BITWISE(f32, temp_hi_2), (M2C_FIELD(temp_s3, f32 *, 0x5C) - 24.0f) - fabsf((f32) temp_hi_2 - 12.0f), M2C_FIELD(temp_s3, f32 *, 0x60) + (f32) ((s32) (temp_v1_2 + (temp_v1_2 >> 0x1F)) >> 1));
        }
        if ((M2C_FIELD(temp_fp, s16 *, 0x4A) != 0) && ((temp_s5 / 6) < 3)) {
            temp_v0 = M2C_FIELD(temp_s3, u32 *, 0x54);
            temp_hi_3 = (s32) D_002378C0 % 24;
            func_001BBCC8(&D_00241DF0, 5, M2C_BITWISE(f32, temp_hi_3), M2C_FIELD(temp_s3, f32 *, 0x5C) + (f32) temp_v0 + fabsf((f32) temp_hi_3 - 12.0f), M2C_FIELD(temp_s3, f32 *, 0x60) + (f32) ((s32) (temp_v0 + (temp_v0 >> 0x1F)) >> 1));
        }
        func_001B8C08();
        if (D_002373E4 & 0x40) {
            D_002373E4 &= 0xFFFFFFBF;
            if (temp_s6_2 == 0) {
                func_001A4E50(M2C_FIELD(temp_fp, s16 *, 0x4A), temp_s5 - 6);
            } else {
                temp_v1_3 = D_0023A380 + ((temp_s7 * 0x18) + 0x18) + (temp_s5 * 4);
                MenuDrawSkillName(M2C_FIELD(temp_v1_3, s8 *, 0), M2C_FIELD(temp_v1_3, u16 *, 2));
            }
        } else if (D_002373E4 & 0x80) {
            D_002373E4 = (D_002373E4 & 0xFFFFFF7F) | 0x40;
        }
        break;
    case 0x1110:
    case 0x1120:
        func_001BBCC8(&D_00241D60, temp_s6, M2C_BITWISE(f32, temp_a2), (s32)&gMenuTexList, sp9C, spA0 - 48.0f);
        func_001BBCC8(&D_00237FC0, temp_s6, sp9C + 32.0f, spA0 - 48.0f);
        spF0 = sp9C;
        spF4 = spA0;
        spF8 = 2;
        func_001BAE50(&spF0, M2C_FIELD(temp_fp, s16 *, 0x4A), temp_s5 - 6, temp_s7);
        func_001BBCC8(&D_00241D60, sp104, M2C_FIELD(temp_s3, f32 *, 0xC), M2C_FIELD(temp_s3, f32 *, 0x10) - 48.0f);
        func_001BBCC8(&D_00237FC0, sp104, M2C_FIELD(temp_s3, f32 *, 0xC) + 32.0f, M2C_FIELD(temp_s3, f32 *, 0x10) - 48.0f);
        func_001B97F0(sp100, M2C_FIELD(temp_s3, f32 *, 0xC) + 24.0f, M2C_FIELD(temp_s3, f32 *, 0x10));
        func_001B9CB8(temp_s2, M2C_FIELD(temp_s3, f32 *, 0xC) + 24.0f, M2C_FIELD(temp_s3, f32 *, 0x10) + 72.0f);
        func_001BBCC8(&D_00241DF0, 2, ((f32) temp_s4 * 148.0f) + 40.0f, 120.0f - fabsf((f32) ((s32) D_002378C0 % 24) - 12.0f));
        if (gMenuPage == 0x1120) {
            var_s0_3 = 0;
            if (D_0023739C > 0) {
                do {
                    if (var_s0_3 != temp_s4) {
                        func_001BBCC8(&D_00241DF0, 2, ((f32) var_s0_3 * 148.0f) + 40.0f, 120.0f);
                    }
                    var_s0_3 += 1;
                } while (var_s0_3 < D_0023739C);
                return;
            }
        } else {
            func_001BBC70(&D_00237B80, 2, spD4 + 24.0f, spD8);
        }
        break;
    }
}
