/* Score 17144: m2c draft, only repaired until it compiles. Types and control
   flow are not worked out yet. */
#include "common.h"

#define M2C_FIELD(base, type, offset) (*(type)((u8 *)(base) + (offset)))
#define M2C_UNK s32
#define M2C_ERROR(msg) 0
#ifndef NULL
#define NULL 0
#endif

s32 FieldHeapAlloc();
M2C_UNK FieldHeapFree(s32);                         /* extern */
s32 FieldReadData(s32);                             /* extern */
M2C_UNK FieldReadFree(s32);                         /* extern */
s32 FieldReadSectors(s32, s8 *);                    /* extern */
s32 FieldReadStart(M2C_UNK, M2C_UNK, s32 *(*)(s32, f32 *, M2C_UNK, M2C_UNK)); /* extern */
s32 FieldReadState(s32);                            /* extern */
s32 MsgTextCopy(s32, s32 *, M2C_UNK);               /* extern */
s32 ScriptVarRead(M2C_UNK, M2C_UNK);                /* extern */
s32 func_0019FE38();
M2C_UNK func_001A2048(M2C_UNK *);                   /* extern */
M2C_UNK func_001A3E50(M2C_UNK, s8 *);               /* extern */
extern s8 D_00236DF9;
extern s32 D_00236E58;
extern s32 D_00236E78;
extern s32 D_00236E84;
extern s8 D_00237290;
extern M2C_UNK D_00238490;
extern s32 D_00238610;
extern f32 D_00238614;
extern f32 D_00238618;
extern f32 D_0023861C;
extern f32 D_00238620;
extern s8 D_00238625;
extern s32 *D_00238628;
extern M2C_UNK D_00238630;
extern M2C_UNK D_002397D8;
extern M2C_UNK D_00239B70;
extern s32 D_0023A354;
extern M2C_UNK D_246C38;
extern M2C_UNK D_246C50;
extern M2C_UNK D_246C60;

