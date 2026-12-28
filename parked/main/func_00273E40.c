/* score 16007: a compiling draft from the disc's code, not yet worked on. */
#include "common.h"

/* A compiling draft: a starting point, not a match. */
#define M2C_UNK s32
#define M2C_UNK8 u8
#define M2C_UNK16 s16
#define M2C_UNK32 s32
#define M2C_UNK64 s64
#define M2C_FIELD(e, t, o) (*(t)((s8 *)(e) + (o)))
#define M2C_ERROR(x) 0
#define M2C_BITWISE(t, e) ((t)(e))

M2C_UNK func_002604D8();                            /* extern */
M2C_UNK func_00260590(u32);                         /* extern */
M2C_UNK func_00260808();                            /* extern */
M2C_UNK func_00260A08(s32, u32);                    /* extern */
s32 func_00260A40();                                /* extern */
M2C_UNK func_00260A80();                            /* extern */
M2C_UNK func_002610E8();  /* extern */
s32 func_00272678(void *, s32, void *, s64);        /* extern */
void *func_00272A68(s32);                           /* extern */
M2C_UNK func_00273A88(s32, s32);                    /* extern */
M2C_UNK func_00273BB8(s32);                         /* extern */
s64 func_00273CF8(void *);                          /* extern */
s32 func_00273D48(void *);                          /* extern */
s32 func_00273DF0(s32);                             /* extern */
s32 thTex_Get_ClutPt(s32, s32, s32);                /* extern */
extern s32 D_002E8460;
extern s32 D_002E8468;
extern s32 D_002E8474;

