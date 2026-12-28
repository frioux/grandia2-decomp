/* Score 15893: m2c draft, only repaired until it compiles. Types and control
   flow are not worked out yet. */
#include "common.h"

#define M2C_FIELD(base, type, offset) (*(type)((u8 *)(base) + (offset)))
#define M2C_UNK s32
#define M2C_BITWISE(type, x) ((type)(x))
#define M2C_ERROR(msg) 0
#ifndef NULL
#define NULL 0
#endif

M2C_UNK D_002397D0(void *, M2C_UNK, M2C_UNK, M2C_UNK *, f32, f32); /* extern */
s32 ScriptVarRead();
s32 dpdiv(s32, s64);                                /* extern */
s32 dpmul(s32, s64);                                /* extern */
f32 dptofp(s32);                                    /* extern */
u8 func_001C6CE8(M2C_UNK *, void *, M2C_UNK);       /* extern */
s32 litodp(s32);                                    /* extern */
extern M2C_UNK D_00238490;
extern s32 D_00238610;
extern f32 D_00238614;
extern f32 D_00238618;
extern f32 D_0023861C;
extern f32 D_00238620;
extern u8 D_00238624;
extern M2C_UNK D_00238630;
extern M2C_UNK D_002428B0;
extern s64 D_002428D8;
extern s64 D_002428E0;
extern u16 gFieldMap;

