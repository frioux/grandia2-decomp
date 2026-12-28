/* Score 19821: m2c draft, only repaired until it compiles. Types and control
   flow are not worked out yet. */
#include "common.h"

#define M2C_FIELD(base, type, offset) (*(type)((u8 *)(base) + (offset)))
#define M2C_UNK s32
#define M2C_BITWISE(type, x) ((type)(x))
#define M2C_ERROR(msg) 0
#ifndef NULL
#define NULL 0
#endif

s32 dpcmp(s32, s32);                                /* extern */
s32 dpmul(s32, s64);                                /* extern */
s32 dpsub(M2C_UNK, s32);                            /* extern */
f32 dptofp(s32);                                    /* extern */
s32 fptodp(f32);                                    /* extern */
s32 func_001CB8D8();
s32 func_001CB8E8();
M2C_UNK func_001CB900(s32);                      /* extern */
s32 func_001CBB58();                                /* extern */
M2C_UNK func_001CDD18(void *, M2C_UNK, M2C_UNK, void *, f32, f32); /* extern */
void *func_001CF4E8(s32, s32);                      /* extern */
M2C_UNK func_001F78D0(void *, void *, M2C_UNK, M2C_UNK); /* extern */
M2C_UNK func_001F7988(void *, void *, M2C_UNK, M2C_UNK); /* extern */
M2C_UNK func_001F7C30(void *, M2C_UNK);             /* extern */
M2C_UNK func_00207688(M2C_UNK, M2C_UNK);            /* extern */
M2C_UNK func_00212DB8(u16, u8);                     /* extern */
M2C_UNK func_00212DC8(M2C_UNK, M2C_UNK);            /* extern */
M2C_UNK func_00216848(void *, M2C_UNK, M2C_UNK, M2C_UNK *, M2C_UNK); /* extern */
f32 func_00216CF0(void *, M2C_UNK);                 /* extern */
s32 func_00216D88(s32);                          /* extern */
s32 litodp();
extern M2C_UNK D_00238A88;
extern M2C_UNK D_00238A90;
extern s32 D_00238A9C;
extern s32 D_00239884;
extern s64 D_00243A00;
extern s64 D_00243A08;
extern M2C_UNK D_246CB0;
extern M2C_UNK D_246CD8;

