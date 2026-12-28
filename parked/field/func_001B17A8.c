/* Score 53631: m2c draft, only repaired until it compiles. Types and control
   flow are not worked out yet. */
#include "common.h"

#define M2C_FIELD(base, type, offset) (*(type)((u8 *)(base) + (offset)))
#define M2C_UNK s32
#define M2C_BITWISE(type, x) ((type)(x))
#define M2C_ERROR(msg) 0
#ifndef NULL
#define NULL 0
#endif

M2C_UNK DrawSprite2D(void *, M2C_UNK, M2C_UNK, M2C_UNK, f32, f32); /* extern */
s32 EvtScnrFlagGet(M2C_UNK);                         /* extern */
M2C_UNK MenuDrawItemHelp(s32, M2C_UNK);                /* extern */
M2C_UNK func_001A4E50(s32, s32);                    /* extern */
M2C_UNK MenuDrawSkillName(s8, u16, s32, s32 *);         /* extern */
M2C_UNK MenuDrawSetSkillName(s32, s32);                    /* extern */
M2C_UNK func_001B8C08();                            /* extern */
M2C_UNK func_001B9518(f32 *, s32, s32, s8);         /* extern */
M2C_UNK func_001B97F0(s32, f32, f32);               /* extern */
M2C_UNK func_001B9CB8(void *, f32, f32);            /* extern */
M2C_UNK func_001BA118(s32, s32, f32, f32);          /* extern */
s32 func_001BA398();
M2C_UNK func_001BA488(f32 *, s32, s32);             /* extern */
M2C_UNK func_001BA9B8(f32 *, s32, s32);             /* extern */
M2C_UNK func_001BAE50(f32 *, s32, s32, s32);        /* extern */
s32 func_001BBBC8();
M2C_UNK func_001BBC70(M2C_UNK *, M2C_UNK, f32, f32); /* extern */
s32 func_001BBCC8();
s32 func_001BBEA8();
M2C_UNK func_001BBF78(M2C_UNK, M2C_UNK, f32, f32);  /* extern */
M2C_UNK func_001BE7E0(s32, void *, M2C_UNK, M2C_UNK, M2C_UNK); /* extern */
s32 func_001C9B80(s32, M2C_UNK *, f32, f32, M2C_UNK *, M2C_UNK *); /* extern */
s32 func_001C9D00(s32, f32, f32, M2C_UNK *, M2C_UNK *); /* extern */
extern M2C_UNK gMenuState;
extern s32 D_0023739C;
extern s32 D_002373A0;
extern M2C_UNK D_002373C0;
extern s32 D_002373E4;
extern s32 D_002378C0;
extern M2C_UNK D_00237D18;
extern void *gMovingWindows;
extern M2C_UNK gMenuTexList;
extern u16 gMenuPage;
extern s32 gMembers;
extern s32 mapModelTable;
extern s32 D_0023A374;
extern void *D_0023A37C;
extern s32 D_0023A380;
extern M2C_UNK D_002406C0;
extern s32 D_002406D0;
extern M2C_UNK D_002410E0;
extern M2C_UNK D_00241D60;
extern M2C_UNK D_00241DF0;
extern M2C_UNK D_2468C0;
extern M2C_UNK D_2468E0;
extern M2C_UNK D_246908;
extern M2C_UNK D_246930;

