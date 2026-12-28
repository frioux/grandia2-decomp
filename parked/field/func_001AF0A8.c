/* Score 18452: m2c draft, only repaired until it compiles. Types and control
   flow are not worked out yet. */
#include "common.h"

#define M2C_FIELD(base, type, offset) (*(type)((u8 *)(base) + (offset)))
#define M2C_UNK s32
#define M2C_ERROR(msg) 0
#ifndef NULL
#define NULL 0
#endif

M2C_UNK DrawSprite2D(f32 *, M2C_UNK, M2C_UNK, M2C_UNK); /* extern */
M2C_UNK func_001B9070(s32 *, M2C_UNK *, u16, M2C_UNK); /* extern */
M2C_UNK func_001B9518(f32 *, s32, s32, s8);         /* extern */
M2C_UNK func_001B9E58(M2C_UNK *, f32, f32);         /* extern */
M2C_UNK func_001BBC70(M2C_UNK *, M2C_UNK, f32, f32); /* extern */
M2C_UNK func_001BBD20(M2C_UNK, M2C_UNK *, u16, M2C_UNK, M2C_UNK, M2C_UNK); /* extern */
M2C_UNK func_001BE7E0(s16, f32 *, M2C_UNK, M2C_UNK, M2C_UNK); /* extern */
M2C_UNK func_001BE838(f32 *, s32 *);                /* extern */
M2C_UNK func_001BF0A0(void *, M2C_UNK);             /* extern */
M2C_UNK func_001BFD38(M2C_UNK *, M2C_UNK);          /* extern */
M2C_UNK func_001C8998(M2C_UNK *, s8, s16, M2C_UNK); /* extern */
M2C_UNK func_001C9288(M2C_UNK *, M2C_UNK, M2C_UNK, M2C_UNK); /* extern */
extern M2C_UNK D_002372C0;
extern s32 D_00237398;
extern M2C_UNK D_002373A0;
extern M2C_UNK D_002373C0;
extern M2C_UNK D_00237BE8;
extern void *D_0023848C;
extern M2C_UNK D_002397D0;
extern M2C_UNK D_002397D8;
extern u16 D_002397EC;
extern s32 D_0023A360;
extern M2C_UNK D_00240300;
extern M2C_UNK D_002410E0;