s32 func_001C58C0(void) {
    s32 sp40;
    M2C_UNK *sp90;
    s32 sp94;
    s32 sp98;
    s32 sp9C;
    s32 spA0;
    s32 spA4;
    s32 spA8;
    s32 *spAC;
    s32 spF0;
    M2C_UNK *var_s2;
    f32 temp_f0;
    f32 temp_f0_2;
    f32 temp_f1;
    s32 *temp_s2;
    s32 *var_a0;
    s32 *var_s2_2;
    s32 *var_s3;
    s32 *var_s3_2;
    s32 temp_a0;
    s32 temp_a0_2;
    s32 temp_a1;
    s32 temp_a1_2;
    s32 temp_a2;
    s32 temp_s1;
    s32 temp_s3;
    s32 temp_v0;
    s32 temp_v1;
    s32 var_a1;
    s32 var_s0;
    s32 var_s0_2;
    s32 var_s0_3;
    s32 var_s0_4;
    s32 var_s1;
    s32 var_s4;
    s32 var_v0;
    s32 var_v0_2;
    u8 *var_v0_3;

    spF0 = 0;
    switch (D_00238625) {
    case 0:
        (*(M2C_UNK (**)(s32))0x1003A4)(D_0023A354);
        D_00238614 = 0.5f;
        D_0023861C = 0.0f;
        D_00238620 = 1.0f;
        *(f32 *)0x240004 = 0.0f;
        *(s32 *)0x246C48 = 0;
        *(s32 *)0x246C30 = 1;
        *(f32 *)0x246C38 = 0.0f;
        D_00238618 = 0.0f;
        *(s32 **)0x246C18 = FieldHeapAlloc(0x40, &D_00238620, 0x240000, 0x240000);
        *(s32 **)0x246C1C = FieldHeapAlloc(0x40);
        *(s32 **)0x246C20 = FieldHeapAlloc(0x40);
        (*(M2C_UNK (**)())0x10199C)(*(s32 **)0x246C18, 0, 0x40);
        (*(M2C_UNK (**)())0x10199C)(*(s32 **)0x246C1C, 0, 0x40);
        (*(M2C_UNK (**)())0x10199C)(*(s32 **)0x246C20, 0, 0x40);
        *(s32 *)0x246C28 = 0;
        *(s32 *)0x246C24 = 0;
        *(s32 *)0x246C2C = ScriptVarRead(1, 0x104);
        D_00237290 = 1;
        D_00238625 = (u8) D_00238625 + 1;
        break;
    case 1:
        *(s32 *)0x246C50 = FieldReadStart(0xA3, 0, FieldHeapAlloc);
        D_00238625 = (u8) D_00238625 + 1;
    default:
        break;
    case 2:
        temp_s3 = *(((D_00238625 - 2) * 4) + &D_246C50);
        if (FieldReadState(temp_s3) == 2) {
            temp_s1 = FieldReadSectors(temp_s3, &D_00238625) << 0xB;
            temp_s2 = FieldHeapAlloc(temp_s1);
            temp_v0 = FieldReadData(temp_s3);
            (*(M2C_UNK (**)(s32 *, s32, s32))0x1007B4)(temp_s2, temp_v0, temp_s1 >> 5);
            FieldHeapFree(temp_v0);
            D_00238628 = temp_s2;
            FieldReadFree(temp_s3);
            D_00238625 = (u8) D_00238625 + 1;
        }
        break;
    case 3:
        D_00238625 = (u8) D_00238625 + 1;
        break;
    case 4:
        D_00238625 = (u8) D_00238625 + 1;
        break;
    case 5:
        var_s0 = 0;
        var_s2 = &D_00239B70;
        var_s1 = 0;
        do {
            (*(M2C_UNK (**)(s32, s32, M2C_UNK, M2C_UNK))0x100A18)(D_00236E84 + var_s1, D_00236E78, 0x8902, 0x200);
            (*(M2C_UNK (**)(M2C_UNK *, s32, s32, M2C_UNK))0x100A20)(var_s2, D_00236E84 + var_s1, var_s0 + 0x8A100000, 0x40800000);
            var_s0 += 1;
            var_s2 += 0xC;
            var_s1 += 0x2C;
        } while (var_s0 < 0x10);
        M2C_FIELD(&D_002397D8, M2C_UNK **, 0) = &D_00239B70;
        M2C_FIELD(&D_002397D8, s32 *, 4) = 0x10;
        func_001A2048(&D_002397D8);
        D_00238625 = (u8) D_00238625 + 1;
        break;
    case 6:
        var_s3 = *(s32 *)(s32)0x246C18;
        var_s2_2 = *(s32 *)(s32)0x246C1C;
        var_s0_2 = 0;
        var_s4 = 1;
        do {
            temp_a0 = (s32) ((var_s0_2 > -1) ? var_s0_2 : (var_s0_2 + 3)) >> 2;
            if (((s32) *(s32 *)((s32)D_00236E58 + temp_a0) >> (7 - ((var_s0_2 * 2) & 7))) & 1) {
                *var_s3 = var_s0_2;
                var_s3 += 4;
                if (((s32) *(s32 *)((s32)D_00236E58 + temp_a0) >> (7 - (var_s4 & 7))) & 1) {
                    *var_s2_2 = 1;
                    D_00236DF9 = 0xF;
                } else {
                    *var_s2_2 = 0;
                    D_00236DF9 = 0xE;
                }
                var_s2_2 += 4;
                (*(s32 (**)())0x10199C)(&sp40, 0, 0x40, 7);
                temp_a1 = MsgTextCopy((var_s0_2 - 0x1FFF) & 0xFFFF, &sp40, 1);
                temp_a0_2 = temp_a1 * 0x18;
                sp94 = *(s32 *)(s32)0x246C24;
                *(s32 *)((*(s32 *)(s32)0x246C28 * 4) + &D_246C60) = temp_a1;
                sp98 = temp_a0_2;
                spA8 = 0x200;
                sp90 = &D_002397D8;
                sp9C = 0x18;
                spA0 = 0;
                spA4 = 0;
                spAC = &sp40;
                func_0019FE38(&sp90, temp_a1, 0x200, &D_246C60);
                *(s32 *)(s32)0x246C24 = (s32) (*(s32 *)(s32)0x246C24 + 1);
                *(s32 *)(s32)0x246C28 = (s32) (*(s32 *)(s32)0x246C28 + 1);
            }
            var_s0_2 += 1;
            var_s4 += 2;
        } while (var_s0_2 < 8);
        var_s0_3 = 0;
        var_v0_2 = -1 < 0;
        do {
            if (((s32) *(s32 *)((s32)D_00236E58 + ((s32) ((var_v0_2 != 0) ? var_s0_3 : (var_s0_3 + 3)) >> 2)) >> (7 - ((var_s0_3 * 2) & 7))) & 1) {
                D_00236DF9 = 0x3F;
                (*(s32 (**)())0x10199C)(&sp40, 0, 0x40);
                temp_a1_2 = MsgTextCopy((var_s0_3 - 0x1FFF) & 0xFFFF, &sp40, 1);
                temp_v1 = temp_a1_2 * 0x18;
                sp90 = &D_002397D8;
                sp94 = spF0 + 8;
                sp9C = 0x18;
                spA0 = 0;
                spF0 += 1;
                sp98 = temp_v1;
                spA4 = 0;
                spA8 = 0x200;
                spAC = &sp40;
                func_0019FE38(&sp90, temp_a1_2);
            }
            var_s0_3 += 1;
            var_v0_2 = var_s0_3 > -1;
        } while (var_s0_3 < 8);
        D_00236DF9 = 0xF;
        M2C_FIELD(&D_246C38, f32 *, 4) = 0.0f;
        *(s32 *)(s32)0x246C38 = 0.0f;
        M2C_FIELD(&D_246C38, f32 *, 0xC) = 0.0f;
        M2C_FIELD(&D_246C38, f32 *, 8) = 0.0f;
        D_00238610 = 0;
        temp_f0 = (*(s32 *)((*(s32 *)(s32)0x246C2C * 8) + ((ScriptVarRead(1, 0x102) & 0xF) << 6) + &D_00238490) - *(s32 *)(s32)0x246C38) - 0.0f;
        M2C_FIELD(&D_00238630, f32 *, 0x88) = temp_f0;
        M2C_FIELD(&D_00238630, f32 *, 0) = temp_f0;
        M2C_FIELD(&D_00238630, f32 *, 0x80) = temp_f0;
        temp_a2 = *(s32 *)(s32)0x246C2C;
        var_s3_2 = *(s32 *)(s32)0x246C18;
        var_a1 = 0;
        temp_f0_2 = (M2C_FIELD((&D_00238490 + ((temp_a2 * 8) + ((ScriptVarRead(1, 0x102) & 0xF) << 6))), f32 *, 4) - M2C_FIELD(&D_246C38, f32 *, 4)) - 80.0f;
        M2C_FIELD(&D_00238630, f32 *, 0x8C) = temp_f0_2;
        M2C_FIELD(&D_00238630, f32 *, 4) = temp_f0_2;
        M2C_FIELD(&D_00238630, f32 *, 0x84) = temp_f0_2;
        if (*(s32 *)(s32)0x246C24 > 0) {
            var_a0 = *(s32 *)(s32)0x246C1C;
loop_25:
            if ((*var_s3_2 != temp_a2) || (*var_a0 == 0)) {
                var_a1 += 1;
                var_s3_2 += 4;
                var_a0 += 4;
                if (var_a1 < *(s32 *)(s32)0x246C24) {
                    goto loop_25;
                }
            } else {
                temp_f1 = M2C_FIELD(&D_00238630, f32 *, 0) + (f32) (*((var_a1 * 4) + &D_246C60) * 6);
                M2C_FIELD(&D_00238630, f32 *, 0x80) = temp_f1;
                M2C_FIELD(&D_00238630, f32 *, 0) = temp_f1;
                M2C_FIELD(&D_00238630, f32 *, 0x88) = temp_f1;
            }
        }
        var_s0_4 = 0xE;
        var_v0_3 = &D_00238630 + 8;
        do {
            var_s0_4 -= 1;
            M2C_FIELD(var_v0_3, f32 *, 0) = (f32) M2C_FIELD(&D_00238630, f32 *, 0);
            M2C_FIELD(var_v0_3, f32 *, 4) = (f32) M2C_FIELD(&D_00238630, f32 *, 4);
            var_v0_3 += 8;
        } while (var_s0_4 >= 0);
        D_00238625 = (u8) D_00238625 + 1;
        break;
    }
    var_v0 = 0;
    if (D_00238625 == 7) {
        D_00238625 = 0;
        func_001A3E50(0, &D_00238625);
        var_v0 = 1;
    }
    return var_v0;
}
