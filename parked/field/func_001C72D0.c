/* Score 15268: m2c draft, only repaired until it compiles. Types and control
   flow are not worked out yet. */
#include "common.h"

#define M2C_FIELD(base, type, offset) (*(type)((u8 *)(base) + (offset)))
#define M2C_UNK s32
#define M2C_ERROR(msg) 0
#ifndef NULL
#define NULL 0
#endif

s32 func_001C7298();
M2C_UNK func_001C9288(void *, M2C_UNK, M2C_UNK, M2C_UNK); /* extern */
extern s32 D_0023739C;
extern M2C_UNK D_002373A0;
extern u16 D_002397EC;
extern void *D_0023A358;
extern s32 D_0023A360;
extern u16 *D_0023A3A8;

void func_001C72D0(s32 arg0, M2C_UNK *arg3) {
    s32 sp20;
    s32 sp24;
    u8 sp[0x200];
    s32 sp1C;
    s32 sp70;
    M2C_UNK *var_a3;
    s16 temp_v0_11;
    s16 temp_v0_13;
    s16 temp_v0_15;
    s16 temp_v0_17;
    s16 temp_v0_19;
    s16 temp_v0_21;
    s16 temp_v0_23;
    s16 temp_v0_25;
    s16 temp_v0_27;
    s16 temp_v0_5;
    s16 temp_v0_7;
    s16 temp_v0_9;
    s32 temp_a0;
    s32 temp_a0_2;
    s32 temp_a0_3;
    s32 temp_s3;
    s32 temp_v0;
    s32 temp_v0_2;
    s32 temp_v0_3;
    s32 temp_v1_2;
    s32 temp_v1_3;
    s32 var_s2;
    s32 var_s2_2;
    s32 var_s2_3;
    s32 var_s6;
    s32 var_v0_2;
    s32 var_v1;
    s32 var_v1_3;
    s32 var_v1_4;
    u16 *temp_v0_10;
    u16 *temp_v0_12;
    u16 *temp_v0_14;
    u16 *temp_v0_16;
    u16 *temp_v0_18;
    u16 *temp_v0_20;
    u16 *temp_v0_22;
    u16 *temp_v0_24;
    u16 *temp_v0_26;
    u16 *temp_v0_28;
    u16 *temp_v0_4;
    u16 *temp_v0_6;
    u16 *temp_v0_8;
    u16 *temp_v1;
    u16 *var_a1;
    u16 var_v0;
    u8 *temp_s0;
    u8 *temp_s1;
    u8 *temp_s1_2;
    u8 *var_v1_2;

    var_a3 = arg3;
    temp_s1 = D_0023A358;
    if (D_0023A3A8 != NULL) {
        if ((D_002397EC & 0xF000) != 0xE000) {
            if (arg0 != 0) {
                var_s2 = 0;
                if (D_0023739C > 0) {
                    var_a3 = &D_002373A0;
                    var_v1 = 0 * 4;
                    do {
                        var_s2 += 1;
                        M2C_FIELD(((*(var_v1 + &D_002373A0) * 0x1C) + D_0023A3A8), s8 *, 0x29) = 0;
                        var_v1 = var_s2 * 4;
                    } while (var_s2 < D_0023739C);
                }
            }
            var_a1 = D_0023A3A8;
            if (M2C_FIELD(D_0023A3A8, u16 *, 0) != 0) {
                if (arg0 == 0) {
                    temp_v0 = M2C_FIELD(D_0023A3A8, s32 *, 4);
                    temp_v1 = D_0023A3A8;
                    if (temp_v0 != 0) {
                        var_a1 = func_001C7298((s32) fabsf((f32) temp_v0), var_a1, var_a3);
                        temp_v0_2 = M2C_FIELD(D_0023A3A8, s32 *, 4);
                        if (temp_v0_2 > 0) {
                            M2C_FIELD(temp_s1, s32 *, 4) = (s32) (M2C_FIELD(temp_s1, s32 *, 4) + var_a1);
                            var_v1_2 = (s32)M2C_FIELD(D_0023A3A8, s32 *, 4) - (s32)var_a1;
                            goto block_21;
                        }
                        if (temp_v0_2 < 0) {
                            M2C_FIELD(temp_s1, s32 *, 4) = (s32) ((s32)M2C_FIELD(temp_s1, s32 *, 4) - (s32)var_a1);
                            var_v1_2 = M2C_FIELD(D_0023A3A8, s32 *, 4) + var_a1;
block_21:
                            M2C_FIELD(D_0023A3A8, s32 *, 4) = (s32) var_v1_2;
                        }
                    }
                    temp_v0_3 = M2C_FIELD(temp_v1, s32 *, 8);
                    if (temp_v0_3 != 0) {
                        var_a1 = func_001C7298((s32) fabsf((f32) temp_v0_3), var_a1);
                        M2C_FIELD(temp_s1, s32 *, 8) = (s32) (M2C_FIELD(temp_s1, s32 *, 8) + var_a1);
                        M2C_FIELD(D_0023A3A8, s32 *, 8) = (s32) ((s32)M2C_FIELD(D_0023A3A8, s32 *, 8) - (s32)var_a1);
                    }
                    temp_a0 = M2C_FIELD(temp_v1, s32 *, 0xC);
                    if (temp_a0 != 0) {
                        temp_v0_4 = func_001C7298((s32) fabsf((f32) temp_a0), var_a1);
                        M2C_FIELD(temp_s1, s32 *, 0xC) = (s32) (M2C_FIELD(temp_s1, s32 *, 0xC) + temp_v0_4);
                        M2C_FIELD(D_0023A3A8, s32 *, 0xC) = (s32) ((s32)M2C_FIELD(D_0023A3A8, s32 *, 0xC) - (s32)temp_v0_4);
                    }
                } else {
                    temp_a0_2 = M2C_FIELD(D_0023A3A8, s32 *, 4);
                    if (temp_a0_2 != 0) {
                        M2C_FIELD(temp_s1, s32 *, 4) = (s32) (M2C_FIELD(temp_s1, s32 *, 4) + temp_a0_2);
                        M2C_FIELD(D_0023A3A8, s32 *, 4) = 0;
                    }
                    temp_v1_2 = M2C_FIELD(var_a1, s32 *, 8);
                    if (temp_v1_2 != 0) {
                        M2C_FIELD(temp_s1, s32 *, 8) = (s32) (M2C_FIELD(temp_s1, s32 *, 8) + temp_v1_2);
                        M2C_FIELD(var_a1, s32 *, 8) = 0;
                    }
                    temp_v1_3 = M2C_FIELD(var_a1, s32 *, 0xC);
                    if (temp_v1_3 != 0) {
                        M2C_FIELD(temp_s1, s32 *, 0xC) = (s32) (M2C_FIELD(temp_s1, s32 *, 0xC) + temp_v1_3);
                        M2C_FIELD(var_a1, s32 *, 0xC) = 0;
                    }
                }
                if ((s32) M2C_FIELD(temp_s1, s32 *, 4) > 0x98967F) {
                    M2C_FIELD(temp_s1, s32 *, 4) = (s32)0x98967F;
                    M2C_FIELD(D_0023A3A8, s32 *, 4) = 0;
                }
                if ((s32) M2C_FIELD(temp_s1, s32 *, 8) > 0x1869F) {
                    M2C_FIELD(temp_s1, s32 *, 8) = (s32)0x1869F;
                    M2C_FIELD(D_0023A3A8, s32 *, 8) = 0;
                }
                if (M2C_FIELD(temp_s1, s32 *, 0xC) > 0x1869F) {
                    M2C_FIELD(temp_s1, s32 *, 0xC) = 0x1869F;
                    M2C_FIELD(D_0023A3A8, s32 *, 0xC) = 0;
                }
                if ((M2C_FIELD(D_0023A3A8, s32 *, 4) != 0) || (M2C_FIELD(D_0023A3A8, s32 *, 8) != 0) || (M2C_FIELD(D_0023A3A8, s32 *, 0xC) != 0)) {
                    var_v0 = M2C_FIELD(D_0023A3A8, u16 *, 0) | 0x80;
                } else {
                    var_v0 = M2C_FIELD(D_0023A3A8, u16 *, 0) & 0xFF7F;
                }
                M2C_FIELD(D_0023A3A8, u16 *, 0) = var_v0;
                if (M2C_FIELD(D_0023A3A8, u16 *, 0) & 0x7F) {
                    var_s2_2 = 0;
                    var_s6 = D_0023739C;
                    if (var_s6 > 0) {
                        var_v1_3 = 0 * 4;
                        do {
                            temp_a0_3 = *(var_v1_3 + &D_002373A0);
                            *((s32 *)&sp70 + var_v1_3) = temp_a0_3;
                            if (temp_a0_3 == 3) {
                                var_s6 += 1;
                                ((s32 *)&sp70)[D_0023739C] = 6;
                            }
                            var_s2_2 += 1;
                            var_v1_3 = var_s2_2 * 4;
                        } while (var_s2_2 < D_0023739C);
                    }
                    var_s2_3 = 0;
                    if (var_s6 > 0) {
                        var_v0_2 = 0 * 4;
                        do {
                            temp_s3 = *((s32 *)&sp70 + var_v0_2);
                            temp_s1_2 = D_0023A360 + (temp_s3 * 0x6C);
                            temp_s0 = D_0023A3A8 + ((temp_s3 * 0x1C) + 0x10);
                            if (arg0 != 0) {
                                if (M2C_FIELD(temp_s0, s16 *, 0xC) != 0) {
                                    M2C_FIELD(temp_s1_2, u16 *, 0x28) = (u16) (M2C_FIELD(temp_s1_2, u16 *, 0x28) + (u16) M2C_FIELD(temp_s0, s16 *, 0xC));
                                    M2C_FIELD(temp_s0, s16 *, 0xC) = 0;
                                }
                                if (M2C_FIELD(temp_s0, s16 *, 0xE) != 0) {
                                    M2C_FIELD(temp_s1_2, u16 *, 0x2A) = (u16) (M2C_FIELD(temp_s1_2, u16 *, 0x2A) + (u16) M2C_FIELD(temp_s0, s16 *, 0xE));
                                    M2C_FIELD(temp_s0, s16 *, 0xE) = 0;
                                }
                                if (M2C_FIELD(temp_s0, s16 *, 0x10) != 0) {
                                    M2C_FIELD(temp_s1_2, u16 *, 0x2C) = (u16) (M2C_FIELD(temp_s1_2, u16 *, 0x2C) + (u16) M2C_FIELD(temp_s0, s16 *, 0x10));
                                    M2C_FIELD(temp_s0, s16 *, 0x10) = 0;
                                }
                                if (M2C_FIELD(temp_s0, s16 *, 0x12) != 0) {
                                    M2C_FIELD(temp_s1_2, u16 *, 0x2E) = (u16) (M2C_FIELD(temp_s1_2, u16 *, 0x2E) + (u16) M2C_FIELD(temp_s0, s16 *, 0x12));
                                    M2C_FIELD(temp_s0, s16 *, 0x12) = 0;
                                }
                                if (M2C_FIELD(temp_s0, s16 *, 0x14) != 0) {
                                    M2C_FIELD(temp_s1_2, u16 *, 0x30) = (u16) (M2C_FIELD(temp_s1_2, u16 *, 0x30) + (u16) M2C_FIELD(temp_s0, s16 *, 0x14));
                                    M2C_FIELD(temp_s0, s16 *, 0x14) = 0;
                                }
                                if (M2C_FIELD(temp_s0, s16 *, 0x16) != 0) {
                                    M2C_FIELD(temp_s1_2, u16 *, 0x32) = (u16) (M2C_FIELD(temp_s1_2, u16 *, 0x32) + (u16) M2C_FIELD(temp_s0, s16 *, 0x16));
                                    M2C_FIELD(temp_s0, s16 *, 0x16) = 0;
                                }
                                if (M2C_FIELD(temp_s0, s16 *, 0) != 0) {
                                    M2C_FIELD(temp_s1_2, u16 *, 0x1C) = (u16) (M2C_FIELD(temp_s1_2, u16 *, 0x1C) + (u16) M2C_FIELD(temp_s0, s16 *, 0));
                                    M2C_FIELD(temp_s0, s16 *, 0) = 0;
                                }
                                if (M2C_FIELD(temp_s0, s16 *, 2) != 0) {
                                    M2C_FIELD(temp_s1_2, u16 *, 0x20) = (u16) (M2C_FIELD(temp_s1_2, u16 *, 0x20) + (u16) M2C_FIELD(temp_s0, s16 *, 2));
                                    M2C_FIELD(temp_s0, s16 *, 2) = 0;
                                }
                                if (M2C_FIELD(temp_s0, s16 *, 4) != 0) {
                                    M2C_FIELD(temp_s1_2, u16 *, 0x24) = (u16) (M2C_FIELD(temp_s1_2, u16 *, 0x24) + (u16) M2C_FIELD(temp_s0, s16 *, 4));
                                    M2C_FIELD(temp_s0, s16 *, 4) = 0;
                                }
                                if (!(M2C_FIELD(temp_s1_2, u8 *, 0x67) & 0x80)) {
                                    if (M2C_FIELD(temp_s0, s16 *, 6) != 0) {
                                        M2C_FIELD(temp_s1_2, u16 *, 0x1E) = (u16) (M2C_FIELD(temp_s1_2, u16 *, 0x1E) + (u16) M2C_FIELD(temp_s0, s16 *, 6));
                                        M2C_FIELD(temp_s0, s16 *, 6) = 0;
                                    }
                                    if (M2C_FIELD(temp_s0, s16 *, 8) != 0) {
                                        M2C_FIELD(temp_s1_2, u16 *, 0x22) = (u16) (M2C_FIELD(temp_s1_2, u16 *, 0x22) + (u16) M2C_FIELD(temp_s0, s16 *, 8));
                                        M2C_FIELD(temp_s0, s16 *, 8) = 0;
                                    }
                                    if (M2C_FIELD(temp_s0, s16 *, 0xA) != 0) {
                                        M2C_FIELD(temp_s1_2, u16 *, 0x26) = (u16) (M2C_FIELD(temp_s1_2, u16 *, 0x26) + (u16) M2C_FIELD(temp_s0, s16 *, 0xA));
                                        M2C_FIELD(temp_s0, s16 *, 0xA) = 0;
                                    }
                                }
                                M2C_FIELD(D_0023A3A8, u16 *, 0) &= ~(1 << temp_s3);
                            } else {
                                temp_v0_5 = M2C_FIELD(temp_s0, s16 *, 0xC);
                                if (temp_v0_5 != 0) {
                                    temp_v0_6 = func_001C7298((s32) fabsf((f32) temp_v0_5));
                                    M2C_FIELD(temp_s1_2, u16 *, 0x28) = (u16) (M2C_FIELD(temp_s1_2, u16 *, 0x28) + temp_v0_6);
                                    M2C_FIELD(temp_s0, s16 *, 0xC) = (s16) ((u16) M2C_FIELD(temp_s0, s16 *, 0xC) - (s32)temp_v0_6);
                                }
                                temp_v0_7 = M2C_FIELD(temp_s0, s16 *, 0xE);
                                if (temp_v0_7 != 0) {
                                    temp_v0_8 = func_001C7298((s32) fabsf((f32) temp_v0_7));
                                    M2C_FIELD(temp_s1_2, u16 *, 0x2A) = (u16) (M2C_FIELD(temp_s1_2, u16 *, 0x2A) + temp_v0_8);
                                    M2C_FIELD(temp_s0, s16 *, 0xE) = (s16) ((u16) M2C_FIELD(temp_s0, s16 *, 0xE) - (s32)temp_v0_8);
                                }
                                temp_v0_9 = M2C_FIELD(temp_s0, s16 *, 0x10);
                                if (temp_v0_9 != 0) {
                                    temp_v0_10 = func_001C7298((s32) fabsf((f32) temp_v0_9));
                                    M2C_FIELD(temp_s1_2, u16 *, 0x2C) = (u16) (M2C_FIELD(temp_s1_2, u16 *, 0x2C) + temp_v0_10);
                                    M2C_FIELD(temp_s0, s16 *, 0x10) = (s16) ((u16) M2C_FIELD(temp_s0, s16 *, 0x10) - (s32)temp_v0_10);
                                }
                                temp_v0_11 = M2C_FIELD(temp_s0, s16 *, 0x12);
                                if (temp_v0_11 != 0) {
                                    temp_v0_12 = func_001C7298((s32) fabsf((f32) temp_v0_11));
                                    M2C_FIELD(temp_s1_2, u16 *, 0x2E) = (u16) (M2C_FIELD(temp_s1_2, u16 *, 0x2E) + temp_v0_12);
                                    M2C_FIELD(temp_s0, s16 *, 0x12) = (s16) ((u16) M2C_FIELD(temp_s0, s16 *, 0x12) - (s32)temp_v0_12);
                                }
                                temp_v0_13 = M2C_FIELD(temp_s0, s16 *, 0x14);
                                if (temp_v0_13 != 0) {
                                    temp_v0_14 = func_001C7298((s32) fabsf((f32) temp_v0_13));
                                    M2C_FIELD(temp_s1_2, u16 *, 0x30) = (u16) (M2C_FIELD(temp_s1_2, u16 *, 0x30) + temp_v0_14);
                                    M2C_FIELD(temp_s0, s16 *, 0x14) = (s16) ((u16) M2C_FIELD(temp_s0, s16 *, 0x14) - (s32)temp_v0_14);
                                }
                                temp_v0_15 = M2C_FIELD(temp_s0, s16 *, 0x16);
                                if (temp_v0_15 != 0) {
                                    temp_v0_16 = func_001C7298((s32) fabsf((f32) temp_v0_15));
                                    M2C_FIELD(temp_s1_2, u16 *, 0x32) = (u16) (M2C_FIELD(temp_s1_2, u16 *, 0x32) + temp_v0_16);
                                    M2C_FIELD(temp_s0, s16 *, 0x16) = (s16) ((u16) M2C_FIELD(temp_s0, s16 *, 0x16) - (s32)temp_v0_16);
                                }
                                temp_v0_17 = M2C_FIELD(temp_s0, s16 *, 0);
                                if (temp_v0_17 != 0) {
                                    temp_v0_18 = func_001C7298((s32) fabsf((f32) temp_v0_17));
                                    M2C_FIELD(temp_s1_2, u16 *, 0x1C) = (u16) (M2C_FIELD(temp_s1_2, u16 *, 0x1C) + temp_v0_18);
                                    M2C_FIELD(temp_s0, s16 *, 0) = (s16) ((u16) M2C_FIELD(temp_s0, s16 *, 0) - (s32)temp_v0_18);
                                }
                                temp_v0_19 = M2C_FIELD(temp_s0, s16 *, 2);
                                if (temp_v0_19 != 0) {
                                    temp_v0_20 = func_001C7298((s32) fabsf((f32) temp_v0_19));
                                    M2C_FIELD(temp_s1_2, u16 *, 0x20) = (u16) (M2C_FIELD(temp_s1_2, u16 *, 0x20) + temp_v0_20);
                                    M2C_FIELD(temp_s0, s16 *, 2) = (s16) ((u16) M2C_FIELD(temp_s0, s16 *, 2) - (s32)temp_v0_20);
                                }
                                temp_v0_21 = M2C_FIELD(temp_s0, s16 *, 4);
                                if (temp_v0_21 != 0) {
                                    temp_v0_22 = func_001C7298((s32) fabsf((f32) temp_v0_21));
                                    M2C_FIELD(temp_s1_2, u16 *, 0x24) = (u16) (M2C_FIELD(temp_s1_2, u16 *, 0x24) + temp_v0_22);
                                    M2C_FIELD(temp_s0, s16 *, 4) = (s16) ((u16) M2C_FIELD(temp_s0, s16 *, 4) - (s32)temp_v0_22);
                                }
                                if (!(M2C_FIELD(temp_s1_2, u8 *, 0x67) & 0x80)) {
                                    temp_v0_23 = M2C_FIELD(temp_s0, s16 *, 6);
                                    if (temp_v0_23 != 0) {
                                        temp_v0_24 = func_001C7298((s32) fabsf((f32) temp_v0_23));
                                        M2C_FIELD(temp_s1_2, u16 *, 0x1E) = (u16) (M2C_FIELD(temp_s1_2, u16 *, 0x1E) + temp_v0_24);
                                        M2C_FIELD(temp_s0, s16 *, 6) = (s16) ((u16) M2C_FIELD(temp_s0, s16 *, 6) - (s32)temp_v0_24);
                                    }
                                    temp_v0_25 = M2C_FIELD(temp_s0, s16 *, 8);
                                    if (temp_v0_25 != 0) {
                                        temp_v0_26 = func_001C7298((s32) fabsf((f32) temp_v0_25));
                                        M2C_FIELD(temp_s1_2, u16 *, 0x22) = (u16) (M2C_FIELD(temp_s1_2, u16 *, 0x22) + temp_v0_26);
                                        M2C_FIELD(temp_s0, s16 *, 8) = (s16) ((u16) M2C_FIELD(temp_s0, s16 *, 8) - (s32)temp_v0_26);
                                    }
                                    temp_v0_27 = M2C_FIELD(temp_s0, s16 *, 0xA);
                                    if (temp_v0_27 != 0) {
                                        temp_v0_28 = func_001C7298((s32) fabsf((f32) temp_v0_27));
                                        M2C_FIELD(temp_s1_2, u16 *, 0x26) = (u16) (M2C_FIELD(temp_s1_2, u16 *, 0x26) + temp_v0_28);
                                        M2C_FIELD(temp_s0, s16 *, 0xA) = (s16) ((u16) M2C_FIELD(temp_s0, s16 *, 0xA) - (s32)temp_v0_28);
                                    }
                                }
                            }
                            if ((s16) M2C_FIELD(temp_s1_2, u16 *, 0x28) >= 0x3E8) {
                                M2C_FIELD(temp_s1_2, u16 *, 0x28) = 0x3E7U;
                                M2C_FIELD(temp_s0, s16 *, 0xC) = 0;
                            }
                            if ((s16) M2C_FIELD(temp_s1_2, u16 *, 0x2A) >= 0x3E8) {
                                M2C_FIELD(temp_s1_2, u16 *, 0x2A) = 0x3E7U;
                                M2C_FIELD(temp_s0, s16 *, 0xE) = 0;
                            }
                            if ((s16) M2C_FIELD(temp_s1_2, u16 *, 0x2C) >= 0x3E8) {
                                M2C_FIELD(temp_s1_2, u16 *, 0x2C) = 0x3E7U;
                                M2C_FIELD(temp_s0, s16 *, 0x10) = 0;
                            }
                            if ((s16) M2C_FIELD(temp_s1_2, u16 *, 0x2E) >= 0x3E8) {
                                M2C_FIELD(temp_s1_2, u16 *, 0x2E) = 0x3E7U;
                                M2C_FIELD(temp_s0, s16 *, 0x12) = 0;
                            }
                            if ((s16) M2C_FIELD(temp_s1_2, u16 *, 0x30) >= 0x3E8) {
                                M2C_FIELD(temp_s1_2, u16 *, 0x30) = 0x3E7U;
                                M2C_FIELD(temp_s0, s16 *, 0x14) = 0;
                            }
                            if ((s16) M2C_FIELD(temp_s1_2, u16 *, 0x32) >= 0x3E8) {
                                M2C_FIELD(temp_s1_2, u16 *, 0x32) = 0x3E7U;
                                M2C_FIELD(temp_s0, s16 *, 0x16) = 0;
                            }
                            if ((s16) M2C_FIELD(temp_s1_2, u16 *, 0x1C) >= 0x2710) {
                                M2C_FIELD(temp_s1_2, u16 *, 0x1C) = 0x270FU;
                                M2C_FIELD(temp_s0, s16 *, 0) = 0;
                            }
                            if ((s16) M2C_FIELD(temp_s1_2, u16 *, 0x20) >= 0x3E8) {
                                M2C_FIELD(temp_s1_2, u16 *, 0x20) = 0x3E7U;
                                M2C_FIELD(temp_s0, s16 *, 2) = 0;
                            }
                            if ((s16) M2C_FIELD(temp_s1_2, u16 *, 0x24) >= 0x3E8) {
                                M2C_FIELD(temp_s1_2, u16 *, 0x24) = 0x3E7U;
                                M2C_FIELD(temp_s0, s16 *, 4) = 0;
                            }
                            if ((s16) M2C_FIELD(temp_s1_2, u16 *, 0x1E) >= 0x2710) {
                                M2C_FIELD(temp_s1_2, u16 *, 0x1E) = 0x270FU;
                                M2C_FIELD(temp_s0, s16 *, 6) = 0;
                            }
                            if ((s16) M2C_FIELD(temp_s1_2, u16 *, 0x22) >= 0x3E8) {
                                M2C_FIELD(temp_s1_2, u16 *, 0x22) = 0x3E7U;
                                M2C_FIELD(temp_s0, s16 *, 8) = 0;
                            }
                            if ((s16) M2C_FIELD(temp_s1_2, u16 *, 0x26) >= 0x3E8) {
                                M2C_FIELD(temp_s1_2, u16 *, 0x26) = 0x3E7U;
                                M2C_FIELD(temp_s0, s16 *, 0xA) = 0;
                            }
                            (*(M2C_UNK (**)(void *, void *, M2C_UNK))0x1019A0)(sp, temp_s1_2, 0x6C);
                            func_001C9288(sp, 0, 0, 0);
                            if (sp1C < (s16) M2C_FIELD(temp_s1_2, u16 *, 0x1E)) {
                                M2C_FIELD(temp_s1_2, u16 *, 0x1E) = (u16) sp1C;
                                M2C_FIELD(temp_s0, s16 *, 6) = 0;
                            }
                            if (sp20 < (s16) M2C_FIELD(temp_s1_2, u16 *, 0x22)) {
                                M2C_FIELD(temp_s1_2, u16 *, 0x22) = (u16) sp20;
                                M2C_FIELD(temp_s0, s16 *, 8) = 0;
                            }
                            if (sp24 < (s16) M2C_FIELD(temp_s1_2, u16 *, 0x26)) {
                                M2C_FIELD(temp_s1_2, u16 *, 0x26) = (u16) sp24;
                                M2C_FIELD(temp_s0, s16 *, 0xA) = 0;
                            }
                            if (M2C_FIELD(temp_s0, s16 *, 0xC) == 0) {
                                if (M2C_FIELD(temp_s0, s16 *, 0xE) == 0) {
                                    var_v1_4 = 1 << temp_s3;
                                    if (M2C_FIELD(temp_s0, s16 *, 0x10) == 0) {
                                        if ((M2C_FIELD(temp_s0, s16 *, 0x12) == 0) && (M2C_FIELD(temp_s0, s16 *, 0x14) == 0) && (M2C_FIELD(temp_s0, s16 *, 0x16) == 0) && (M2C_FIELD(temp_s0, s16 *, 0) == 0) && (M2C_FIELD(temp_s0, s16 *, 2) == 0)) {
                                            if ((M2C_FIELD(temp_s0, s16 *, 4) == 0) && (M2C_FIELD(temp_s0, s16 *, 6) == 0) && (M2C_FIELD(temp_s0, s16 *, 8) == 0)) {
                                                if (M2C_FIELD(temp_s0, s16 *, 0xA) != 0) {
                                                    goto block_140;
                                                }
                                                M2C_FIELD(D_0023A3A8, u16 *, 0) &= ~(1 << temp_s3);
                                            } else {
                                                goto block_141;
                                            }
                                        } else {
                                            goto block_140;
                                        }
                                    } else {
                                        goto block_142;
                                    }
                                } else {
                                    goto block_141;
                                }
                            } else {
block_140:
block_141:
                                var_v1_4 = 1 << temp_s3;
block_142:
                                M2C_FIELD(D_0023A3A8, u16 *, 0) |= var_v1_4;
                            }
                            var_s2_3 += 1;
                            var_v0_2 = var_s2_3 * 4;
                        } while (var_s2_3 < var_s6);
                    }
                }
            }
        }
    }
}