void func_001C6300(void) {
    u8 sp[0x200];
    s32 unksp22;
    s32 unksp44;
    s64 sp20;
    s64 sp28;
    s64 sp30;
    s64 sp38;
    s64 sp40;
    f32 sp50;
    f32 sp54;
    f32 sp58;
    f32 sp5C;
    f32 sp60;
    s32 sp64;
    f32 sp68;
    f32 sp6C;
    f32 sp70;
    f32 sp74;
    f32 sp78;
    s32 sp7C;
    f32 sp80;
    f32 sp84;
    f32 sp88;
    f32 sp8C;
    f32 sp90;
    s32 sp94;
    f32 sp98;
    f32 sp9C;
    f32 spA0;
    f32 spA4;
    f32 spA8;
    s32 spAC;
    f32 spB0;
    f32 spB4;
    f32 spB8;
    f32 spBC;
    M2C_UNK (*temp_a3)(void *, M2C_UNK, M2C_UNK, M2C_UNK, f32, f32);
    f32 temp_f0;
    f32 temp_f3;
    f32 temp_f4;
    s16 var_s2;
    s32 *var_s5;
    s32 var_s2_2;
    s64 temp_s3;
    s64 temp_s4;
    u8 temp_v0;
    u8 *var_s0;
    u8 *var_s1;

    sp20 = M2C_FIELD(&D_002428B0, s64 *, 0);
    sp28 = M2C_FIELD(&D_002428B0, s64 *, 8);
    sp30 = M2C_FIELD(&D_002428B0, s64 *, 0x10);
    sp38 = M2C_FIELD(&D_002428B0, s64 *, 0x18);
    sp40 = M2C_FIELD(&D_002428B0, s64 *, 0x20);
    (*(M2C_UNK (**)(M2C_UNK, s64, s64, M2C_UNK *))0x100A68)(0, M2C_FIELD(&D_002428B0, s64 *, 0x20), M2C_FIELD(&D_002428B0, s64 *, 0x10), &D_002428B0);
    (*(M2C_UNK (**)(M2C_UNK, M2C_UNK))0x100588)(0, 8);
    (*(M2C_UNK (**)(M2C_UNK, M2C_UNK))0x100588)(1, 6);
    (*(M2C_UNK (**)(M2C_UNK))0x10081C)(0xFFC0C000);
    (*(M2C_UNK (**)(M2C_UNK))0x10081C)(0xFFC0C0C0);
    temp_f3 = (f32) (s16) sp20;
    sp64 = 0xFFFFFFFF;
    temp_f4 = (f32) unksp22;
    spAC = 0xFFFFFFFF;
    sp94 = 0xFFFFFFFF;
    sp7C = 0xFFFFFFFF;
    sp80 = temp_f3;
    sp6C = temp_f4;
    sp58 = 0.03125f;
    sp60 = 0.0f;
    sp78 = 1.0f;
    sp68 = 0.0f;
    sp50 = 0.0f;
    sp98 = temp_f3;
    sp84 = 0.0f;
    sp54 = 0.0f;
    sp9C = temp_f4;
    spA0 = 0.03125f;
    sp88 = 0.03125f;
    sp70 = 0.03125f;
    sp74 = 0.0f;
    sp5C = 0.0f;
    spA4 = 1.0f;
    sp8C = 1.0f;
    sp90 = 0.0f;
    spA8 = 1.0f;
    (*(M2C_UNK (**)(f32 *, M2C_UNK, s32, M2C_UNK))0x10061C)(&sp50, 4, gFieldMap | 0x40000, 0);
    var_s5 = *(s32 **)0x246C18;
    temp_v0 = func_001C6CE8(&D_00238630, &D_00238630 + 0x80, 0x10);
    if (temp_v0 == 1) {
        if (D_00238624 == 0) {
            D_00238624 = temp_v0;
            M2C_FIELD(&D_00238630, f32 *, 0x88) = (f32) M2C_FIELD(&D_00238630, f32 *, 0);
            M2C_FIELD(&D_00238630, f32 *, 0x8C) = (f32) M2C_FIELD(&D_00238630, f32 *, 4);
        }
        temp_s3 = D_002428D8;
        temp_s4 = D_002428E0;
        M2C_FIELD(&D_00238630, f32 *, 0x80) = (*(f32 (**)(f32))0x100930)(M2C_FIELD(&D_00238630, f32 *, 0x88) + ((*(f32 (**)(f32))0x101978)(dptofp(dpmul(dpdiv(dpmul(litodp(D_00238610), temp_s3), temp_s4), 0x8020 << 0x2F))) * 6.0f));
        M2C_FIELD(&D_00238630, f32 *, 0x84) = (*(f32 (**)(f32))0x100930)(M2C_FIELD(&D_00238630, f32 *, 0x8C) + (2.0f * (*(f32 (**)(f32))0x101978)(dptofp(dpmul(dpdiv(dpmul(litodp(D_00238610), temp_s3), temp_s4), 0x8040 << 0x2F)))));
        D_00238610 += 1;
    }
    var_s2 = 0;
    if (*(s32 *)0x246C24 > 0) {
        do {
            if (*(s32 *)0x246C2C != *var_s5) {
                unksp44 = var_s2;
            } else {
                unksp44 = var_s2 + 8;
            }
            var_s2 += 1;
            temp_a3 = *(M2C_UNK (**)(void *, M2C_UNK, M2C_UNK, M2C_UNK, f32, f32))0x100614;
            temp_f0 = M2C_FIELD((&D_00238490 + ((*var_s5 * 8) + ((ScriptVarRead(1, 0x102, *((*var_s5 * 8) + ((ScriptVarRead(1, 0x102) & 0xF) << 6) + &D_00238490) - *(f32 *)0x246C38) & 0xF) << 6))), f32 *, 4);
            var_s5 += 4;
            temp_a3(sp, 1, 0x20, temp_a3, -16.0f, temp_f0 - *(f32 *)0x240004);
        } while (var_s2 < *(s32 *)0x246C24);
    }
    (*(M2C_UNK (**)(M2C_UNK))0x100594)(4);
    (*(M2C_UNK (**)(M2C_UNK, M2C_UNK))0x10097C)(0xFFFFFFFF, 0x100000);
    if (*(s32 *)0x246C48 == 1) {
        D_00238620 = 1.0f;
        D_00238618 = 1.0f;
        D_00238614 -= 0.06f;
        D_0023861C = 1.0f;
    }
    spB0 = D_00238614;
    spB4 = D_00238618;
    spB8 = D_0023861C;
    spBC = D_00238620;
    (*(M2C_UNK (**)(f32 *, f32 *, M2C_UNK *, f32 *))0x100980)(&spB0, &D_00238620, &D_00238630, &D_00238618);
    if (*(s32 *)(s32)0x246C48 == 1) {
        (*(s32 (**)())0x100614)(sp, 7, 0x22, (M2C_UNK (*)(void *, M2C_UNK, M2C_UNK, M2C_UNK, f32, f32)) D_002397D0, -15.0f);
        (*(s32 (**)())0x100594)(0);
        return;
    }
    var_s0 = &D_00238630 + 0x7C;
    (*(s32 (**)())0x100614)(sp, 7, 0x20, (M2C_UNK (*)(void *, M2C_UNK, M2C_UNK, M2C_UNK, f32, f32)) D_002397D0, -15.0f);
    var_s2_2 = 1;
    var_s1 = &D_00238630 + 8;
    do {
        M2C_FIELD(var_s0, f32 *, -4) = (f32) M2C_FIELD(var_s0, f32 *, -0xC);
        M2C_FIELD(var_s0, f32 *, 0) = (f32) M2C_FIELD(var_s0, f32 *, -8);
        if (var_s2_2 != 4) {
            if (var_s2_2 < 5) {
                if (var_s2_2 != 2) {

                } else {
                    goto block_23;
                }
            } else if (var_s2_2 == 6) {
                goto block_23;
            }
        } else {
block_23:
            spB0 -= 0.15f;
            (*(s32 (**)())0x100614)(sp, 7, 0x22, M2C_BITWISE(s32, (-15.0f - ((f32) var_s2_2 * 0.1f))), M2C_FIELD(var_s1, f32 *, 0), M2C_FIELD(var_s1, f32 *, 4));
        }
        var_s2_2 += 1;
        var_s1 += 8;
        var_s0 -= 8;
    } while (var_s2_2 < 0x10);
    (*(s32 (**)())0x100594)(0);
}
