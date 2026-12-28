/* Score 29501: m2c draft, only repaired until it compiles. Types and control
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
M2C_UNK MsgPlaySound(M2C_UNK);                      /* extern */
s32 dpcmp(s32, s64);                                /* extern */
u8 dptoul(s32);                                     /* extern */
s32 fptodp(f32);                                    /* extern */
s32 func_001B51A8();
s32 func_001BBC70();
M2C_UNK func_001BBCC8(M2C_UNK *, M2C_UNK, f32, f32); /* extern */
M2C_UNK func_001BBD20(M2C_UNK, M2C_UNK, M2C_UNK);   /* extern */
M2C_UNK func_001BBDF8(M2C_UNK, f32, M2C_UNK);       /* extern */
M2C_UNK func_001BBEA8(M2C_UNK, M2C_UNK, f32, f32);  /* extern */
M2C_UNK func_001BC248(f32 *, u32, u32, u8 *, f32);  /* extern */
M2C_UNK func_001BE0B8(M2C_UNK **, M2C_UNK, M2C_UNK, M2C_UNK); /* extern */
M2C_UNK func_001BE7E0(u32, void *, M2C_UNK, M2C_UNK, M2C_UNK); /* extern */
M2C_UNK func_001BF0A0(M2C_UNK *, M2C_UNK);          /* extern */
M2C_UNK func_001BF8F8(M2C_UNK *, M2C_UNK);          /* extern */
void *func_00204360(s32);                           /* extern */
void *func_002066E8(s32);                           /* extern */
s32 litodp(u8);                                     /* extern */
extern s32 D_00237298;
extern M2C_UNK D_002372C0;
extern u8 D_002373E0;
extern M2C_UNK D_00237EA8;
extern M2C_UNK D_002397D0;
extern u16 D_002397EC;
extern s32 *D_0023A390;
extern M2C_UNK D_00240B50;
extern M2C_UNK D_002410E0;

