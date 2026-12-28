/* score 20777: a compiling draft from the disc's code, not yet worked on. */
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

s32 func_00263F60(s32, s32 **, s32 **);             /* extern */
M2C_UNK scePrintf(M2C_UNK *, s32, s32);             /* extern */
extern void *D_002E719C;
extern f32 D_002E71A0;

s32 func_00268EE8(s32 arg0, f32 *arg1) {
    s32 sp0;
    u8 sp[0x400];
    s32 *sp4;
    s32 *sp8;
    s32 *spC;
    s32 *sp10;
    s32 *sp14;
    s32 *sp18;
    s32 *sp1C;
    f32 *var_a1;
    f32 *var_a1_2;
    f32 *var_a1_3;
    f32 *var_a1_4;
    f32 temp_f0_4;
    f32 temp_f1_4;
    f32 temp_f1_5;
    f32 temp_f2;
    f32 temp_f2_2;
    f32 temp_f6;
    f32 var_f0;
    f32 var_f0_2;
    f32 var_f0_3;
    f32 var_f1;
    f32 var_f1_2;
    f32 var_f1_3;
    f32 var_f1_4;
    f32 var_f1_5;
    f32 var_f1_6;
    f32 var_f1_7;
    f32 var_f1_8;
    f32 var_f1_9;
    f32 var_f2;
    s32 *var_v0_2;
    s32 *var_v0_3;
    s32 *var_v0_4;
    s32 *var_v0_5;
    s32 *var_v1;
    s32 *var_v1_2;
    s32 *var_v1_3;
    s32 temp_f0;
    s32 temp_f0_2;
    s32 temp_f0_3;
    s32 temp_f1;
    s32 temp_f1_2;
    s32 temp_f1_3;
    s32 temp_v0;
    s32 temp_v0_10;
    s32 temp_v0_11;
    s32 temp_v0_12;
    s32 temp_v0_13;
    s32 temp_v0_2;
    s32 temp_v0_3;
    s32 temp_v0_4;
    s32 temp_v0_5;
    s32 temp_v0_6;
    s32 temp_v0_7;
    s32 temp_v0_8;
    s32 temp_v0_9;
    s32 var_a0;
    s32 var_a0_2;
    s32 var_a0_3;
    s32 var_a0_4;
    s32 var_v0;

    if (D_002E719C != NULL) {
        temp_v0 = M2C_FIELD(D_002E719C, s32 *, 4);
        if (temp_v0 >= 0) {
            var_f1 = (f32) temp_v0;
        } else {
            var_f1 = 2.0f * (f32) ((temp_v0 & 1) | ((u32) temp_v0 >> 1));
        }
        var_v0 = 0;
        if (!(var_f1 <= D_002E71A0)) {
            if (arg0 & 0x4D) {
                if (func_00263F60(arg0, sp, &sp4) != 0) {
        ; /* m2c: not converted */
                    if (temp_v0_2 >= 0) {
                        var_f1_2 = (f32) temp_v0_2;
                    } else {
                        var_f1_2 = 2.0f * (f32) ((temp_v0_2 & 1) | ((u32) temp_v0_2 >> 1));
                    }
                    temp_v0_3 = *sp4;
                    if (temp_v0_3 >= 0) {
                        var_f1_3 = (f32) temp_v0_3;
                    } else {
                        var_f1_3 = 2.0f * (f32) ((temp_v0_3 & 1) | ((u32) temp_v0_3 >> 1));
                    }
        ; /* m2c: not converted */
                    if (temp_v0_4 >= 0) {
                        var_f0 = (f32) temp_v0_4;
                    } else {
                        var_f0 = 2.0f * (f32) ((temp_v0_4 & 1) | ((u32) temp_v0_4 >> 1));
                    }
                    var_v0_2 = sp0 + 4;
                    var_a1 = arg1;
                    var_v1 = sp4 + 4;
                    var_a0 = 2;
                    temp_f2 = (D_002E71A0 - var_f1_2) / (var_f1_3 - var_f0);
                    do {
                        temp_f1 = *var_v0_2;
                        var_a0 -= 1;
                        temp_f0 = *var_v1;
                        var_v0_2 += 4;
                        var_v1 += 4;
                        *var_a1 = ((1.0f - temp_f2) * M2C_BITWISE(f32, temp_f1)) + (temp_f2 * M2C_BITWISE(f32, temp_f0));
                        var_a1 += 4;
                    } while (var_a0 >= 0);
                    goto block_65;
                }
                goto block_63;
            }
            if (arg0 & 0x2000) {
                if (func_00263F60(arg0, &sp8, &spC) != 0) {
                    temp_v0_5 = M2C_FIELD(sp8, s32 *, 0);
                    if (temp_v0_5 >= 0) {
                        var_f1_4 = (f32) temp_v0_5;
                    } else {
                        var_f1_4 = 2.0f * (f32) ((temp_v0_5 & 1) | ((u32) temp_v0_5 >> 1));
                    }
                    temp_v0_6 = M2C_FIELD(spC, s32 *, 0);
                    if (temp_v0_6 >= 0) {
                        var_f1_5 = (f32) temp_v0_6;
                    } else {
                        var_f1_5 = 2.0f * (f32) ((temp_v0_6 & 1) | ((u32) temp_v0_6 >> 1));
                    }
                    temp_v0_7 = M2C_FIELD(sp8, s32 *, 0);
                    if (temp_v0_7 >= 0) {
                        var_f2 = (f32) temp_v0_7;
                    } else {
                        var_f2 = 2.0f * (f32) ((temp_v0_7 & 1) | ((u32) temp_v0_7 >> 1));
                    }
                    temp_f6 = (D_002E71A0 - var_f1_4) / (var_f1_5 - var_f2);
                    var_v1_2 = spC + 4;
                    if (((M2C_FIELD(sp8, f32 *, 4) * M2C_FIELD(spC, f32 *, 4)) + (M2C_FIELD(sp8, f32 *, 8) * M2C_FIELD(spC, f32 *, 8)) + (M2C_FIELD(sp8, f32 *, 0xC) * M2C_FIELD(spC, f32 *, 0xC)) + (M2C_FIELD(sp8, f32 *, 0x10) * M2C_FIELD(spC, f32 *, 0x10))) >= 0.0f) {
                        var_a1_2 = arg1;
                        var_v0_3 = sp8 + 4;
                        var_a0_2 = 3;
                        do {
                            temp_f1_2 = *var_v0_3;
                            var_a0_2 -= 1;
                            temp_f0_2 = *var_v1_2;
                            var_v0_3 += 4;
                            var_v1_2 += 4;
                            *var_a1_2 = ((1.0f - temp_f6) * M2C_BITWISE(f32, temp_f1_2)) + (temp_f6 * M2C_BITWISE(f32, temp_f0_2));
                            var_a1_2 += 4;
                        } while (var_a0_2 >= 0);
                    } else {
                        var_a1_3 = arg1;
                        var_v0_4 = sp8 + 4;
                        var_a0_3 = 3;
                        do {
                            temp_f1_3 = *var_v0_4;
                            var_a0_3 -= 1;
                            temp_f0_3 = *var_v1_2;
                            var_v0_4 += 4;
                            var_v1_2 += 4;
                            *var_a1_3 = ((1.0f - temp_f6) * M2C_BITWISE(f32, temp_f1_3)) - (temp_f6 * M2C_BITWISE(f32, temp_f0_3));
                            var_a1_3 += 4;
                        } while (var_a0_3 >= 0);
                    }
                    goto block_65;
                }
                goto block_63;
            }
            if (arg0 & 2) {
                if (func_00263F60(arg0, &sp10, &sp14) != 0) {
                    temp_v0_8 = *sp10;
                    if (temp_v0_8 >= 0) {
                        var_f1_6 = (f32) temp_v0_8;
                    } else {
                        var_f1_6 = 2.0f * (f32) ((temp_v0_8 & 1) | ((u32) temp_v0_8 >> 1));
                    }
                    temp_v0_9 = *sp14;
                    if (temp_v0_9 >= 0) {
                        var_f1_7 = (f32) temp_v0_9;
                    } else {
                        var_f1_7 = 2.0f * (f32) ((temp_v0_9 & 1) | ((u32) temp_v0_9 >> 1));
                    }
                    temp_v0_10 = *sp10;
                    if (temp_v0_10 >= 0) {
                        var_f0_2 = (f32) temp_v0_10;
                    } else {
                        var_f0_2 = 2.0f * (f32) ((temp_v0_10 & 1) | ((u32) temp_v0_10 >> 1));
                    }
                    var_v0_5 = sp10 + 4;
                    var_a1_4 = arg1;
                    var_v1_3 = sp14 + 4;
                    var_a0_4 = 2;
                    temp_f2_2 = (D_002E71A0 - var_f1_6) / (var_f1_7 - var_f0_2);
                    do {
                        temp_f1_4 = (f32) *var_v0_5;
                        var_a0_4 -= 1;
                        temp_f0_4 = (f32) *var_v1_3;
                        var_v0_5 += 4;
                        var_v1_3 += 4;
                        *var_a1_4 = (s32) (((1.0f - temp_f2_2) * temp_f1_4) + (temp_f2_2 * temp_f0_4));
                        var_a1_4 += 4;
                    } while (var_a0_4 >= 0);
                    goto block_65;
                }
                goto block_63;
            }
            if (arg0 & 0x180) {
                if (func_00263F60(arg0, &sp18, &sp1C) != 0) {
                    temp_v0_11 = M2C_FIELD(sp18, s32 *, 0);
                    if (temp_v0_11 >= 0) {
                        var_f1_8 = (f32) temp_v0_11;
                    } else {
                        var_f1_8 = 2.0f * (f32) ((temp_v0_11 & 1) | ((u32) temp_v0_11 >> 1));
                    }
                    temp_v0_12 = M2C_FIELD(sp1C, s32 *, 0);
                    if (temp_v0_12 >= 0) {
                        var_f0_3 = (f32) temp_v0_12;
                    } else {
                        var_f0_3 = 2.0f * (f32) ((temp_v0_12 & 1) | ((u32) temp_v0_12 >> 1));
                    }
                    temp_v0_13 = M2C_FIELD(sp18, s32 *, 0);
                    if (temp_v0_13 >= 0) {
                        var_f1_9 = (f32) temp_v0_13;
                    } else {
                        var_f1_9 = 2.0f * (f32) ((temp_v0_13 & 1) | ((u32) temp_v0_13 >> 1));
                    }
                    temp_f1_5 = (D_002E71A0 - var_f1_8) / (var_f0_3 - var_f1_9);
                    *arg1 = (s32) (((1.0f - temp_f1_5) * (f32) M2C_FIELD(sp18, s32 *, 4)) + (temp_f1_5 * (f32) M2C_FIELD(sp1C, s32 *, 4)));
                    goto block_65;
                }
                goto block_63;
            }
            scePrintf(STR_003FDCF8, arg0, arg0);
block_65:
            var_v0 = 1;
            /* Duplicate return node #66. Try simplifying control flow for better match */
            return var_v0;
        }
        return var_v0;
    }
block_63:
    return 0;
}
