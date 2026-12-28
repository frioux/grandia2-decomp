/* Score 35194: m2c draft, only repaired until it compiles. Types and control
   flow are not worked out yet. */
#include "common.h"
#include "slots.h"

#define M2C_FIELD(base, type, offset) (*(type)((u8 *)(base) + (offset)))
#define M2C_UNK s32
#define M2C_BITWISE(type, x) ((type)(x))
#define M2C_ERROR(msg) 0
#ifndef NULL
#define NULL 0
#endif

M2C_UNK func_001B9518(f32 *, s32, s32, s8);         /* extern */
M2C_UNK func_001B97F0(s32, f32, f32);               /* extern */
M2C_UNK func_001B9CB8(M2C_UNK *, f32, f32);         /* extern */
M2C_UNK func_001B9E58(M2C_UNK *, f32, f32);         /* extern */
M2C_UNK func_001BA9B8(f32 *, s8, s8);               /* extern */
M2C_UNK func_001BB378(s16, s32, f32, f32);          /* extern */
s32 func_001BBC70();
s32 func_001BBCC8();
M2C_UNK func_001BBD20(M2C_UNK, M2C_UNK, M2C_UNK *, M2C_UNK *, f32, f32); /* extern */
M2C_UNK func_001BBEA8(M2C_UNK, M2C_UNK, f32, f32);  /* extern */
s32 func_001BE7E0();
M2C_UNK func_001C8998(M2C_UNK *, M2C_UNK, M2C_UNK, M2C_UNK); /* extern */
M2C_UNK func_001C9288(M2C_UNK *, M2C_UNK, M2C_UNK, M2C_UNK); /* extern */
extern M2C_UNK gMenuState;
extern s32 D_0023739C;
extern M2C_UNK D_002373A0;
extern M2C_UNK D_002373C0;
extern s32 D_002378C0;
extern M2C_UNK D_00237C88;
extern M2C_UNK D_00237FC0;
extern void *gMovingWindows;
extern M2C_UNK gMenuTexList;
extern u16 gMenuPage;
extern s32 gMembers;
extern M2C_UNK D_002404B8;
extern M2C_UNK D_002410E0;
extern M2C_UNK D_00241D60;
extern M2C_UNK D_00241DF0;