void func_001CDE88(u8 *arg0, s32 arg1) {
    u8 sp[0x200];
    f32 sp0;
    f32 sp4;
    f32 sp8;
    f32 (*temp_a0)(M2C_UNK, f32);
    f32 temp_f0;
    f32 temp_f0_2;
    f32 temp_f0_3;
    f32 temp_f12;
    f32 temp_f20;
    f32 temp_f20_2;
    f32 temp_f21;
    f32 temp_f21_2;
    f32 temp_f21_3;
    f32 temp_f21_4;
    f32 temp_f22;
    f32 temp_f22_2;
    f32 temp_f3;
    f32 var_f12;
    f32 var_f12_2;
    f32 var_f20;
    s16 temp_v1_2;
    s16 var_v0;
    s32 temp_v0_2;
    s32 var_a0;
    s32 var_a0_2;
    s32 var_s0;
    s32 var_s2;
    s8 temp_v1;
    u16 temp_a0_4;
    u8 temp_a2;
    u8 *temp_a0_2;
    u8 *temp_a0_3;
    u8 *temp_s0;
    u8 *temp_s0_2;
    u8 *temp_s0_3;
    u8 *temp_v0;
    u8 *temp_v1_3;

    temp_v1 = M2C_FIELD(arg0, s8 *, 4);
    temp_a2 = (u8) M2C_FIELD(arg0, s8 *, 4);
    switch (temp_v1) {
    case 0:
        M2C_FIELD(arg0, s32 *, 0x14) = 0;
        M2C_FIELD(arg0, f32 *, 0x18) = 0.0f;
        M2C_FIELD(arg0, s32 *, 0x1C) = 0;
        M2C_FIELD(arg0, s16 *, 8) = (s16) ((M2C_FIELD(arg0, s16 *, 8) | 0x40) & ~0xC04);
        func_001CB8E8(M2C_FIELD(arg0, s32 *, 0x24), 1, temp_a2);
        temp_f20 = M2C_FIELD(M2C_FIELD(arg0, s32 *, 0x24), f32 *, 0xC);
        temp_f21 = M2C_FIELD(&D_246CD8, f32 *, 0x10);
        var_s2 = fptodp(M2C_FIELD(&D_246CD8, f32 *, 4) - temp_f20);
        if (dpcmp(var_s2, 0) < 0) {
            var_s2 = dpsub(0, var_s2);
        }
        var_s0 = fptodp(temp_f21 - temp_f20);
        if (dpcmp(var_s0, 0) < 0) {
            var_s0 = dpsub(0, var_s0);
        }
        if (dpcmp(var_s2, var_s0) < 0) {
            D_00238A9C = 1;
        } else {
            D_00238A9C = 0;
        }
block_69:
        M2C_FIELD(arg0, s8 *, 4) = (s8) ((u8) M2C_FIELD(arg0, s8 *, 4) + 1);
        break;
    case 1:
        if (M2C_FIELD(arg0, s16 *, 0xC) != 0) {
            var_v0 = (u16) M2C_FIELD(arg0, s16 *, 0xC) - 1;
block_89:
            M2C_FIELD(arg0, s16 *, 0xC) = var_v0;
        } else {
            M2C_FIELD(arg0, s16 *, 0xC) = 0;
            M2C_FIELD(arg0, s8 *, 4) = (s8) (temp_a2 + 1);
        }
        break;
    case 2:
        if (M2C_FIELD(arg0, s16 *, 0xC) == 0) {
            temp_f0 = dptofp(dpmul(dpmul(litodp(*(s32 *)0x246D08, temp_a2), D_00243A00), 0xFBC0 << 0x2E));
            temp_a0 = *(f32 (**)(M2C_UNK, f32))0x10192C;
            temp_f22 = -(*(f32 (**)(f32))0x101978)(temp_f0);
            temp_f21_2 = -temp_a0(temp_a0, temp_f0);
            if (D_00238A9C == 0) {
                func_00216848(M2C_FIELD(arg0, s32 *, 0x24), 1, 8, &D_246CB0, 0);
                var_a0 = 1;
                var_f20 = M2C_FIELD(&D_246CB0, f32 *, 8) - 40.0f;
            } else {
                var_f20 = -40.0f;
                var_a0 = 0;
            }
            temp_v0 = (var_a0 * 0xC) + &D_246CD8;
            sp0 = M2C_FIELD(temp_v0, f32 *, 0) + (var_f20 * temp_f22);
            sp4 = M2C_FIELD(temp_v0, f32 *, 4);
            sp8 = M2C_FIELD((temp_v0 + 4), f32 *, 4) + (var_f20 * temp_f21_2);
            func_001CB8E8(M2C_FIELD(arg0, s32 *, 0x24), 2);
            func_001F78D0(arg0, sp, 0, 0x41200000);
        }
        if (M2C_FIELD(arg0, s32 *, 0x2C) != 0) {
            var_v0 = (u16) M2C_FIELD(arg0, s16 *, 0xC) + 1;
            goto block_89;
        }
        M2C_FIELD(arg0, s16 *, 0xC) = 0;
        M2C_FIELD(arg0, s32 *, 0x14) = 0;
        M2C_FIELD(arg0, s8 *, 4) = (s8) ((u8) M2C_FIELD(arg0, s8 *, 4) + 1);
        M2C_FIELD(arg0, f32 *, 0x18) = 0.0f;
        M2C_FIELD(arg0, s32 *, 0x1C) = 0;
        break;
    case 3:
        M2C_FIELD(arg0, s8 *, 4) = (s8) (temp_a2 + 1);
        M2C_FIELD(arg0, s16 *, 8) = (s16) ((u16) M2C_FIELD(arg0, s16 *, 8) & 0xFF7F);
        M2C_FIELD(arg0, s32 *, 0x20) = (s32) *(s32 *)0x246D08;
        M2C_FIELD(arg0, s16 *, 0xC) = 0;
        /* fallthrough */
    case 4:
        temp_s0 = M2C_FIELD(arg0, s32 *, 0x24);
        if (M2C_FIELD(arg0, s16 *, 0xC) == 0) {
            if (D_00238A9C == 0) {
                func_001CB8E8(temp_s0, 8, temp_a2);
                M2C_FIELD(temp_s0, f32 *, 0x40) = 0.0f;
                temp_f12 = M2C_FIELD(temp_s0, f32 *, 0x40);
                func_001CDD18(temp_s0, 1, 8, sp, temp_f12, temp_f12);
                temp_f3 = M2C_FIELD(temp_s0, f32 *, 8) - sp0;
                M2C_FIELD(temp_s0, f32 *, 8) = temp_f3;
                M2C_FIELD(temp_s0, f32 *, 0xC) = (f32) (M2C_FIELD(temp_s0, f32 *, 0xC) - sp4);
                M2C_FIELD(temp_s0, f32 *, 0x10) = (f32) (M2C_FIELD(temp_s0, f32 *, 0x10) - sp8);
                if (arg1 == 0) {
                    sp0 = temp_f3;
                    sp4 = M2C_FIELD(temp_s0, f32 *, 0xC) + 180.0f;
                    sp8 = M2C_FIELD(temp_s0, f32 *, 0x10);
                    func_00212DC8(0, 1);
                    func_001F7C30(sp, 0x40A00000);
                }
            } else {
                func_001CB8E8(temp_s0, 5, temp_a2);
                M2C_FIELD(temp_s0, f32 *, 0x40) = 0.0f;
            }
            M2C_FIELD(temp_s0, u16 *, 0x32) = (u16) (M2C_FIELD(temp_s0, u16 *, 0x32) & 0xF7FF);
        }
        if (func_00216D88(temp_s0) == 0) {
            var_v0 = (u16) M2C_FIELD(arg0, s16 *, 0xC) + 1;
            goto block_89;
        }
        if (arg1 == 0) {
            func_00212DC8(0, 0);
        }
block_68:
        M2C_FIELD(arg0, s16 *, 0xC) = 0;
        goto block_69;
    case 5:
        if (M2C_FIELD(arg0, s16 *, 0xC) != 0) {

        } else {
            M2C_FIELD(arg0, s16 *, 0xE) = 0xA;
            if (D_00238A9C == 0) {
                func_001CB8D8(M2C_FIELD(arg0, s32 *, 0x24), 9, temp_a2, (f32) *(M2C_FIELD(arg0, s16 *, 2) + &D_00238A90));
            } else {
                func_001CB8D8(M2C_FIELD(arg0, s32 *, 0x24), 6, temp_a2, (f32) *(M2C_FIELD(arg0, s16 *, 2) + &D_00238A88));
            }
            temp_a0_2 = M2C_FIELD(arg0, s32 *, 0x24);
            M2C_FIELD(temp_a0_2, u16 *, 0x32) = (u16) (M2C_FIELD(temp_a0_2, u16 *, 0x32) | 0x800);
        }
        temp_f20_2 = M2C_FIELD(M2C_FIELD(arg0, s32 *, 0x24), f32 *, 0xC);
        temp_f21_3 = M2C_FIELD(&D_246CD8, f32 *, 0x10);
        if (D_00238A9C == 0) {
            if (temp_f20_2 != M2C_FIELD(&D_246CD8, f32 *, 4)) {
                var_f12 = M2C_FIELD(&D_246CD8, f32 *, 4) - temp_f20_2;
                if (var_f12 < -10.0f) {
                    var_f12 = -10.0f;
                }
                M2C_FIELD(arg0, f32 *, 0x18) = var_f12;
                M2C_FIELD(arg0, f32 *, 0x10) = (f32) -var_f12;
                goto block_60;
            }
            M2C_FIELD(arg0, f32 *, 0x18) = 0.0f;
            M2C_FIELD(arg0, s16 *, 0xC) = 0;
            M2C_FIELD(arg0, s8 *, 4) = (s8) ((u8) M2C_FIELD(arg0, s8 *, 4) + 1);
            M2C_FIELD(M2C_FIELD(arg0, s32 *, 0x24), f32 *, 0xC) = (f32) M2C_FIELD(&D_246CD8, f32 *, 4);
        } else {
            func_001CDD18(M2C_FIELD(arg0, s32 *, 0x24), 1, 7, sp, 0.0f, func_00216CF0(M2C_FIELD(arg0, s32 *, 0x24), 7));
            temp_f0_2 = temp_f21_3 - sp4;
            if (!(temp_f0_2 <= temp_f20_2)) {
                var_f12_2 = temp_f0_2 - temp_f20_2;
                if (var_f12_2 > 10.0f) {
                    var_f12_2 = 10.0f;
                }
                M2C_FIELD(arg0, f32 *, 0x10) = var_f12_2;
                M2C_FIELD(arg0, f32 *, 0x18) = var_f12_2;
block_60:
                var_v0 = (u16) M2C_FIELD(arg0, s16 *, 0xC) + 1;
                goto block_89;
            }
            M2C_FIELD(arg0, f32 *, 0x18) = 0.0f;
            M2C_FIELD(arg0, s16 *, 0xC) = 0;
            M2C_FIELD(arg0, s8 *, 4) = (s8) ((u8) M2C_FIELD(arg0, s8 *, 4) + 1);
            if (arg1 == 0) {
                sp0 += M2C_FIELD(M2C_FIELD(arg0, s32 *, 0x24), f32 *, 8);
                sp4 += M2C_FIELD(M2C_FIELD(arg0, s32 *, 0x24), f32 *, 0xC) + 180.0f;
                sp8 += M2C_FIELD(M2C_FIELD(arg0, s32 *, 0x24), f32 *, 0x10);
                func_00212DC8(0, 1);
                func_001F7C30(sp, 0x40A00000);
            }
        }
        break;
    case 6:
        temp_a0_3 = M2C_FIELD(arg0, s32 *, 0x24);
        M2C_FIELD(temp_a0_3, u16 *, 0x32) = (u16) (M2C_FIELD(temp_a0_3, u16 *, 0x32) & 0xF7FF);
        if (M2C_FIELD(arg0, s16 *, 0xC) == 0) {
            if (D_00238A9C == 0) {
                func_001CB8D8(temp_a0_3, 0xA, temp_a2, 0.0f);
            } else {
                func_001CB8D8(temp_a0_3, 7, temp_a2, 0.0f);
            }
        }
        if (func_00216D88(M2C_FIELD(arg0, s32 *, 0x24)) == 0) {
            var_v0 = (u16) M2C_FIELD(arg0, s16 *, 0xC) + 1;
            goto block_89;
        }
        goto block_68;
    case 7:
        temp_v1_2 = M2C_FIELD(arg0, s16 *, 0xC);
        temp_s0_2 = M2C_FIELD(arg0, s32 *, 0x24);
        temp_a0_4 = (u16) M2C_FIELD(arg0, s16 *, 0xC);
        if (temp_v1_2 == 0) {
            if (D_00238A9C != 0) {
                func_001CDD18(temp_s0_2, 1, 7, sp, 0.0f, M2C_FIELD(temp_s0_2, f32 *, 0x40));
                M2C_FIELD(temp_s0_2, f32 *, 8) = (f32) (M2C_FIELD(temp_s0_2, f32 *, 8) + sp0);
                M2C_FIELD(temp_s0_2, f32 *, 0xC) = (f32) (M2C_FIELD(temp_s0_2, f32 *, 0xC) + sp4);
                M2C_FIELD(temp_s0_2, f32 *, 0x10) = (f32) (M2C_FIELD(temp_s0_2, f32 *, 0x10) + sp8);
                func_00212DC8(0, 0);
                var_a0_2 = *(s32 *)(s32)0x246D08;
            } else {
                temp_v0_2 = M2C_FIELD(arg0, s32 *, 0x20) + 0x8000;
                var_a0_2 = temp_v0_2;
                M2C_FIELD(arg0, s32 *, 0x20) = temp_v0_2;
            }
            temp_f0_3 = dptofp(dpmul(dpmul(litodp(var_a0_2), D_00243A08), 0xFBC0 << 0x2E));
            temp_f22_2 = (*(s32 (**)())0x101978)(temp_f0_3);
            temp_f21_4 = (*(s32 (**)())0x10192C)(M2C_BITWISE(s32, temp_f0_3));
            func_001CB8D8(M2C_FIELD(arg0, s32 *, 0x24), 2, 0U);
            temp_v1_3 = M2C_FIELD(arg0, s32 *, 0x24);
            M2C_FIELD(temp_v1_3, u16 *, 0x32) = (u16) (M2C_FIELD(temp_v1_3, u16 *, 0x32) | 0x800);
            if (arg1 == 0) {
                M2C_FIELD(arg0, s16 *, 8) = (s16) ((u16) M2C_FIELD(arg0, s16 *, 8) | 0x484);
                sp4 = 0.0f;
                sp0 = -temp_f22_2 * 10.0f;
                sp8 = -temp_f21_4 * 10.0f;
                func_001F7988(arg0, sp, 0, 0x41A00000);
            } else {
                M2C_FIELD(arg0, s16 *, 8) = (s16) ((u16) M2C_FIELD(arg0, s16 *, 8) | 0x484);
                temp_s0_3 = func_001CF4E8(D_00239884, arg1 * 5);
                func_001CB8D8(M2C_FIELD(arg0, s32 *, 0x24), 2, 0U);
                func_001F78D0(arg0, temp_s0_3, 0, 0x41200000);
            }
            M2C_FIELD(arg0, s32 *, 0x28) = 0;
            var_v0 = (u16) M2C_FIELD(arg0, s16 *, 0xC) + 1;
            goto block_89;
        }
        if ((temp_v1_2 == 8) && (arg1 == 0)) {
            M2C_FIELD(arg0, s16 *, 8) = (s16) ((u16) M2C_FIELD(arg0, s16 *, 8) | 0x800);
        }
        var_v0 = temp_a0_4 + 1;
        if (M2C_FIELD(arg0, s32 *, 0x2C) == 0) {
            if (arg1 == 0) {
                M2C_FIELD(arg0, s16 *, 8) = (s16) ((u16) M2C_FIELD(arg0, s16 *, 8) | 0x800);
            }
            func_00212DB8(temp_a0_4, temp_a2);
            M2C_FIELD(arg0, s32 *, 0x14) = 0;
            M2C_FIELD(arg0, f32 *, 0x18) = 0.0f;
            M2C_FIELD(arg0, s32 *, 0x1C) = 0;
            M2C_FIELD(arg0, s16 *, 6) = 0;
            M2C_FIELD(arg0, s16 *, 0xC) = 0;
            M2C_FIELD(arg0, s8 *, 4) = 0;
            M2C_FIELD(arg0, s8 *, 0xA) = 0;
            M2C_FIELD(arg0, s16 *, 8) = (s16) (M2C_FIELD(arg0, s16 *, 8) & ~0x40);
            if (arg1 == (func_001CBB58() - 1)) {
                func_00207688(0, 0);
            }
        } else {
            goto block_89;
        }
        break;
    }
    func_001CB900(M2C_FIELD(arg0, s32 *, 0x24));
}