void func_001B52A0(void) {
    u8 sp[0x200];
    s32 sp24;
    s32 sp30;
    s32 sp2C;
    f32 sp0;
    f32 sp4;
    s32 sp8;
    f32 spC;
    f32 sp10;
    s32 sp14;
    M2C_UNK *sp18;
    M2C_UNK *sp1C;
    s32 sp20;
    s32 sp3C;
    s32 sp58;
    s32 sp74;
    M2C_UNK *sp90;
    s32 *sp94;
    M2C_UNK *sp98;
    s32 sp9C;
    s32 spA0;
    s32 spC0;
    s32 spD0;
    f32 spE0;
    f32 spE4;
    f32 spE8;
    f32 spEC;
    s32 spF0;
    s32 spF4;
    s32 spF8;
    s32 spFC;
    M2C_UNK *sp100;
    M2C_UNK *sp104;
    M2C_UNK *sp108;
    M2C_UNK *sp10C;
    M2C_UNK *var_a0;
    M2C_UNK *var_v1;
    M2C_UNK temp_a0;
    f32 temp_f0;
    f32 temp_f0_2;
    f32 temp_f0_3;
    f32 temp_f12;
    f32 temp_f1;
    f32 var_f0;
    f32 var_f12;
    f32 var_f13;
    f32 var_f20;
    f32 var_f22;
    s32 temp_a0_3;
    s32 temp_s3;
    s32 temp_s6;
    s32 temp_v1;
    s32 temp_v1_2;
    s32 temp_v1_3;
    s32 var_s2;
    s32 var_s2_2;
    s32 var_v1_2;
    s64 var_a2;
    u16 temp_a0_2;
    u32 temp_a0_4;
    u32 temp_a0_5;
    u32 temp_a1;
    u8 *temp_s0;
    u8 *temp_s7;
    u8 *var_a1;

    sp100 = &sp20;
    var_v1 = &D_00240B50;
    var_a0 = sp100;
    if ((s32) &D_00240B50 & 7) {
        sp104 = &sp3C;
        sp108 = &sp58;
        var_a1 = &D_00240B50 + 0x60;
        sp10C = &sp74;
        do {
            var_a2 = M2C_FIELD(var_v1, s64 *, 8);
            M2C_FIELD(var_a0, s64 *, 0) = (s64) M2C_FIELD(var_v1, s64 *, 0);
            M2C_FIELD(var_a0, s64 *, 8) = var_a2;
            M2C_FIELD(var_a0, s64 *, 0x10) = (s64) M2C_FIELD(var_v1, s64 *, 0x10);
            M2C_FIELD(var_a0, s64 *, 0x18) = (s64) M2C_FIELD(var_v1, s64 *, 0x18);
            var_v1 += 0x20;
            var_a0 += 0x20;
        } while (var_v1 != var_a1);
    } else {
        sp104 = &sp3C;
        sp108 = &sp58;
        var_a1 = &D_00240B50 + 0x60;
        sp10C = &sp74;
        do {
            var_a2 = M2C_FIELD(var_v1, s64 *, 0x10);
            M2C_FIELD(var_a0, s64 *, 0) = (s64) M2C_FIELD(var_v1, s64 *, 0);
            M2C_FIELD(var_a0, s64 *, 8) = (s64) M2C_FIELD(var_v1, s64 *, 8);
            M2C_FIELD(var_a0, s64 *, 0x10) = var_a2;
            M2C_FIELD(var_a0, s64 *, 0x18) = (s64) M2C_FIELD(var_v1, s64 *, 0x18);
            var_v1 += 0x20;
            var_a0 += 0x20;
        } while (var_v1 != var_a1);
    }
    M2C_FIELD(var_a0, s64 *, 0) = (s64) M2C_FIELD(var_v1, s64 *, 0);
    M2C_FIELD(var_a0, s64 *, 8) = (s64) M2C_FIELD(var_v1, s64 *, 8);
    temp_s3 = M2C_FIELD(&D_002372C0, s32 *, 0xC8);
    temp_s6 = M2C_FIELD(&D_002372C0, s32 *, 0xC4);
    temp_v1 = *(s32 *)0x246820 + 1;
    *(s32 *)0x246820 = temp_v1;
    if (*(s32 *)0x246824 != 0) {
        if (temp_v1 >= 0xF) {
            func_001B51A8(0, var_a1, var_a2, 0x240000);
            *(s32 *)(s32)0x246824 = 0;
        }
    }
    temp_s7 = func_00204360(temp_s3);
    sp1C = &D_00237EA8;
    sp18 = &D_002397D0;
    var_s2 = 0;
    sp10 = 1.0f;
    sp14 = 0;
    spC = 1.0f;
    sp8 = 0;
    func_001BBD20(8, 0x42000000, 0x42200000);
    func_001BBC70(&D_00237EA8, 1, (M2C_UNK *)0x428C0000, 44.0f);
    sp94 = &spC0;
    sp9C = 4;
    sp90 = &spA0;
    sp98 = &spD0;
    spC0 = 0x80000040;
    M2C_FIELD(&spC0, s32 *, 4) = 0x80000040;
    M2C_FIELD(sp94, s32 *, 8) = 0x80000040;
    M2C_FIELD(sp94, s32 *, 0xC) = 0x80000040;
    M2C_FIELD(sp94, u8 *, 3) = dptoul(litodp(M2C_FIELD(sp94, u8 *, 3)));
    M2C_FIELD(&spC0, u8 *, 7) = dptoul(litodp(M2C_FIELD(&spC0, u8 *, 7)));
    M2C_FIELD(sp94, u8 *, 0xB) = dptoul(litodp(M2C_FIELD(sp94, u8 *, 0xB)));
    M2C_FIELD(&spC0, u8 *, 0xF) = dptoul(litodp(M2C_FIELD(&spC0, u8 *, 0xF)));
    do {
        if (temp_s3 != var_s2) {
            M2C_FIELD(sp90, f32 *, 0x14) = 66.0f;
            M2C_FIELD(sp90, f32 *, 0xC) = 42.0f;
            M2C_FIELD(sp90, f32 *, 4) = 42.0f;
            temp_f1 = (f32) (((var_s2 >> 1) * 0x60) + (((var_s2 & 1) << 5) + 4) + 0xA0);
            M2C_FIELD(sp90, f32 *, 0x1C) = 66.0f;
            M2C_FIELD(sp90, f32 *, 0) = temp_f1;
            M2C_FIELD(sp90, f32 *, 0x10) = temp_f1;
            temp_f0 = temp_f1 + 21.0f;
            M2C_FIELD(sp90, f32 *, 8) = temp_f0;
            M2C_FIELD(sp90, f32 *, 0x18) = temp_f0;
            func_001BE0B8(&sp90, 2, 0x62, 0xC17E6666);
        }
        var_s2 += 1;
    } while (var_s2 < 2);
    var_s2_2 = 0;
    var_v1_2 = 0 >> 1;
    do {
        temp_a0 = (var_s2_2 == 0) ? 7 : 1;
        temp_f12 = (f32) ((((var_s2_2 & 1) << 5) + ((var_v1_2 * 0x60) + 0xE4)) - 0x40);
        var_s2_2 += 1;
        func_001BBDF8(temp_a0, temp_f12, 0x42280000);
        var_v1_2 = var_s2_2 >> 1;
    } while (var_s2_2 < 2);
    func_001BBC70(&D_00237EA8, 3, &D_002410E0, sp2C + 24.0f, sp30 + 4.0f);
    func_001BBC70(&D_00237EA8, 0xA, M2C_BITWISE(s32, (sp2C + 154.0f + 24.0f)), sp30 + 4.0f);
    func_001BBC70(&D_00237EA8, 4, M2C_BITWISE(s32, (sp2C + 336.0f)), sp30 + 4.0f);
    func_001BBC70(&D_00237EA8, 0xD, M2C_BITWISE(s32, ((sp2C + 336.0f + 70.0f + 48.0f) - 8.0f)), sp30 + 6.0f);
    func_001BBC70(&D_00237EA8, 0xD, M2C_BITWISE(s32, ((sp2C + 336.0f + 98.0f + 108.0f) - 8.0f)), sp30 + 6.0f);
    sp4 = sp30 + 4.0f;
    temp_f0_2 = (sp2C + 336.0f + 132.0f) - 72.0f;
    sp0 = temp_f0_2;
    temp_s0 = func_002066E8(temp_s3);
    temp_a0_2 = M2C_FIELD(temp_s0, u16 *, 0x26);
    sp18 = &D_002397D0;
    sp1C = &D_002410E0;
    func_001BE7E0(temp_a0_2 >> 1, sp, 2, 4, 0xC1800000);
    temp_f0_3 = temp_f0_2 + 28.0f;
    sp0 = temp_f0_3;
    DrawSprite2D(sp, 0xC, 0x22, 0xC1800000);
    sp0 = temp_f0_3 + 12.0f;
    func_001BE7E0((u16) M2C_FIELD(temp_s0, u16 *, 0x22) >> 1, sp, 2, 4, 0xC1800000);
    temp_a0_3 = D_002397EC & 0xF0;
    if ((temp_a0_3 == 0x10) || (temp_a0_3 == 0x20)) {
        func_001BBC70(&D_00237EA8, 9, M2C_BITWISE(s32, sp2C), (sp30 + 312.0f) - 4.0f);
        if (D_002397EC == 0xE810) {
            var_f20 = 432.0f;
            var_f13 = sp30 + 312.0f;
        } else {
            var_f13 = sp30 + 312.0f;
            var_f20 = 384.0f;
        }
        func_001BBC70(&D_00237EA8, 6, M2C_BITWISE(s32, (sp2C + var_f20)), var_f13 - 4.0f);
        func_001BBEA8((temp_s6 == 0) ? 0x24 : 0x18, 0x18, sp2C + var_f20 + (f32) (temp_s6 * 0x30), (sp30 + 312.0f) - 4.0f);
    } else if (D_00237298 == 0) {
        temp_v1_2 = *D_0023A390;
        if ((u32) (temp_v1_2 - 1) >= 2U) {
            if (temp_v1_2 != 4) {
                if (temp_v1_2 != 3) {
                    func_001BBC70(&D_00237EA8, 9, M2C_BITWISE(s32, sp2C), (sp30 + 312.0f) - 4.0f);
                    if (!(D_002397EC & 2)) {
                        func_001BBCC8(&D_002410E0, 0x1E, sp2C + 480.0f, (sp30 + 312.0f) - 4.0f);
                        func_001BBC70(&D_00237EA8, 0xC, M2C_BITWISE(s32, (sp2C + 432.0f)), (sp30 + 312.0f) - 4.0f);
                    }
                } else {
                    goto block_30;
                }
            } else {
                goto block_29;
            }
        } else {
block_29:
            if (*D_0023A390 == 3) {
block_30:
                func_001BBC70(&D_00237EA8, 9, M2C_BITWISE(s32, sp2C), (sp30 + 312.0f) - 4.0f);
            }
        }
    } else if ((D_002373E0 != 0) && (D_00237298 != 6) && (D_00237298 != 7) && (temp_v1_3 = *D_0023A390, (temp_v1_3 != 4))) {
        if (temp_v1_3 != 1) {
            temp_a0_4 = M2C_FIELD(temp_s7, u32 *, 8);
            temp_a1 = M2C_FIELD(temp_s7, u32 *, 0xC);
            temp_a0_5 = (temp_a1 < temp_a0_4) ? temp_a1 : temp_a0_4;
            M2C_FIELD(temp_s7, u32 *, 8) = temp_a0_5;
            if ((s32) temp_a0_5 >= 0) {
                var_f12 = (f32) temp_a0_5;
            } else {
                var_f12 = 2.0f * (f32) ((temp_a0_5 & 1) | (temp_a0_5 >> 1));
            }
            if ((s32) temp_a1 >= 0) {
                var_f0 = (f32) temp_a1;
            } else {
                var_f0 = 2.0f * (f32) ((temp_a1 & 1) | (temp_a1 >> 1));
            }
            var_f22 = var_f12 / var_f0;
            if (var_f22 > 1.0f) {
                var_f22 = 1.0f;
            }
            if ((D_002373E0 == 1) && (var_f22 != 1.0f)) {
                D_002373E0 = 2;
                *(s32 *)0x24681C = 0;
            }
            if (D_002373E0 == 2) {
                spE0 = sp2C;
                spEC = 30.0f;
                spE8 = (f32) sp24 * var_f22;
                spF4 = 0x80800000;
                spE4 = (sp30 + 312.0f) - 6.0f;
                spFC = 0x80804000;
                spF0 = 0x80800000;
                spF8 = 0x80804000;
                func_001BC248(&spE0, temp_a1, temp_a1, &D_002373E0, var_f12);
                sp18 = &D_002397D0;
                sp1C = &D_002410E0;
                sp0 = sp2C + 336.0f + 144.0f;
                sp4 = (sp30 + 312.0f) - 4.0f;
                func_001BE7E0((u32) (s32) (var_f22 * 100.0f), sp, 1, 3, 0xC1800000);
                DrawSprite2D(sp, 0xC, 0x22, 0xC1800000);
                sp0 += 12.0f;
                func_001BE7E0(0x64U, sp, 1, 3, 0xC1800000);
                if (dpcmp(fptodp(var_f22), 0xFFC0 << 0x2E) == 0) {
                    *(s32 *)(s32)0x24681C = (s32) (*(s32 *)(s32)0x24681C + 1);
                }
                if (*(s32 *)(s32)0x24681C >= 2) {
                    MsgPlaySound(2);
                    *(s32 *)(s32)0x246824 = 1;
                    *(s32 *)(s32)0x246820 = 0;
                    func_001B51A8(1);
                    D_002373E0 = 0;
                }
            }
        }
    }
    func_001BF0A0(sp100, 0);
    func_001BF8F8(sp104, 0);
    func_001BF8F8(sp108, 0);
    func_001BF8F8(sp10C, 0);
}