void func_001B0750(void) {
    s32 sp68;
    s32 sp64;
    s32 sp156;
    s32 sp158;
    s32 sp15A;
    s32 sp152;
    s32 sp154;
    s32 sp14A;
    s32 sp14E;
    s32 sp14C;
    s32 sp150;
    u8 sp[0x200];
    s32 sp148;
    s32 sp30;
    s32 sp4C;
    s32 sp48;
    s32 sp110;
    s32 spF4;
    s32 saved_reg_s6;
    s32 spF0;
    s32 sp20;
    s32 sp120;
    f32 sp190;
    f32 sp194;
    u16 sp198;
    s16 sp19A;
    s32 sp1A0;
    f32 *sp1A4;
    M2C_UNK *temp_s4;
    M2C_UNK *var_a3;
    M2C_UNK *var_t0;
    f32 temp_f21;
    s16 var_a0;
    s16 var_a0_2;
    s16 var_s6;
    s32 temp_a0;
    s32 temp_a1_2;
    s32 temp_a1_3;
    s32 temp_hi;
    s32 temp_s0;
    s32 temp_s1;
    s32 temp_s5;
    s32 temp_s7;
    s32 temp_s7_2;
    s32 temp_s7_3;
    s32 temp_v0;
    s32 temp_v0_2;
    s32 var_s1;
    s32 var_s1_2;
    s32 var_s1_3;
    s32 var_s1_4;
    s32 var_s2;
    s32 var_s2_2;
    s32 var_v0;
    s8 *temp_s2;
    s8 *temp_v1;
    s8 *var_v0_2;
    u32 temp_a1;
    u8 *temp_s3;

    var_s6 = saved_reg_s6;
    var_t0 = &D_002404B8;
    var_a3 = &sp20;
    if ((s32) &D_002404B8 & 7) {
        do {
            M2C_FIELD(var_a3, s64 *, 0) = (s64) M2C_FIELD(var_t0, s64 *, 0);
            M2C_FIELD(var_a3, s64 *, 8) = (s64) M2C_FIELD(var_t0, s64 *, 8);
            M2C_FIELD(var_a3, s64 *, 0x10) = (s64) M2C_FIELD(var_t0, s64 *, 0x10);
            M2C_FIELD(var_a3, s64 *, 0x18) = (s64) M2C_FIELD(var_t0, s64 *, 0x18);
            var_t0 += 0x20;
            var_a3 += 0x20;
        } while (var_t0 != (&D_002404B8 + 0xE0));
    } else {
        do {
            M2C_FIELD(var_a3, s64 *, 0) = (s64) M2C_FIELD(var_t0, s64 *, 0);
            M2C_FIELD(var_a3, s64 *, 8) = (s64) M2C_FIELD(var_t0, s64 *, 8);
            M2C_FIELD(var_a3, s64 *, 0x10) = (s64) M2C_FIELD(var_t0, s64 *, 0x10);
            M2C_FIELD(var_a3, s64 *, 0x18) = (s64) M2C_FIELD(var_t0, s64 *, 0x18);
            var_t0 += 0x20;
            var_a3 += 0x20;
        } while (var_t0 != (&D_002404B8 + 0xE0));
    }
    sp1A0 = M2C_FIELD(&gMenuState, s32 *, 0x4C);
    temp_s1 = M2C_FIELD(&gMenuState, s32 *, 0x48);
    M2C_FIELD(var_a3, s64 *, 0) = (s64) M2C_FIELD(var_t0, s64 *, 0);
    M2C_FIELD(var_a3, s64 *, 8) = (s64) M2C_FIELD(var_t0, s64 *, 8);
    M2C_FIELD(var_a3, s64 *, 0x10) = (s64) M2C_FIELD(var_t0, s64 *, 0x10);
    M2C_FIELD(var_a3, s32 *, 0x18) = (s32) M2C_FIELD(var_t0, s32 *, 0x18);
    temp_a0 = temp_s1 * 4;
    temp_s7 = *(temp_a0 + &D_002373A0);
    temp_s3 = gMovingWindows;
    temp_s4 = gMembers + (temp_s7 * 0x6C);
    temp_s0 = *(temp_a0 + &D_002373C0);
    if (gMenuPage == 0x3000) {
        func_001BBD20(3, 0x3000, &D_002373C0, var_a3, spF0, spF4 - 56.0f);
        func_001BBC70(&D_00237C88, 1, spF0 + 48.0f, (spF4 - 48.0f) - 4.0f);
        func_001BBC70(&D_00237C88, 3, spF0 + 24.0f, spF4);
        func_001BBCC8(&D_00241D60, temp_s0, M2C_FIELD(temp_s3, f32 *, 0xC), M2C_FIELD(temp_s3, f32 *, 0x10) - 48.0f);
        func_001BBCC8(&D_00237FC0, temp_s0, M2C_FIELD(temp_s3, f32 *, 0xC) + 32.0f, M2C_FIELD(temp_s3, f32 *, 0x10) - 48.0f);
        func_001BBCC8(&D_00241DF0, 2, ((f32) temp_s1 * 148.0f) + 40.0f, 120.0f - fabsf((f32) ((s32) D_002378C0 % 24) - 12.0f));
        func_001B97F0(temp_s7, M2C_FIELD(temp_s3, f32 *, 0xC) + 24.0f, sp110);
        func_001B9CB8(temp_s4, M2C_FIELD(temp_s3, f32 *, 0xC) + 24.0f, sp110 + 72.0f);
        return;
    }
    func_001BBD20(3, 0x3000, &D_002373C0, var_a3, 32.0f, 40.0f);
    func_001BBC70(&D_00237C88, 1, 70.0f, 44.0f);
    func_001BBC70(&D_00237C88, 5, sp48 + 24.0f, sp4C + 1.0f);
    func_001BBEA8((sp1A0 == 0) ? 0x6C : 0x48, 0x18, sp48 + 24.0f + ((f32) sp1A0 * 12.0f * 10.0f), sp4C + 1.0f);
    sp1A4 = &sp190;
    sp19A = 0;
    sp190 = M2C_FIELD(temp_s3, f32 *, 0x34);
    sp194 = M2C_FIELD(temp_s3, f32 *, 0x38);
    func_001B9518(&sp190, temp_s0, temp_s1, M2C_FIELD(temp_s4, s8 *, 0x12));
    if (D_0023739C >= 2) {
        func_001BBCC8(&D_00241DF0, 0, (M2C_FIELD(temp_s3, f32 *, 0x34) - 24.0f) - fabsf((f32) ((s32) D_002378C0 % 24) - 12.0f), M2C_FIELD(temp_s3, f32 *, 0x38) - 56.0f);
        temp_hi = (s32) D_002378C0 % 24;
        func_001BBCC8(&D_00241DF0, 1, M2C_BITWISE(f32, temp_hi), M2C_FIELD(temp_s3, f32 *, 0x34) + 96.0f + fabsf((f32) temp_hi - 12.0f), M2C_FIELD(temp_s3, f32 *, 0x38) - 56.0f);
    }
    (*(M2C_UNK (**)(M2C_UNK *, M2C_UNK *, M2C_UNK))memcpySlot)(&sp120, temp_s4, 0x6C);
    var_s1 = 0;
    func_001C9288(&sp120, 0, 0, 0);
    func_001C8998(&sp120, -1, 0, 3);
    func_001B97F0(temp_s7, M2C_FIELD(temp_s3, f32 *, 0x34) + 120.0f, sp30);
    func_001B9CB8(&sp120, M2C_FIELD(temp_s3, f32 *, 0x34) + 120.0f, sp30 + 72.0f);
    M2C_FIELD(&D_00237C88, u16 *, 0x38) = 1U;
    do {
        var_s2 = 0;
        temp_s7_2 = var_s1 + 1;
loop_12:
        func_001BBC70(&D_00237C88, 2, M2C_FIELD(temp_s3, f32 *, 0x34) + ((f32) var_s1 * 144.0f) + 12.0f, (M2C_FIELD(temp_s3, f32 *, 0x38) + 144.0f + ((f32) var_s2 * 24.0f)) - 4.0f);
        temp_a1 = var_s2 + (var_s1 * 3);
        M2C_FIELD(&D_00237C88, u16 *, 0x38) = (u16) (M2C_FIELD(&D_00237C88, u16 *, 0x38) + 1);
        switch (temp_a1) {                          /* switch 1 */
        case 0:                                     /* switch 1 */
            var_a0 = sp148;
block_19:
            func_001BE7E0(var_a0, sp, 1, 3, 0xC1800000);
            break;
        case 1:                                     /* switch 1 */
            var_a0 = sp14C;
            goto block_19;
        case 2:                                     /* switch 1 */
            var_a0 = sp150;
            goto block_19;
        case 3:                                     /* switch 1 */
            var_a0 = sp14A;
            goto block_19;
        case 4:                                     /* switch 1 */
            var_a0 = sp14E;
            goto block_19;
        case 5:                                     /* switch 1 */
            func_001BE7E0(sp152, sp, 1, 3, 0xC1800000);
            break;
        }
        var_s2 += 1;
        temp_v0 = temp_s7_2 < 2;
        if (var_s2 < 3) {
            goto loop_12;
        }
        var_s1 = temp_s7_2;
    } while (temp_v0 != 0);
    if (sp1A0 == 0) {
        var_s1_2 = 0;
        var_v0 = 0U < 6U;
        do {
            if (var_v0 != 0) {
                switch (var_s1_2) {                 /* switch 2 */
                case 0:                             /* switch 2 */
                    var_s6 = M2C_FIELD(temp_s4, s16 *, 0x40);
                    break;
                case 1:                             /* switch 2 */
                    var_s6 = M2C_FIELD(temp_s4, s16 *, 0x42);
                    break;
                case 2:                             /* switch 2 */
                    var_s6 = M2C_FIELD(temp_s4, s16 *, 0x44);
                    break;
                case 3:                             /* switch 2 */
                    var_s6 = M2C_FIELD(temp_s4, s16 *, 0x46);
                    break;
                case 4:                             /* switch 2 */
                    var_s6 = M2C_FIELD(temp_s4, s16 *, 0x48);
                    break;
                case 5:                             /* switch 2 */
                    var_s6 = M2C_FIELD(temp_s4, s16 *, 0x4A);
                    break;
                }
            }
            temp_v0_2 = var_s1_2 * 0x18;
            temp_a1_2 = var_s1_2 + 0xE;
            var_s1_2 += 1;
            func_001BB378(var_s6, temp_a1_2, sp48, sp4C + 48.0f + (f32) temp_v0_2);
            var_v0 = (u32) var_s1_2 < 6U;
        } while (var_s1_2 < 6);
        var_s1_3 = 0;
        do {
            temp_s7_3 = var_s1_3 + 1;
            var_s2_2 = 0;
            temp_s5 = var_s1_3 * 2;
            temp_f21 = (f32) var_s1_3 * 24.0f;
loop_36:
            func_001BBC70(&D_00237C88, 2, sp48 + ((f32) var_s2_2 * 144.0f) + 12.0f, (sp4C + 216.0f + temp_f21) - 4.0f);
            M2C_FIELD(&D_00237C88, u16 *, 0x38) = (u16) (M2C_FIELD(&D_00237C88, u16 *, 0x38) + 1);
            temp_a1_3 = var_s2_2 + temp_s5;
            if (temp_a1_3 != 1) {
                if (temp_a1_3 < 2) {
                    var_a0_2 = sp154;
                    if (temp_a1_3 != 0) {
                        var_s2_2 += 1;
                    } else {
                        goto block_47;
                    }
                } else if (temp_a1_3 != 2) {
                    var_a0_2 = sp15A;
                    if (temp_a1_3 != 3) {
                        var_s2_2 += 1;
                    } else {
                        goto block_47;
                    }
                } else {
                    var_a0_2 = sp158;
                    goto block_47;
                }
            } else {
                var_a0_2 = sp156;
block_47:
                var_s2_2 += 1;
                func_001BE7E0(var_a0_2, sp, 1, 3, 0xC1800000);
            }
            var_s1_3 = temp_s7_3;
            if (var_s2_2 < 2) {
                goto loop_36;
            }
        } while (var_s1_3 < 2);
        func_001B9E58(&sp120, sp48, (sp4C + 288.0f) - 4.0f);
    } else {
        sp198 = 0xE;
        sp190 = sp48;
        sp19A = 0;
        sp194 = sp4C + 48.0f + 4.0f;
        var_s1_4 = 0;
        if (M2C_FIELD(temp_s4, s8 *, 0x4C) > 0) {
            temp_s2 = temp_s4 + 0x4D;
            var_v0_2 = temp_s2;
            do {
                temp_v1 = temp_s4 + 0x53 + var_s1_4;
                var_s1_4 += 1;
                func_001BA9B8(sp1A4, *var_v0_2, *temp_v1);
                sp198 += 1;
                sp194 += 48.0f;
                var_v0_2 = temp_s2 + var_s1_4;
            } while (var_s1_4 < M2C_FIELD(temp_s4, s8 *, 0x4C));
        }
    }
    func_001BBC70(&D_00237C88, 3, (s32)&D_002410E0, sp64 + 36.0f, sp68);
    func_001BE7E0((s16) M2C_FIELD(temp_s4, s32 *, 0x14), sp, 1, 7, 0xC1800000, sp64 + 120.0f + 12.0f, sp68, &gMenuTexList, &D_002410E0);
    func_001BBCC8(&D_002410E0, 0x11, sp64 + 216.0f + 12.0f, sp68);
    func_001BBC70(&D_00237C88, 4, sp64 + 24.0f, sp68 + 24.0f);
    func_001BE7E0((s16) M2C_FIELD(temp_s4, s32 *, 0x18), sp, 1, 7, 0xC1800000, sp64 + 120.0f + 12.0f, sp68 + 24.0f, &gMenuTexList, &D_002410E0);
    func_001BBCC8(&D_002410E0, 0x11, sp64 + 216.0f + 12.0f, sp68 + 24.0f);
}