s32 func_00273E40(void *arg0, s32 arg1, s32 *arg2, s32 arg3) {
    s32 saved_reg_fp;
    s32 *sp0;
    s32 sp4;
    s32 sp8;
    s32 spC;
    s32 sp10;
    s32 sp14;
    s32 sp18;
    s32 sp20;
    s32 sp30;
    s32 sp34;
    s32 sp38;
    s64 sp40;
    s32 sp48;
    s64 sp50;
    s64 sp58;
    s32 temp_a0;
    s32 temp_a1;
    s32 temp_s0_3;
    s32 temp_s1;
    s32 temp_s1_10;
    s32 temp_s1_2;
    s32 temp_s1_3;
    s32 temp_s1_4;
    s32 temp_s1_5;
    s32 temp_s1_6;
    s32 temp_s1_7;
    s32 temp_s1_8;
    s32 temp_s1_9;
    s32 temp_s4;
    s32 temp_v0;
    s32 temp_v0_3;
    s32 temp_v1;
    s32 temp_v1_3;
    s32 temp_v1_4;
    s32 var_a0;
    s32 var_a0_2;
    s32 var_a2;
    s32 var_fp_2;
    s32 var_s1;
    s32 var_s1_2;
    s32 var_s4;
    s32 var_s5;
    s32 var_s6;
    s32 var_v0;
    s32 var_v0_2;
    s32 var_v0_3;
    s32 var_v1;
    s32 var_v1_2;
    s32 var_v1_3;
    s64 temp_a3;
    s64 temp_s2;
    u32 temp_s0_2;
    void *temp_a0_2;
    void *temp_a0_3;
    void *temp_a1_2;
    void *temp_a1_3;
    void *temp_a2;
    void *temp_s0;
    void *temp_t0;
    void *temp_t1;
    void *temp_t2;
    void *temp_v0_2;
    void *temp_v0_4;
    void *temp_v1_2;
    void *temp_v1_5;
    void *temp_v1_6;
    void *var_fp;

    var_fp = saved_reg_fp;
    var_s4 = 0;
    sp0 = arg2;
    sp4 = arg3;
    sp8 = M2C_ERROR(0);
    var_s1 = *arg2;
    temp_v0 = func_00273DF0(M2C_FIELD(arg0, s32 *, 0x1C));
    sp30 = 0;
    sp14 = temp_v0;
    sp34 = 0;
    if (M2C_FIELD(arg0, s32 *, 0x34) == 0) {
        var_fp = func_00272A68(M2C_FIELD(arg0, s32 *, 0));
        if (var_fp == NULL) {
            return 0;
        }
        goto block_4;
    }
block_4:
    temp_v1 = M2C_FIELD(arg0, s32 *, 0);
    if (*(s32 *)0xDBCE54 == temp_v1) {
        if (sp4 != 0xFFFFFFFF) {
            var_v0 = 1;
            if (D_002E8460 != sp4) {
                D_002E8460 = sp4;
                goto block_10;
            }
            /* Duplicate return node #52. Try simplifying control flow for better match */
            return var_v0;
        }
        return 1;
    }
    *(s32 *)0xDBCE54 = temp_v1;
    D_002E8460 = sp4;
block_10:
    temp_s0 = arg0 + 0x18;
    spC = 0;
    temp_s2 = func_00273CF8(temp_s0);
    var_a2 = func_00273D48(temp_s0);
    var_v1 = 1;
    if (temp_s2 > 1) {
        do {
            var_v1 *= 2;
            spC += 1;
        } while (var_v1 < temp_s2);
    }
    var_v1_2 = 1;
    sp10 = 0;
    if (var_a2 > 1) {
        do {
            var_v1_2 *= 2;
            sp10 += 1;
        } while (var_v1_2 < var_a2);
    }
    sp18 = (s32) (temp_s2 + 0x3F) >> 6;
    sp20 = M2C_FIELD(arg0, s32 *, 0x34) & 0x3FFF;
    if (M2C_FIELD(arg0, s32 *, 0x34) == 0) {
        sp38 = 0;
        var_s5 = (s32) (M2C_FIELD(var_fp, s32 *, 8) + 0xF) >> 4;
        var_s6 = var_a2;
        var_v0 = (s32) (var_s5 + 0x7FFE) / 32767;
        temp_a0 = *(s32 *)0xDBCE58;
        var_fp_2 = M2C_FIELD(var_fp, s32 *, 4);
        temp_s4 = var_a2 / var_v0;
        sp20 = temp_a0;
        if (var_s5 > 0) {
            sp58 = temp_s2;
            sp50 = (s64) sp18;
            sp40 = (s64) temp_a0 << 0x20;
            sp48 = sp8 & 4;
            do {
                temp_s1 = var_s1 + 1;
                temp_t0 = (var_s1 * 0x10) + arg1;
                M2C_FIELD(temp_t0, s64 *, 8) = 0xE;
                temp_s1_2 = temp_s1 + 1;
                temp_t1 = (temp_s1 * 0x10) + arg1;
                M2C_FIELD(temp_t0, s64 *, 0) = (s64) ((0x10000000 << 0x20) | 4);
                M2C_FIELD(temp_t1, s64 *, 0) = (s64) ((sp50 << 0x10) | ((s64) sp14 << 0x38) | (sp40 | ((s64) sp14 << 0x18)) | (sp50 << 0x30));
                temp_a3 = ((s64) sp38 << 0x10) | ((s64) sp38 << 0x30);
                M2C_FIELD(temp_t1, s64 *, 8) = 0x50;
                temp_t2 = (temp_s1_2 * 0x10) + arg1;
                M2C_FIELD(temp_t2, s64 *, 0) = temp_a3;
                M2C_FIELD(temp_t2, s64 *, 8) = 0x51;
                temp_s1_3 = temp_s1_2 + 1;
                temp_a1 = (var_s6 >= temp_s4) ? temp_s4 : var_s6;
                temp_a2 = (temp_s1_3 * 0x10) + arg1;
                temp_s1_4 = temp_s1_3 + 1;
                M2C_FIELD(temp_a2, s64 *, 8) = 0x52;
                M2C_FIELD(temp_a2, s64 *, 0) = (s64) (sp58 | ((s64) temp_a1 << 0x20));
                temp_v0_2 = (temp_s1_4 * 0x10) + arg1;
                M2C_FIELD(temp_v0_2, s64 *, 0) = 0;
                M2C_FIELD(temp_v0_2, s64 *, 8) = 0x53;
                temp_s1_5 = temp_s1_4 + 1;
                temp_s0_2 = (u32) (func_00272678(arg0, temp_a1, temp_a2, temp_a3) + 0xF) >> 4;
                temp_v0_3 = temp_s0_2 | 0x8000;
                sp38 += temp_s4;
                temp_v1_2 = (temp_s1_5 * 0x10) + arg1;
                M2C_FIELD(temp_v1_2, s64 *, 8) = 0;
                M2C_FIELD(temp_v1_2, s64 *, 0) = (s64) (temp_v0_3 | (0x8000 << 0x2C));
                var_s5 -= temp_s0_2;
                func_002610E8(arg1, temp_s1_5 + 1);
                var_s1 = 0;
                func_002604D8();
                var_s6 -= temp_s4;
                func_00260590(temp_s0_2);
                func_00260808();
                func_00260A80();
                func_00260A08(var_fp_2, temp_s0_2);
                var_v0 = func_00260A40();
                var_fp_2 += temp_s0_2 * 0x10;
            } while (var_s5 > 0);
        } else {
            sp48 = sp8 & 4;
        }
        var_a2 = sp48;
        var_s4 = 1;
        if (var_a2 == 0) {
            goto block_24;
        }
    } else {
block_24:
        temp_v1_3 = M2C_FIELD(arg0, u16 *, 0x1A) & 0x7F00;
        var_a0 = 0;
        switch (temp_v1_3) {                        /* switch 1; irregular */
        case 0x500:                                 /* switch 1 */
        case 0x600:                                 /* switch 1 */
            var_a0 = 1;
            sp14 = 0x14;
            break;
        case 0x700:                                 /* switch 1 */
        case 0x800:                                 /* switch 1 */
            var_a0 = 1;
            sp14 = 0x13;
            break;
        }
        if (var_a0 != 0) {
            var_s4 = 1;
            temp_v1_4 = (~sp4 == 0) ? 0 : sp4;
            sp4 = temp_v1_4;
            temp_s0_3 = thTex_Get_ClutPt(sp14, temp_v1_4, var_a2);
            func_00273A88(sp14, sp4);
            sp34 = (temp_s0_3 << 5) | 0x20000000 | (0 << 0x18);
        }
        temp_a0_2 = (var_s1 * 0x10) + arg1;
        M2C_FIELD(temp_a0_2, s64 *, 0) = (s64) (((var_s4 == 0) ? 6 : 7) | 0x8000 | (0x8000 << 0x2D));
        M2C_FIELD(temp_a0_2, s64 *, 8) = 0xE;
        var_s1_2 = var_s1 + 1;
        if (var_s4 != 0) {
            temp_v0_4 = (var_s1_2 * 0x10) + arg1;
            var_s1_2 += 1;
            M2C_FIELD(temp_v0_4, s64 *, 8) = 0x3F;
            M2C_FIELD(temp_v0_4, s64 *, 0) = 0;
        }
        temp_s1_6 = var_s1_2 + 1;
        func_00273BB8(arg1 + (var_s1_2 * 0x10));
        switch (D_002E8474) {                       /* switch 2; irregular */
        case 3:                                     /* switch 2 */
        case 1:                                     /* switch 2 */
            sp30 = 1;
            break;
        case 0:                                     /* switch 2 */
        case 2:                                     /* switch 2 */
            sp30 = 0;
            break;
        }
        temp_a1_2 = (temp_s1_6 * 0x10) + arg1;
        M2C_FIELD(temp_a1_2, s32 *, 0) = (s32) (sp20 | (sp10 << 0x1E) | (((sp14 & 0x3F) << 0x14) | ((sp18 & 0x3F) << 0xE)) | ((spC & 0xF) << 0x1A));
        M2C_FIELD(temp_a1_2, s64 *, 8) = 6;
        temp_s1_7 = temp_s1_6 + 1;
        M2C_FIELD(temp_a1_2, s32 *, 4) = (s32) (((sp10 >> 2) & 3) | ((((sp8 & 1) ? 0 : sp30) * 8) | 4) | sp34);
        if (sp8 & 2) {
            var_v0_2 = 1;
            var_v1_3 = 1;
        } else {
            var_v0_2 = 0;
            var_v1_3 = 0;
        }
        temp_a0_3 = (temp_s1_7 * 0x10) + arg1;
        temp_s1_8 = temp_s1_7 + 1;
        M2C_FIELD(temp_a0_3, s64 *, 8) = 0x14;
        M2C_FIELD(temp_a0_3, s32 *, 0) = (s32) ((var_v1_3 << 5) | ((var_v0_2 << 6) | 1));
        temp_s1_9 = temp_s1_8 + 1;
        M2C_FIELD(temp_a0_3, s32 *, 4) = 0;
        temp_a1_3 = (temp_s1_8 * 0x10) + arg1;
        temp_v1_5 = (temp_s1_9 * 0x10) + arg1;
        M2C_FIELD(temp_a1_3, s64 *, 8) = 0x3B;
        M2C_FIELD(temp_a1_3, s32 *, 4) = 0x80;
        temp_s1_10 = temp_s1_9 + 1;
        M2C_FIELD(temp_a1_3, s32 *, 0) = 0;
        M2C_FIELD(temp_v1_5, s64 *, 8) = 0x49;
        M2C_FIELD(temp_v1_5, s64 *, 0) = 0;
        if (D_002E8468 == 3) {
            var_a0_2 = 1;
            var_v0_3 = 1;
        } else {
            var_v0_3 = 1;
            if (D_002E8468 == 2) {
                var_a0_2 = 1;
                goto block_50;
            }
            var_a0_2 = 0;
            if (D_002E8468 != 1) {
                var_a0_2 = 0;
block_50:
                var_v0_3 = 0;
            }
        }
        temp_v1_6 = (temp_s1_10 * 0x10) + arg1;
        M2C_FIELD(temp_v1_6, s32 *, 0) = (s32) (var_a0_2 | (var_v0_3 * 4));
        M2C_FIELD(temp_v1_6, s64 *, 8) = 8;
        M2C_FIELD(temp_v1_6, s32 *, 4) = 0;
        func_002610E8(arg1, temp_s1_10 + 1, 0x3B, 0x80);
        var_v0 = 1;
        *sp0 = 0;
    }
    return var_v0;
}