void func_001B17A8(void) {
    u8 sp[0x200];
    s32 sp68;
    s32 sp30;
    s32 sp2C;
    s32 sp20;
    f32 spF0;
    f32 spF4;
    u16 spF8;
    s16 spFA;
    u16 spFC;
    s64 sp170;
    s32 sp178;
    u8 *sp180;
    s32 sp184;
    s32 sp188;
    s32 sp18C;
    s32 sp190;
    s32 sp194;
    s32 sp198;
    s32 sp19C;
    s32 sp1A0;
    s32 sp1A4;
    s64 *sp1A8;
    f32 temp_f0;
    f32 temp_f12;
    f32 var_f12;
    s32 *temp_s0_3;
    s32 *temp_s0_4;
    s32 *temp_s0_5;
    s32 *temp_s0_6;
    s32 *var_s2;
    s32 *var_t0;
    s32 *var_t1;
    s32 temp_a0;
    s32 temp_a0_2;
    s32 temp_a1;
    s32 temp_a1_2;
    s32 temp_a1_3;
    s32 temp_a2;
    s32 temp_a2_2;
    s32 temp_a2_3;
    s32 temp_a2_4;
    s32 temp_a2_5;
    s32 temp_a3;
    s32 temp_fp;
    s32 temp_fp_2;
    s32 temp_hi;
    s32 temp_hi_2;
    s32 temp_hi_3;
    s32 temp_hi_4;
    s32 temp_hi_5;
    s32 temp_lo;
    s32 temp_s2;
    s32 temp_s3;
    s32 temp_s5;
    s32 temp_s5_2;
    s32 temp_s6;
    s32 temp_t0;
    s32 var_a1;
    s32 var_a2;
    s32 var_a2_2;
    s32 var_s0;
    s32 var_s0_3;
    s32 var_s1;
    s32 var_s1_2;
    s32 var_s1_3;
    s32 var_s1_4;
    s32 var_s1_5;
    s32 var_s1_6;
    s32 var_s1_7;
    s32 var_s1_8;
    s32 var_s3;
    s32 var_s4;
    s32 var_s6;
    s32 var_v0;
    s32 var_v0_2;
    s8 temp_v0_2;
    u16 *var_s0_2;
    u8 *temp_s0;
    u8 *temp_s0_2;
    u8 *temp_s4;
    u8 *temp_s5_3;
    u8 *temp_v0;
    u8 *var_a0;

    var_t1 = &D_002406D0;
    var_t0 = &sp20;
    if ((s32) &D_002406D0 & 7) {
        sp1A8 = &sp170;
        do {
            M2C_FIELD(var_t0, s64 *, 0) = (s64) M2C_FIELD(var_t1, s64 *, 0);
            M2C_FIELD(var_t0, s64 *, 8) = (s64) M2C_FIELD(var_t1, s64 *, 8);
            M2C_FIELD(var_t0, s64 *, 0x10) = (s64) M2C_FIELD(var_t1, s64 *, 0x10);
            M2C_FIELD(var_t0, s64 *, 0x18) = (s64) M2C_FIELD(var_t1, s64 *, 0x18);
            var_t1 += 0x20;
            var_t0 += 0x20;
        } while (var_t1 != (&D_002406D0 + 0xC0));
    } else {
        sp1A8 = &sp170;
        do {
            M2C_FIELD(var_t0, s64 *, 0) = (s64) M2C_FIELD(var_t1, s64 *, 0);
            M2C_FIELD(var_t0, s64 *, 8) = (s64) M2C_FIELD(var_t1, s64 *, 8);
            M2C_FIELD(var_t0, s64 *, 0x10) = (s64) M2C_FIELD(var_t1, s64 *, 0x10);
            M2C_FIELD(var_t0, s64 *, 0x18) = (s64) M2C_FIELD(var_t1, s64 *, 0x18);
            var_t1 += 0x20;
            var_t0 += 0x20;
        } while (var_t1 != (&D_002406D0 + 0xC0));
    }
    temp_lo = (s32) M2C_FIELD(&gMenuState, s32 *, 0x74) / 6;
    sp198 = M2C_FIELD(&gMenuState, s32 *, 0x74);
    sp184 = M2C_FIELD(&gMenuState, s32 *, 0x60);
    sp188 = M2C_FIELD(&gMenuState, s32 *, 0x64);
    sp18C = M2C_FIELD(&gMenuState, s32 *, 0x68);
    sp190 = M2C_FIELD(&gMenuState, s32 *, 0x6C);
    sp194 = M2C_FIELD(&gMenuState, s32 *, 0x70);
    *var_t0 = *var_t1;
    temp_s4 = gMovingWindows;
    temp_s5 = D_0023A374;
    temp_s6 = mapModelTable;
    sp19C = *((M2C_FIELD(&gMenuState, s32 *, 0x60) * 4) + &D_002373C0);
    sp180 = D_0023A37C;
    sp170 = M2C_FIELD(&D_002406C0, s64 *, 0);
    sp178 = M2C_FIELD(&D_002406C0, s32 *, 8);
    temp_fp = (&D_002373A0)[M2C_FIELD(&gMenuState, s32 *, 0x60)];
    sp1A0 = temp_lo;
    if (!(gMenuPage & 0xF0)) {
        temp_hi = (s32) D_002378C0 % 24;
        func_001BBCC8(&D_00241DF0, 0, temp_hi, temp_lo, (((f32) (*(sp1A8 + ((u32) (gMenuPage & 0xF00) >> 6)) * 0x30) + 328.0f) - 24.0f) - fabsf((f32) temp_hi - 12.0f), 0x42400000);
        temp_hi_2 = (s32) D_002378C0 % 24;
        func_001BBCC8(&D_00241DF0, 1, temp_hi_2, M2C_BITWISE(s32, ((f32) (*(sp1A8 + ((u32) (gMenuPage & 0xF00) >> 6)) * 0x30) + 328.0f + 24.0f + fabsf((f32) temp_hi_2 - 12.0f))), 48.0f);
    }
    switch (gMenuPage) {                           /* irregular */
    case 0x4000:
        func_001BBC70(&D_00237D18, 5, sp2C + 24.0f, sp30 + 1.0f);
        if (EvtScnrFlagGet(0x8DF) != 0) {
            spFA = -1;
            spF0 = sp2C + 24.0f + 0.0f;
            spF4 = sp30 + 48.0f;
            func_001B9518(&spF0, 0, sp184, M2C_FIELD((gMembers + (D_002373A0 * 0x6C)), s8 *, 0x12));
        } else {
            var_s1 = 0;
            if (D_0023739C > 0) {
                do {
                    temp_fp_2 = (&D_002373A0)[var_s1];
                    spFA = -1;
                    temp_a1 = temp_fp_2;
                    spF0 = sp2C + 24.0f + (f32) (var_s1 * 0x78);
                    temp_s0 = gMembers + (temp_fp_2 * 0x6C);
                    spF4 = sp30 + 48.0f;
                    temp_a2 = var_s1;
                    var_s1 += 1;
                    func_001B9518(&spF0, temp_a1, temp_a2, M2C_FIELD(temp_s0, s8 *, 0x12));
                } while (var_s1 < D_0023739C);
            }
        }
        func_001BBF78(0x64, 0x64, (sp2C + 24.0f + (f32) (sp184 * 0x78)) - 4.0f, (sp30 + 48.0f) - 4.0f);
        return;
    case 0x4010:
        temp_s0_2 = gMembers + (temp_fp * 0x6C);
        func_001BBC70(&D_00237D18, 0xB, M2C_FIELD(temp_s4, f32 *, 0x34) + 24.0f, M2C_FIELD(temp_s4, f32 *, 0x38) + 1.0f);
        spFA = 0;
        spF0 = M2C_FIELD(temp_s4, f32 *, 0xC);
        spF4 = M2C_FIELD(temp_s4, f32 *, 0x10);
        if (EvtScnrFlagGet(0x8DF) != 0) {
            func_001B9518(&spF0, D_002373A0, sp184, M2C_FIELD(temp_s0_2, s8 *, 0x12));
        } else if (D_002373E4 & 2) {
            func_001B9518(&spF0, sp19C, sp184 + 4, M2C_FIELD(temp_s0_2, s8 *, 0x12));
        } else {
            func_001B9518(&spF0, sp19C, sp184, M2C_FIELD(temp_s0_2, s8 *, 0x12));
        }
        var_s1_2 = 0;
        func_001B97F0(temp_fp, M2C_FIELD(temp_s4, f32 *, 0xC) + 120.0f, sp68);
        func_001B9CB8(temp_s0_2, M2C_FIELD(temp_s4, f32 *, 0xC) + 120.0f, sp68 + 72.0f);
        spF8 = 4;
        spF0 = M2C_FIELD(temp_s4, f32 *, 0x34);
        spF4 = M2C_FIELD(temp_s4, f32 *, 0x38) + 48.0f;
        do {
            temp_a2_2 = var_s1_2;
            var_s1_2 += 1;
            func_001BA488(&spF0, temp_fp, temp_a2_2);
            spF8 += 1;
            spF4 += 40.0f;
        } while (var_s1_2 < 6);
        func_001BBEA8(M2C_FIELD(temp_s4, s32 *, 0x2C), 0x28, M2C_FIELD(temp_s4, f32 *, 0x34), M2C_FIELD(temp_s4, f32 *, 0x38) + 48.0f + ((f32) sp188 * 40.0f));
        if (D_0023739C >= 2) {
            func_001BBCC8(&D_00241DF0, 0, M2C_BITWISE(s32, ((M2C_FIELD(temp_s4, f32 *, 0xC) - 24.0f) - fabsf((f32) ((s32) D_002378C0 % 24) - 12.0f))), M2C_BITWISE(s32, (M2C_FIELD(temp_s4, f32 *, 0x10) - 56.0f)));
            temp_hi_3 = (s32) D_002378C0 % 24;
            func_001BBCC8(&D_00241DF0, 1, temp_hi_3, M2C_BITWISE(s32, (M2C_FIELD(temp_s4, f32 *, 0xC) + 96.0f + fabsf((f32) temp_hi_3 - 12.0f))), M2C_FIELD(temp_s4, f32 *, 0x10) - 56.0f);
        }
        func_001B8C08();
        if (D_002373E4 & 0x40) {
            D_002373E4 &= 0xFFFFFFBF;
            temp_v0 = D_0023A380 + ((temp_fp * 0x18) + 0x18) + (sp188 * 4);
            MenuDrawSkillName(M2C_FIELD(temp_v0, s8 *, 0), M2C_FIELD(temp_v0, u16 *, 2), sp188, &D_002373E4);
        } else if (D_002373E4 & 0x80) {
            D_002373E4 = (D_002373E4 & 0xFFFFFF7F) | 0x40;
        }
        break;
    case 0x4100:
        func_001BBC70(&D_00237D18, 5, sp2C + 24.0f, sp30 + 1.0f);
        if (*(s32 *)(s32)0x246A70 != 0) {
            var_s1_3 = 0;
            var_v0 = 0 * 2;
            do {
                var_s3 = var_v0 + 4;
                var_s2 = (var_s1_3 * 8) + &D_246908;
                var_s0 = 0;
loop_41:
                temp_a0 = *var_s2;
                if (temp_a0 != 0) {
                    func_001BA118(temp_a0, var_s3, sp2C + 24.0f + ((f32) var_s0 * 240.0f), (sp30 + 48.0f + ((f32) var_s1_3 * 24.0f)) - 4.0f);
                }
                var_s0 += 1;
                var_s3 += 1;
                var_s2 += 4;
                if (var_s0 < 2) {
                    goto loop_41;
                }
                var_s1_3 += 1;
                var_v0 = var_s1_3 * 2;
            } while (var_s1_3 < 4);
            var_f12 = (f32) (sp18C & 1);
            var_v0_2 = sp18C - (sp18C >> 0x1F);
block_65:
            func_001BBEA8(0xE0, 0x18, sp2C + 24.0f + (var_f12 * 240.0f), (sp30 + 48.0f + ((f32) (var_v0_2 >> 1) * 24.0f)) - 4.0f);
        }
        break;
    case 0x4110:
        temp_s5_2 = sp18C * 4;
        var_s1_4 = 0;
        func_001BBC70(&D_00237D18, 0xB, M2C_FIELD(temp_s4, f32 *, 0x34) + 24.0f, M2C_FIELD(temp_s4, f32 *, 0x38));
        temp_s0_3 = temp_s5_2 + &D_246908;
        func_001BA118(*temp_s0_3, 2, M2C_FIELD(temp_s4, f32 *, 0x5C) + 24.0f, M2C_FIELD(temp_s4, f32 *, 0x60));
        func_001BBC70(&D_00237D18, 9, M2C_FIELD(temp_s4, f32 *, 0x5C) + 24.0f, M2C_FIELD(temp_s4, f32 *, 0x60) + 24.0f);
        func_001BE7E0(func_001C9D00(*temp_s0_3, M2C_FIELD(temp_s4, f32 *, 0x5C) + 168.0f, M2C_FIELD(temp_s4, f32 *, 0x60) + 24.0f, &gMenuTexList, &D_002410E0), sp, 1, 2, 0xC1800000);
        func_001BBC70(&D_00237D18, 7, M2C_FIELD(temp_s4, f32 *, 0x5C) + 12.0f, (M2C_FIELD(temp_s4, f32 *, 0x60) + 72.0f) - 2.0f);
        func_001BBC70(&D_00237D18, 8, M2C_FIELD(temp_s4, f32 *, 0x5C) + 12.0f, (M2C_FIELD(temp_s4, f32 *, 0x60) + 96.0f) - 2.0f);
        spF0 = M2C_FIELD(temp_s4, f32 *, 0x34);
        spF8 = 4;
        spFA = 2;
        var_s0_2 = (sp18C << 5) + &D_246930;
        spF4 = (M2C_FIELD(temp_s4, f32 *, 0x38) + 48.0f) - 4.0f;
        do {
            temp_a2_3 = var_s1_4;
            spFC = *var_s0_2;
            var_s1_4 += 1;
            func_001BA9B8(&spF0, *temp_s0_3, temp_a2_3);
            var_s0_2 += 4;
            spF8 += 1;
            spF4 += 40.0f;
        } while (var_s1_4 < 6);
        func_001BBEA8(M2C_FIELD(temp_s4, s32 *, 0x2C), 0x28, M2C_FIELD(temp_s4, f32 *, 0x34), (M2C_FIELD(temp_s4, f32 *, 0x38) + 48.0f + ((f32) (sp190 % 6) * 40.0f)) - 4.0f);
        if (*(s32 *)0x246A70 >= 2) {
            func_001BBCC8(&D_00241DF0, 0, M2C_BITWISE(s32, ((M2C_FIELD(temp_s4, f32 *, 0x5C) - 24.0f) - fabsf((f32) ((s32) D_002378C0 % 24) - 12.0f))), M2C_BITWISE(s32, M2C_FIELD(temp_s4, f32 *, 0x60)));
            temp_hi_4 = (s32) D_002378C0 % 24;
            func_001BBCC8(&D_00241DF0, 1, temp_hi_4, M2C_BITWISE(s32, (((M2C_FIELD(temp_s4, f32 *, 0x5C) + 264.0f) - 12.0f) + fabsf((f32) temp_hi_4 - 12.0f))), M2C_FIELD(temp_s4, f32 *, 0x60));
        }
        func_001BBBC8(0x10, (M2C_UNK *)0x42200000, 0x43CC0000);
        func_001B8C08();
        if (D_002373E4 & 0x40) {
            temp_s0_4 = temp_s5_2 + &D_246908;
            D_002373E4 &= 0xFFFFFFBF;
            MenuDrawItemHelp(*temp_s0_4, 0xE);
            MenuDrawSetSkillName(*temp_s0_4, sp190);
        } else {
block_94:
            if (D_002373E4 & 0x80) {
                D_002373E4 = (D_002373E4 & 0xFFFFFF7F) | 0x40;
            }
        }
        break;
    case 0x4200:
        func_001BBC70(&D_00237D18, 5, sp2C + 24.0f, sp30 + 1.0f);
        if (*(s32 *)(s32)0x246900 != 0) {
            var_s1_5 = 0;
            sp1A4 = sp194 & 1;
            do {
                temp_s2 = var_s1_5 * 2;
                var_s0_3 = 0;
                if (temp_s2 < *(s32 *)(s32)0x246900) {
                    var_s4 = var_s1_5 + 1;
loop_57:
                    temp_a2_4 = var_s0_3 * 0xF0;
                    temp_a0_2 = *(((var_s0_3 + temp_s2) * 4) + &D_2468C0);
                    temp_f12 = (f32) temp_a2_4;
                    temp_a1_2 = var_s0_3 + (temp_s2 + 4);
                    var_s0_3 += 1;
                    func_001BA398(temp_a0_2, temp_a1_2, M2C_BITWISE(f32, temp_a2_4), sp2C + 24.0f + temp_f12, (sp30 + 48.0f + (f32) (var_s1_5 * 0x18)) - 4.0f);
                    if (var_s0_3 < 2) {
                        if ((var_s0_3 + temp_s2) >= *(s32 *)(s32)0x246900) {

                        } else {
                            goto loop_57;
                        }
                    }
                } else {
                    var_s4 = var_s1_5 + 1;
                }
                var_s1_5 = var_s4;
            } while (var_s1_5 < 4);
            var_f12 = (f32) sp1A4;
            var_v0_2 = sp194 - (sp194 >> 0x1F);
            goto block_65;
        }
        break;
    case 0x4210:
        temp_s3 = sp194 * 4;
        temp_a2_5 = M2C_FIELD(((*(temp_s3 + &D_2468C0) * 0x50) + temp_s6), s32 *, 0x44);
        if (temp_a2_5 != 0xFFFFFFFF) {
            var_s1_6 = 0x11;
            temp_t0 = sp198 * 4;
            var_a2 = 0;
            var_s6 = sp198 < 6;
            temp_s5_3 = (M2C_FIELD((mapModelTable + temp_a2_5), u8 *, 0x1A) * 0x48) + temp_s5;
            temp_a3 = temp_s5_3 + 2;
            var_a0 = temp_s5_3;
            sp180 += *(temp_s5_3 + temp_t0) * 0x6C;
            do {
                temp_v0_2 = M2C_FIELD(var_a0, s8 *, 1);
                var_s1_6 -= 1;
                var_a0 += 4;
                var_a2 += temp_v0_2;
            } while (var_s1_6 >= 0);
            if (var_a2 >= *(s32 *)(temp_a3 + temp_t0)) {
                func_001BBBC8(M2C_FIELD(sp180, s8 *, 0x17), &D_00237D18, var_a2, temp_a3, 0x42200000, 0x43CC0000);
            }
        } else {
            var_s6 = sp198 < 6;
        }
        M2C_FIELD(&D_00237D18, u16 *, 0xEC) = 0xFU;
        var_s1_7 = 0;
        do {
            temp_f0 = (f32) var_s1_7 * 96.0f;
            var_s1_7 += 1;
            func_001BBC70(&D_00237D18, 0xB, M2C_FIELD(temp_s4, f32 *, 0x34) + 12.0f + temp_f0, M2C_FIELD(temp_s4, f32 *, 0x38) + 1.0f);
            M2C_FIELD(&D_00237D18, u16 *, 0xEC) = (u16) (M2C_FIELD(&D_00237D18, u16 *, 0xEC) + 1);
        } while (var_s1_7 < 3);
        M2C_FIELD(&D_00237D18, u16 *, 0xEC) = 0xFU;
        func_001BBEA8(0x48, 0x18, 1.35e-43f, M2C_FIELD(temp_s4, f32 *, 0x34) + 12.0f + (f32) ((sp198 / 6) * 0x60), M2C_FIELD(temp_s4, f32 *, 0x38) + 1.0f);
        temp_s0_5 = temp_s3 + &D_2468C0;
        func_001BA398(*temp_s0_5, 2, M2C_FIELD(temp_s4, f32 *, 0x5C) + 24.0f, M2C_FIELD(temp_s4, f32 *, 0x60));
        func_001BBC70(&D_00237D18, 9, M2C_FIELD(temp_s4, f32 *, 0x5C) + 24.0f, M2C_FIELD(temp_s4, f32 *, 0x60) + 24.0f);
        func_001BE7E0(func_001C9B80(*temp_s0_5, &D_002410E0, M2C_FIELD(temp_s4, f32 *, 0x5C) + 168.0f, M2C_FIELD(temp_s4, f32 *, 0x60) + 24.0f, &gMenuTexList, &D_002410E0), sp, 1, 2, 0xC1800000);
        temp_a1_3 = *(temp_s3 + &D_2468E0);
        if (temp_a1_3 != -1) {
            if (temp_a1_3 >= 7) {
                var_a1 = 0;
                goto block_80;
            }
            if (temp_a1_3 == 6) {
                var_a1 = 3;
block_80:
                func_001BBCC8(&D_00241D60, var_a1, (s32) &D_2468E0, M2C_BITWISE(s32, (M2C_FIELD(temp_s4, f32 *, 0x5C) + 216.0f)), M2C_FIELD(temp_s4, f32 *, 0x60) + 24.0f);
            } else {
                func_001BBCC8(&D_00241D60, temp_a1_3, (s32) &D_2468E0, M2C_BITWISE(s32, (M2C_FIELD(temp_s4, f32 *, 0x5C) + 216.0f)), M2C_FIELD(temp_s4, f32 *, 0x60) + 24.0f);
            }
        }
        func_001BBC70(&D_00237D18, 7, M2C_FIELD(temp_s4, f32 *, 0x5C) + 12.0f, (M2C_FIELD(temp_s4, f32 *, 0x60) + 72.0f) - 2.0f);
        func_001BBC70(&D_00237D18, 8, M2C_FIELD(temp_s4, f32 *, 0x5C) + 12.0f, (M2C_FIELD(temp_s4, f32 *, 0x60) + 96.0f) - 2.0f);
        if (*(s32 *)0x246900 >= 2) {
            func_001BBCC8(&D_00241DF0, 0, M2C_BITWISE(s32, ((M2C_FIELD(temp_s4, f32 *, 0x5C) - 24.0f) - fabsf((f32) ((s32) D_002378C0 % 24) - 12.0f))), M2C_BITWISE(s32, M2C_FIELD(temp_s4, f32 *, 0x60)));
            temp_hi_5 = (s32) D_002378C0 % 24;
            func_001BBCC8(&D_00241DF0, 1, temp_hi_5, M2C_BITWISE(s32, (((M2C_FIELD(temp_s4, f32 *, 0x5C) + 264.0f) - 12.0f) + fabsf((f32) temp_hi_5 - 12.0f))), M2C_FIELD(temp_s4, f32 *, 0x60));
        }
        var_s1_8 = 0;
        spF0 = M2C_FIELD(temp_s4, f32 *, 0x34);
        spF8 = 4;
        spF4 = (M2C_FIELD(temp_s4, f32 *, 0x38) + 48.0f) - 4.0f;
        var_a2_2 = sp1A0 * 6;
        do {
            if (var_a2_2 < 0x12) {
                func_001BAE50(&spF0, *(temp_s3 + &D_2468C0), var_a2_2, temp_fp);
                spF8 += 1;
                spF4 += 40.0f;
            }
            var_s1_8 += 1;
            var_a2_2 = var_s1_8 + (sp1A0 * 6);
        } while (var_s1_8 < 6);
        func_001BBEA8(M2C_FIELD(temp_s4, s32 *, 0x2C), 0x28, M2C_BITWISE(f32, var_a2_2), M2C_FIELD(temp_s4, f32 *, 0x34), (M2C_FIELD(temp_s4, f32 *, 0x38) + 48.0f + ((f32) (sp198 % 6) * 40.0f)) - 4.0f);
        if (var_s6 == 0) {
            DrawSprite2D(sp, 4, 0x22, 0xC16E6666, (M2C_FIELD(temp_s4, f32 *, 0x34) - 24.0f) - fabsf((f32) ((s32) D_002378C0 % 24) - 12.0f), M2C_FIELD(temp_s4, f32 *, 0x38) + 144.0f);
        }
        if ((((sp198 / 6) * 6) + 6) < 0x12) {
            DrawSprite2D(sp, 5, 0x22, 0xC16E6666, M2C_FIELD(temp_s4, f32 *, 0x34) + 264.0f + fabsf((f32) ((s32) D_002378C0 % 24) - 12.0f), M2C_FIELD(temp_s4, f32 *, 0x38) + 144.0f);
        }
        func_001B8C08();
        if (D_002373E4 & 0x40) {
            temp_s0_6 = temp_s3 + &D_2468C0;
            D_002373E4 &= 0xFFFFFFBF;
            MenuDrawItemHelp(*temp_s0_6, 0xE);
            func_001A4E50(*temp_s0_6, sp198);
        } else {
            goto block_94;
        }
        break;
    }
}
