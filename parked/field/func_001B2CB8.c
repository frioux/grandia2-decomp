/* Score 27636: m2c draft, only repaired until it compiles. Types and control
   flow are not worked out yet. */
#include "common.h"

#define M2C_FIELD(base, type, offset) (*(type)((u8 *)(base) + (offset)))
#define M2C_UNK s32
#define M2C_ERROR(msg) 0
#ifndef NULL
#define NULL 0
#endif

M2C_UNK DrawSprite2D(f32 *, M2C_UNK, M2C_UNK, M2C_UNK); /* extern */
M2C_UNK func_001B9070(u16 *, M2C_UNK *, u16, M2C_UNK *); /* extern */
M2C_UNK func_001B9518(f32 *, s32, s32, s8);         /* extern */
M2C_UNK func_001BBBC8(M2C_UNK, M2C_UNK, M2C_UNK);   /* extern */
M2C_UNK func_001BBC70(M2C_UNK *, M2C_UNK, M2C_UNK, M2C_UNK); /* extern */
M2C_UNK func_001BBD20(M2C_UNK, M2C_UNK *, u16, M2C_UNK *, M2C_UNK, M2C_UNK); /* extern */
M2C_UNK func_001BE838(f32 *, s32 *);                /* extern */
M2C_UNK func_001BF0A0(M2C_UNK *, M2C_UNK);          /* extern */
M2C_UNK func_001BF8F8(M2C_UNK *, M2C_UNK);          /* extern */
M2C_UNK func_001BFD38(M2C_UNK *, M2C_UNK);          /* extern */
M2C_UNK func_001C9288(M2C_UNK *, s16, s16, s16);    /* extern */
extern M2C_UNK D_002372C0;
extern M2C_UNK D_002373A0;
extern M2C_UNK D_002373C0;
extern M2C_UNK D_00237E08;
extern void *D_0023848C;
extern M2C_UNK D_002397D0;
extern M2C_UNK D_002397D8;
extern u16 D_002397EC;
extern s32 D_0023A360;
extern M2C_UNK D_00240798;
extern M2C_UNK D_002410E0;
extern M2C_UNK D_246908;