void func_001AF0A8(void) {
    s32 sp48;
    s32 sp1F2;
    s32 sp1F4;
    s32 sp1F0;
    s32 sp1F6;
    s32 sp188;
    s32 sp18A;
    s32 sp184;
    s32 sp186;
    s32 saved_reg_s4;
    u8 sp[0x200];
    f32 sp120;
    f32 sp124;
    s32 sp128;
    f32 sp12C;
    f32 sp130;
    s32 sp134;
    M2C_UNK *sp138;
    M2C_UNK *sp13C;
    f32 sp140;
    f32 sp144;
    s16 sp14A;
    M2C_UNK sp150;
    M2C_UNK sp1BC;
    s32 sp230;
    s32 sp234;
    s32 sp238;
    f32 sp23C;
    s32 sp240;
    s32 sp244;
    s32 sp248;
    M2C_UNK sp250;
    s32 sp258;
    f32 sp260;
    M2C_UNK *sp280;
    u8 *sp284;
    u8 *sp288;
    M2C_UNK *var_t1;
    f32 temp_f1;
    f32 temp_f20;
    s16 var_a0;
    s16 var_v0;
    s16 var_v1;
    s32 *temp_a0;
    s32 temp_s0;
    s32 temp_s2;
    s32 temp_s6;
    s32 temp_s7;
    s32 temp_v1;
    s32 var_s1;
    s32 var_s4;
    u8 *temp_s1;
    u8 *temp_s3;
    u8 *var_t0;

    var_s4 = saved_reg_s4;
    var_t1 = &D_00240300;
    var_t0 = sp;
    if ((s32) &D_00240300 & 7) {
        do {
            M2C_FIELD(var_t0, s64 *, 0) = (s64) M2C_FIELD(var_t1, s64 *, 0);
            M2C_FIELD(var_t0, s64 *, 8) = (s64) M2C_FIELD(var_t1, s64 *, 8);
            M2C_FIELD(var_t0, s64 *, 0x10) = (s64) M2C_FIELD(var_t1, s64 *, 0x10);
            M2C_FIELD(var_t0, s64 *, 0x18) = (s64) M2C_FIELD(var_t1, s64 *, 0x18);
            var_t1 += 0x20;
            var_t0 += 0x20;
        } while (var_t1 != (&D_00240300 + 0x100));
    } else {
        do {
            M2C_FIELD(var_t0, s64 *, 0) = (s64) M2C_FIELD(var_t1, s64 *, 0);
            M2C_FIELD(var_t0, s64 *, 8) = (s64) M2C_FIELD(var_t1, s64 *, 8);
            M2C_FIELD(var_t0, s64 *, 0x10) = (s64) M2C_FIELD(var_t1, s64 *, 0x10);
            M2C_FIELD(var_t0, s64 *, 0x18) = (s64) M2C_FIELD(var_t1, s64 *, 0x18);
            var_t1 += 0x20;
            var_t0 += 0x20;
        } while (var_t1 != (&D_00240300 + 0x100));
    }
    temp_s2 = M2C_FIELD(&D_002372C0, s32 *, 0x30);
    temp_s7 = M2C_FIELD(&D_002372C0, s32 *, 0x38);
    temp_s6 = M2C_FIELD(&D_002372C0, s32 *, 0x34);
    temp_v1 = temp_s2 * 4;
    M2C_FIELD(var_t0, s64 *, 0) = (s64) M2C_FIELD(var_t1, s64 *, 0);
    M2C_FIELD(var_t0, s64 *, 8) = (s64) M2C_FIELD(var_t1, s64 *, 8);
    temp_a0 = temp_v1 + &D_002373A0;
    M2C_FIELD(var_t0, s64 *, 0x10) = (s64) M2C_FIELD(var_t1, s64 *, 0x10);
    temp_s3 = D_0023848C;
    temp_s0 = *(temp_v1 + &D_002373C0);
    temp_s1 = D_0023A360 + (*temp_a0 * 0x6C);
    switch (D_002397EC) {                           /* switch 1; irregular */
    case 0x2000:                                    /* switch 1 */
        func_001B9070(temp_a0, &D_002373C0, D_002397EC, 0x2100);
        func_001BF0A0(sp, 0);
        return;
    case 0x2100:                                    /* switch 1 */
    case 0x2200:                                    /* switch 1 */
        sp138 = &D_002397D0;
        sp130 = 1.0f;
        sp13C = &D_00237BE8;
        sp134 = 0;
        sp12C = 1.0f;
        sp128 = 0;
        func_001BBD20(2, &D_002373C0, D_002397EC, 0x2100, 0x42000000, 0x42200000);
        func_001BBC70(&D_00237BE8, 1, 70.0f, 44.0f);
        sp14A = 0;
        sp140 = M2C_FIELD(temp_s3, f32 *, 0x34);
        sp144 = M2C_FIELD(temp_s3, f32 *, 0x38);
        func_001B9518(&sp140, temp_s0, temp_s2, M2C_FIELD(temp_s1, s8 *, 0x12));
        sp280 = &sp150;
        (*(M2C_UNK (**)(M2C_UNK *, void *, M2C_UNK))0x1019A0)(sp280, temp_s1, 0x6C);
        func_001C9288(sp280, 0, 0, 0);
        func_001C8998(sp280, -1, 0, 3);
        if (D_002397EC == 0x2200) {
            (*(s32 (**)())0x1019A0)(&sp1BC, temp_s1, 0x6C);
            func_001C9288(&sp1BC, 0, 0, 0);
            func_001C8998(&sp1BC, (s8) temp_s6, *(s32 *)((((temp_s6 << 8) + temp_s7) * 4) + D_00237398), 0);
        }
        M2C_FIELD(&D_00237BE8, u16 *, 0x38) = 1U;
        var_s1 = 0;
        sp288 = temp_s3 + 0x28;
        sp284 = temp_s3 + 0xA0;
        do {
            temp_f20 = (f32) (var_s1 * 0x18);
            func_001BBC70(&D_00237BE8, 2, M2C_FIELD(temp_s3, f32 *, 0x34) + 120.0f, M2C_FIELD(temp_s3, f32 *, 0x38) + temp_f20);
            temp_f1 = M2C_FIELD(temp_s3, f32 *, 0x34) + 120.0f;
            sp138 = &D_002397D0;
            sp120 = temp_f1;
            sp13C = &D_002410E0;
            M2C_FIELD(&D_00237BE8, u16 *, 0x38) = (u16) (M2C_FIELD(&D_00237BE8, u16 *, 0x38) + 1);
            sp120 = temp_f1 + 60.0f;
            sp124 = M2C_FIELD(temp_s3, f32 *, 0x38) + temp_f20;
            switch (var_s1) {                       /* switch 2; irregular */
            case 0:                                 /* switch 2 */
                var_a0 = sp184;
block_26:
                func_001BE7E0(var_a0, &sp120, 1, 3, 0xC1800000);
                break;
            case 1:                                 /* switch 2 */
                var_a0 = sp186;
                goto block_26;
            case 2:                                 /* switch 2 */
                var_a0 = sp188;
                goto block_26;
            case 3:                                 /* switch 2 */
                func_001BE7E0(sp18A, &sp120, 1, 3, 0xC1800000);
                break;
            }
            if (D_002397EC == 0x2200) {
                if (var_s1 != 1) {
                    if (var_s1 < 2) {
                        var_v0 = sp1F0;
                        if (var_s1 != 0) {

                        } else {
                            var_v1 = sp184;
                            goto block_41;
                        }
                    } else if (var_s1 != 2) {
                        var_v0 = sp1F6;
                        if (var_s1 != 3) {

                        } else {
                            var_v1 = sp18A;
                            goto block_41;
                        }
                    } else {
                        var_v0 = sp1F4;
                        var_v1 = sp188;
                        goto block_41;
                    }
                } else {
                    var_v0 = sp1F2;
                    var_v1 = sp186;
block_41:
                    sp230 = (s32) var_v0;
                    var_s4 = var_v0 - var_v1;
                }
                sp238 = 1;
                sp244 = 0;
                sp23C = -16.0f;
                sp234 = 3;
                if (var_s4 != 0) {
                    sp138 = &D_002397D8;
                    sp13C = &D_00237BE8;
                    DrawSprite2D(&sp120, 7, 0x22, 0xC1800000);
                    sp240 = 0;
                    sp248 = 0;
                    sp120 = sp120 + 12.0f + 12.0f;
                    if (var_s4 > 0) {
                        sp240 = 3;
                    } else if (var_s4 < 0) {
                        sp240 = 2;
                    }
                    func_001BE838(&sp120, &sp230);
                }
            }
            var_s1 += 1;
        } while (var_s1 < 4);
        if (D_002397EC == 0x2200) {
            func_001B9E58(&sp1BC, M2C_FIELD(temp_s3, f32 *, 0x34), (sp48 + 120.0f) - 4.0f);
        } else {
            func_001B9E58(sp280, M2C_FIELD(temp_s3, f32 *, 0x34), (sp48 + 120.0f) - 4.0f);
        }
        if (D_002397EC == 0x2100) {
            (*(s32 (**)())0x1019A0)(&sp250, temp_s3 + 0x50, 0x28);
            sp258 = 0;
            sp260 += 40.0f;
            func_001BFD38(&sp250, 0);
        }
        (*(s32 (**)())0x1019A0)(&sp250, sp288, 0x28);
        sp258 = 0;
        sp260 += 112.0f;
        func_001BFD38(&sp250, 0);
        (*(s32 (**)())0x1019A0)(&sp250, sp284, 0x28);
        sp258 = 0;
        sp260 += 40.0f;
        func_001BFD38(&sp250, 0);
        break;
    }
}