void func_001B2CB8(void) {
    s32 sp162;
    s32 sp1CE;
    s32 sp160;
    s32 sp1CC;
    s32 sp15E;
    s32 sp1CA;
    s32 sp15C;
    s32 sp1C8;
    s32 sp15A;
    s32 sp1C6;
    s32 sp158;
    s32 sp1C4;
    s32 sp154;
    s32 sp1C0;
    s32 sp150;
    s32 sp1BC;
    s32 sp14C;
    s32 sp1B8;
    s32 saved_reg_s3;
    u8 sp[0x200];
    M2C_UNK sp70;
    M2C_UNK spC4;
    M2C_UNK spE0;
    f32 sp100;
    f32 sp104;
    s32 sp108;
    f32 sp10C;
    f32 sp110;
    s32 sp114;
    M2C_UNK *sp118;
    M2C_UNK *sp11C;
    f32 sp120;
    f32 sp124;
    s16 sp12A;
    M2C_UNK sp130;
    M2C_UNK sp19C;
    s32 sp210;
    s32 sp214;
    s32 sp218;
    f32 sp21C;
    s32 sp220;
    s32 sp224;
    s32 sp228;
    M2C_UNK sp230;
    s32 sp238;
    f32 sp240;
    s32 sp260;
    s32 sp264;
    s32 sp268;
    s32 sp26C;
    s32 sp270;
    s32 sp274;
    s32 sp278;
    s32 sp27C;
    s32 sp280;
    s32 sp284;
    u8 *sp288;
    M2C_UNK *sp28C;
    M2C_UNK *var_a3;
    M2C_UNK *var_t0;
    f32 var_f0;
    s16 var_v0;
    s16 var_v0_2;
    s32 temp_s2;
    s32 temp_s5;
    s32 temp_s6;
    s32 temp_s6_2;
    s32 temp_s7;
    s32 temp_v0;
    s32 temp_v1;
    s32 var_s0;
    s32 var_s0_2;
    s32 var_s1;
    s32 var_s3;
    u32 temp_a1;
    u8 *temp_fp;
    u8 *temp_s4;

    var_s3 = saved_reg_s3;
    var_t0 = &D_00240798;
    var_a3 = sp;
    if ((s32) &D_00240798 & 7) {
        do {
            M2C_FIELD(var_a3, s64 *, 0) = (s64) M2C_FIELD(var_t0, s64 *, 0);
            M2C_FIELD(var_a3, s64 *, 8) = (s64) M2C_FIELD(var_t0, s64 *, 8);
            M2C_FIELD(var_a3, s64 *, 0x10) = (s64) M2C_FIELD(var_t0, s64 *, 0x10);
            M2C_FIELD(var_a3, s64 *, 0x18) = (s64) M2C_FIELD(var_t0, s64 *, 0x18);
            var_t0 += 0x20;
            var_a3 += 0x20;
        } while (var_t0 != (&D_00240798 + 0xE0));
    } else {
        do {
            M2C_FIELD(var_a3, s64 *, 0) = (s64) M2C_FIELD(var_t0, s64 *, 0);
            M2C_FIELD(var_a3, s64 *, 8) = (s64) M2C_FIELD(var_t0, s64 *, 8);
            M2C_FIELD(var_a3, s64 *, 0x10) = (s64) M2C_FIELD(var_t0, s64 *, 0x10);
            M2C_FIELD(var_a3, s64 *, 0x18) = (s64) M2C_FIELD(var_t0, s64 *, 0x18);
            var_t0 += 0x20;
            var_a3 += 0x20;
        } while (var_t0 != (&D_00240798 + 0xE0));
    }
    temp_s2 = M2C_FIELD(&D_002372C0, s32 *, 0x78);
    temp_s7 = M2C_FIELD(&D_002372C0, s32 *, 0x84);
    sp260 = M2C_FIELD(&D_002372C0, s32 *, 0x7C);
    sp284 = 0;
    temp_v1 = temp_s2 * 4;
    temp_s6 = M2C_FIELD(&D_002372C0, s32 *, 0x80);
    M2C_FIELD(var_a3, s64 *, 0) = (s64) M2C_FIELD(var_t0, s64 *, 0);
    M2C_FIELD(var_a3, s64 *, 8) = (s64) M2C_FIELD(var_t0, s64 *, 8);
    M2C_FIELD(var_a3, s64 *, 0x10) = (s64) M2C_FIELD(var_t0, s64 *, 0x10);
    M2C_FIELD(var_a3, s32 *, 0x18) = (s32) M2C_FIELD(var_t0, s32 *, 0x18);
    sp280 = 0;
    sp27C = 0;
    temp_s5 = *(temp_v1 + &D_002373C0);
    temp_fp = D_0023A360 + (*(temp_v1 + &D_002373A0) * 0x6C);
    temp_s4 = D_0023848C;
    sp278 = 0;
    sp274 = 0;
    sp270 = 0;
    sp26C = 0;
    sp268 = 0;
    sp264 = 0;
    switch (D_002397EC) {                           /* switch 1; irregular */
    case 0x5000:                                    /* switch 1 */
        func_001B9070(&D_002397EC, &D_002373C0, D_002397EC, var_a3);
        func_001BF0A0(sp, 0);
        return;
    case 0x5100:                                    /* switch 1 */
    case 0x5200:                                    /* switch 1 */
        sp110 = 1.0f;
        sp118 = &D_002397D0;
        sp11C = &D_00237E08;
        sp114 = 0;
        sp10C = 1.0f;
        sp108 = 0;
        func_001BBD20(5, &D_00237E08, D_002397EC, var_a3, 0x42000000, 0x42200000);
        func_001BBC70(&D_00237E08, 1, 0x428C0000, 0x42300000);
        sp12A = 0;
        sp120 = M2C_FIELD(temp_s4, f32 *, 0x34);
        sp124 = M2C_FIELD(temp_s4, f32 *, 0x38);
        func_001B9518(&sp120, temp_s5, temp_s2, M2C_FIELD(temp_fp, s8 *, 0x12));
        sp118 = &D_002397D0;
        sp11C = &D_002410E0;
        if (D_002397EC == 0x5200) {
            (*(M2C_UNK (**)(M2C_UNK *, void *, M2C_UNK))0x1019A0)(&sp130, temp_fp, 0x6C);
            (*(M2C_UNK (**)(M2C_UNK *, void *, M2C_UNK))0x1019A0)(&sp19C, temp_fp, 0x6C);
            func_001C9288(&sp130, 0, 0, 0);
            func_001C9288(&sp19C, (s16) sp260, *((temp_s6 * 4) + &D_246908), (s16) temp_s7);
            sp264 = sp1B8 - sp14C;
            sp268 = sp1BC - sp150;
            sp26C = sp1C0 - sp154;
            sp270 = sp1C4 - sp158;
            sp274 = sp1C6 - sp15A;
            sp278 = sp1C8 - sp15C;
            sp27C = sp1CA - sp15E;
            sp280 = sp1CC - sp160;
            sp284 = sp1CE - sp162;
        } else {
            (*(s32 (**)())0x1019A0)(&sp19C, temp_fp, 0x6C);
            func_001C9288(&sp19C, 0, 0, 0);
        }
        sp218 = 1;
        sp118 = &D_002397D8;
        sp21C = -16.0f;
        var_s0 = 0;
        sp224 = 0;
        sp28C = &sp230;
        sp11C = &D_00237E08;
        sp288 = temp_s4 + 0x50;
        do {
            M2C_FIELD(&D_00237E08, s16 *, 0x9C) = (s16) (var_s0 + 0x12);
            sp100 = M2C_FIELD(temp_s4, f32 *, 0x34) + 96.0f + 12.0f;
            sp104 = M2C_FIELD(temp_s4, f32 *, 0x38) + ((f32) var_s0 * 24.0f) + 12.0f;
            DrawSprite2D(&sp100, 7, 0x22, 0xC1800000);
            switch (var_s0) {                       /* switch 2; irregular */
            case 0:                                 /* switch 2 */
                var_f0 = sp100 + 96.0f;
                var_s3 = sp264;
                sp214 = 4;
                sp210 = (s32) sp1B8;
block_27:
                sp100 = var_f0;
                break;
            case 1:                                 /* switch 2 */
                var_v0 = sp1BC;
                var_f0 = sp100 + 108.0f;
                var_s3 = sp268;
block_26:
                sp214 = 3;
                sp210 = (s32) var_v0;
                goto block_27;
            case 2:                                 /* switch 2 */
                var_v0 = sp1C0;
                var_f0 = sp100 + 108.0f;
                var_s3 = sp26C;
                goto block_26;
            }
            sp220 = 0;
            sp228 = 0;
            if (var_s3 > 0) {
                sp228 = 1;
                sp220 = 3;
            } else if (var_s3 < 0) {
                sp228 = 2;
                sp220 = 2;
            }
            func_001BE838(&sp100, &sp210);
            var_s0 += 1;
        } while (var_s0 < 3);
        sp118 = &D_002397D8;
        M2C_FIELD(&D_00237E08, u16 *, 0x38) = 0xCU;
        var_s0_2 = 0;
        sp11C = &D_00237E08;
        do {
            var_s1 = 0;
            temp_s6_2 = var_s0_2 + 1;
loop_36:
            sp100 = M2C_FIELD(temp_s4, f32 *, 0x34) + ((f32) var_s0_2 * 144.0f) + 12.0f;
            sp104 = (M2C_FIELD(temp_s4, f32 *, 0x38) + 120.0f + ((f32) var_s1 * 24.0f)) - 4.0f;
            DrawSprite2D(&sp100, 2, 0x22, 0xC1800000);
            temp_a1 = var_s1 + (var_s0_2 * 3);
            M2C_FIELD(&D_00237E08, u16 *, 0x38) = (u16) (M2C_FIELD(&D_00237E08, u16 *, 0x38) + 1);
            sp100 += 60.0f;
            switch (temp_a1) {                      /* switch 3 */
            case 0:                                 /* switch 3 */
                var_v0_2 = sp1C4;
                var_s3 = sp270;
block_44:
                sp210 = (s32) var_v0_2;
                break;
            case 1:                                 /* switch 3 */
                var_v0_2 = sp1C8;
                var_s3 = sp278;
                goto block_44;
            case 2:                                 /* switch 3 */
                var_v0_2 = sp1CC;
                var_s3 = sp280;
                goto block_44;
            case 3:                                 /* switch 3 */
                var_v0_2 = sp1C6;
                var_s3 = sp274;
                goto block_44;
            case 4:                                 /* switch 3 */
                var_v0_2 = sp1CA;
                var_s3 = sp27C;
                goto block_44;
            case 5:                                 /* switch 3 */
                var_v0_2 = sp1CE;
                var_s3 = sp284;
                goto block_44;
            }
            sp220 = 0;
            sp228 = 0;
            if (var_s3 > 0) {
                sp228 = 1;
                sp220 = 3;
            } else if (var_s3 < 0) {
                sp220 = 2;
                sp228 = 2;
            }
            func_001BE838(&sp100, &sp210);
            var_s1 += 1;
            temp_v0 = temp_s6_2 < 2;
            if (var_s1 < 3) {
                goto loop_36;
            }
            var_s0_2 = temp_s6_2;
        } while (temp_v0 != 0);
        if (D_002397EC == 0x5100) {
            (*(s32 (**)())0x1019A0)(sp28C, temp_s4 + 0x28, 0x28);
            sp238 = 0;
            sp240 += 112.0f;
            func_001BFD38(sp28C, 0);
        } else {
            func_001BF0A0(&sp70, 0);
            func_001BF8F8(&spC4, 0);
            func_001BF8F8(&spE0, 0);
        }
        (*(s32 (**)())0x1019A0)(sp28C, sp288, 0x28);
        sp238 = 0;
        sp240 += 40.0f;
        func_001BFD38(sp28C, 0);
        if (D_002397EC == 0x5100) {
            if (M2C_FIELD((temp_fp + sp260), s8 *, 0x4D) != 0) {
                func_001BBBC8(0x10, 0x42200000, 0x43CC0000);
            }
        } else {
            func_001BBBC8(0x10, 0x42200000, 0x43CC0000);
        }
        break;
    }
}
