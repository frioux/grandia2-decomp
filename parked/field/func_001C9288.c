/* Score 16914: m2c draft, only repaired until it compiles. Types and control
   flow are not worked out yet. */
#include "common.h"

#define M2C_FIELD(base, type, offset) (*(type)((u8 *)(base) + (offset)))
#define M2C_UNK s32
#define M2C_ERROR(msg) 0
#ifndef NULL
#define NULL 0
#endif

extern s32 D_0023A368;
extern s32 D_0023A378;
extern s32 D_0023A384;

void *func_001C9288(u8 *arg0, s16 arg1, s16 arg2, s16 arg3) {
    f32 temp_f2;
    f32 temp_f3;
    f32 var_f2;
    f32 var_f3;
    s16 temp_a1;
    s16 temp_t7;
    s16 temp_t8;
    s16 temp_t9;
    s16 temp_v1;
    s16 var_a2;
    s16 var_a3;
    s16 var_t7;
    s16 var_t8;
    s16 var_t9;
    s32 temp_a0;
    s32 temp_a2;
    s32 temp_f0;
    s32 temp_f0_10;
    s32 temp_f0_11;
    s32 temp_f0_12;
    s32 temp_f0_13;
    s32 temp_f0_14;
    s32 temp_f0_2;
    s32 temp_f0_3;
    s32 temp_f0_4;
    s32 temp_f0_5;
    s32 temp_f0_6;
    s32 temp_f0_7;
    s32 temp_f0_8;
    s32 temp_f0_9;
    s32 temp_t2;
    s32 var_a3_2;
    s32 var_t3;
    s32 var_t4;
    s32 var_v0_2;
    s32 var_v0_3;
    s32 var_v0_4;
    s32 var_v0_5;
    s32 var_v0_6;
    s32 var_v0_7;
    s8 *temp_s3;
    s8 *temp_t6;
    s8 *var_v0;
    s8 temp_s2;
    s8 temp_v0_2;
    u16 var_s0;
    u16 var_s1;
    u16 var_t0;
    u8 temp_s6;
    u8 *temp_t5;
    u8 *temp_v0;

    temp_s2 = M2C_ERROR(/* Read from unset register $t0 */);
    var_a2 = arg2;
    var_a3 = arg3;
    var_t7 = M2C_FIELD(arg0, s16 *, 0x1C);
    var_t8 = M2C_FIELD(arg0, s16 *, 0x20);
    var_t9 = M2C_FIELD(arg0, s16 *, 0x24);
    if (temp_s2 == 0) {
        if (M2C_FIELD(((M2C_FIELD((D_0023A368 + M2C_FIELD(((var_a2 * 0x50) + D_0023A368), s32 *, 0x44)), u8 *, 0x1A) * 0x18) + D_0023A378 + (var_a3 * 4)), s8 *, 1) == 0) {
            var_a3 = 0;
            var_a2 = 0;
        }
    }
    temp_v0 = arg0 + arg1;
    if (temp_s2 != 3) {
        M2C_FIELD(temp_v0, s8 *, 0x4D) = (s8) var_a2;
        M2C_FIELD(temp_v0, s8 *, 0x53) = (s8) var_a3;
    }
    var_t3 = 0;
    temp_s6 = (u8) M2C_FIELD(arg0, s8 *, 0x4C);
    if (M2C_FIELD(arg0, s8 *, 0x4C) > 0) {
        var_t0 = M2C_FIELD(arg0, u16 *, 0x1E);
        temp_s3 = arg0 + 0x4D;
        var_s0 = M2C_FIELD(arg0, u16 *, 0x22);
        var_s1 = M2C_FIELD(arg0, u16 *, 0x26);
        var_v0 = temp_s3;
        do {
            temp_v0_2 = *var_v0;
            if (temp_v0_2 != 0) {
                temp_t6 = arg0 + 0x53 + var_t3;
                temp_a0 = *temp_t6 * 4;
                var_f3 = 100.0f;
                var_t4 = 0;
                var_f2 = 100.0f;
                temp_t2 = D_0023A378 + (M2C_FIELD((D_0023A368 + M2C_FIELD((D_0023A368 + (temp_v0_2 * 0x50)), s32 *, 0x44)), u8 *, 0x1A) * 0x18);
                temp_a2 = temp_t2 + 1;
                temp_t5 = D_0023A384 + (*(s32 *)(temp_t2 + temp_a0) * 0x68);
                if ((*(s32 *)(temp_a2 + temp_a0) - 1) > 0) {
                    var_a3_2 = var_t3 + 1;
                    do {
                        var_t4 += 1;
                        var_f2 *= 2.0f;
                        var_f3 += (f32) (s16) M2C_FIELD(temp_t5, u16 *, 0x3E);
                    } while (var_t4 < (*(s32 *)(temp_a2 + (*temp_t6 * 4)) - 1));
                } else {
                    var_a3_2 = var_t3 + 1;
                }
                temp_f2 = var_f2 / 100.0f;
                temp_f3 = var_f3 / 100.0f;
                if (temp_s2 == 1) {
                    if ((s16) M2C_FIELD(temp_t5, u16 *, 0x14) != 0) {
                        var_t7 = (s16) (s32) ((f32) var_t7 + ((f32) (s16) M2C_FIELD(temp_t5, u16 *, 0x14) * temp_f2));
                    }
                    temp_a1 = M2C_FIELD(temp_t5, s16 *, 0x16);
                    temp_t7 = (var_t7 <= -1) ? 0 : var_t7;
                    var_t7 = (temp_t7 >= 0x2710) ? 0x270F : temp_t7;
                    if (temp_a1 != 0) {
                        var_t8 = (s16) (s32) ((f32) var_t8 + ((f32) temp_a1 * temp_f3));
                    }
                    temp_t8 = (var_t8 <= -1) ? 0 : var_t8;
                    temp_v1 = M2C_FIELD(temp_t5, s16 *, 0x18);
                    var_t8 = (temp_t8 >= 0x3E8) ? 0x3E7 : temp_t8;
                    if (temp_v1 != 0) {
                        var_t9 = (s16) (s32) ((f32) var_t9 + ((f32) temp_v1 * temp_f3));
                    }
                    temp_t9 = (var_t9 <= -1) ? 0 : var_t9;
                    var_t9 = (temp_t9 >= 0x3E8) ? 0x3E7 : temp_t9;
                    goto block_79;
                }
                temp_f0 = (s32) ((f32) M2C_FIELD(arg0, s16 *, 0x1C) + ((f32) (s16) M2C_FIELD(temp_t5, u16 *, 0x14) * temp_f2));
                M2C_FIELD(arg0, s16 *, 0x1C) = (s16) temp_f0;
                if (temp_f0 & 0x8000) {
                    M2C_FIELD(arg0, s16 *, 0x1C) = 0;
                }
                if (M2C_FIELD(arg0, s16 *, 0x1C) >= 0x2710) {
                    M2C_FIELD(arg0, s16 *, 0x1C) = 0x270F;
                }
                temp_f0_2 = (s32) ((f32) M2C_FIELD(arg0, s16 *, 0x20) + ((f32) M2C_FIELD(temp_t5, s16 *, 0x16) * temp_f3));
                M2C_FIELD(arg0, s16 *, 0x20) = (s16) temp_f0_2;
                if (temp_f0_2 & 0x8000) {
                    M2C_FIELD(arg0, s16 *, 0x20) = 0;
                }
                if (M2C_FIELD(arg0, s16 *, 0x20) >= 0x3E8) {
                    M2C_FIELD(arg0, s16 *, 0x20) = 0x3E7;
                }
                temp_f0_3 = (s32) ((f32) M2C_FIELD(arg0, s16 *, 0x24) + ((f32) M2C_FIELD(temp_t5, s16 *, 0x18) * temp_f3));
                M2C_FIELD(arg0, s16 *, 0x24) = (s16) temp_f0_3;
                if (temp_f0_3 & 0x8000) {
                    M2C_FIELD(arg0, s16 *, 0x24) = 0;
                }
                if (M2C_FIELD(arg0, s16 *, 0x24) >= 0x3E8) {
                    M2C_FIELD(arg0, s16 *, 0x24) = 0x3E7;
                }
                temp_f0_4 = (s32) ((f32) M2C_FIELD(arg0, s16 *, 0x28) + ((f32) M2C_FIELD(temp_t5, s16 *, 0x1A) * temp_f3));
                M2C_FIELD(arg0, s16 *, 0x28) = (s16) temp_f0_4;
                if (temp_f0_4 & 0x8000) {
                    M2C_FIELD(arg0, s16 *, 0x28) = 0;
                }
                if (M2C_FIELD(arg0, s16 *, 0x28) >= 0x3E8) {
                    M2C_FIELD(arg0, s16 *, 0x28) = 0x3E7;
                }
                temp_f0_5 = (s32) ((f32) M2C_FIELD(arg0, s16 *, 0x2A) + ((f32) M2C_FIELD(temp_t5, s16 *, 0x1C) * temp_f3));
                M2C_FIELD(arg0, s16 *, 0x2A) = (s16) temp_f0_5;
                if (temp_f0_5 & 0x8000) {
                    M2C_FIELD(arg0, s16 *, 0x2A) = 0;
                }
                if (M2C_FIELD(arg0, s16 *, 0x2A) >= 0x3E8) {
                    M2C_FIELD(arg0, s16 *, 0x2A) = 0x3E7;
                }
                temp_f0_6 = (s32) ((f32) M2C_FIELD(arg0, s16 *, 0x2C) + ((f32) M2C_FIELD(temp_t5, s16 *, 0x1E) * temp_f3));
                M2C_FIELD(arg0, s16 *, 0x2C) = (s16) temp_f0_6;
                if (temp_f0_6 & 0x8000) {
                    M2C_FIELD(arg0, s16 *, 0x2C) = 0;
                }
                if (M2C_FIELD(arg0, s16 *, 0x2C) >= 0x3E8) {
                    M2C_FIELD(arg0, s16 *, 0x2C) = 0x3E7;
                }
                temp_f0_7 = (s32) ((f32) M2C_FIELD(arg0, s16 *, 0x2E) + ((f32) M2C_FIELD(temp_t5, s16 *, 0x20) * temp_f3));
                M2C_FIELD(arg0, s16 *, 0x2E) = (s16) temp_f0_7;
                if (temp_f0_7 & 0x8000) {
                    M2C_FIELD(arg0, s16 *, 0x2E) = 0;
                }
                if (M2C_FIELD(arg0, s16 *, 0x2E) >= 0x3E8) {
                    M2C_FIELD(arg0, s16 *, 0x2E) = 0x3E7;
                }
                temp_f0_8 = (s32) ((f32) M2C_FIELD(arg0, s16 *, 0x30) + ((f32) M2C_FIELD(temp_t5, s16 *, 0x22) * temp_f3));
                M2C_FIELD(arg0, s16 *, 0x30) = (s16) temp_f0_8;
                if (temp_f0_8 & 0x8000) {
                    M2C_FIELD(arg0, s16 *, 0x30) = 0;
                }
                if (M2C_FIELD(arg0, s16 *, 0x30) >= 0x3E8) {
                    M2C_FIELD(arg0, s16 *, 0x30) = 0x3E7;
                }
                temp_f0_9 = (s32) ((f32) M2C_FIELD(arg0, s16 *, 0x32) + ((f32) M2C_FIELD(temp_t5, s16 *, 0x24) * temp_f3));
                M2C_FIELD(arg0, s16 *, 0x32) = (s16) temp_f0_9;
                if (temp_f0_9 & 0x8000) {
                    M2C_FIELD(arg0, s16 *, 0x32) = 0;
                }
                if (M2C_FIELD(arg0, s16 *, 0x32) >= 0x3E8) {
                    M2C_FIELD(arg0, s16 *, 0x32) = 0x3E7;
                }
                temp_f0_10 = (s32) ((f32) M2C_FIELD(arg0, s8 *, 0x59) + ((f32) M2C_FIELD(temp_t5, s8 *, 0x26) * temp_f3));
                M2C_FIELD(arg0, s8 *, 0x59) = (s8) temp_f0_10;
                if ((s8) temp_f0_10 < -0xA) {
                    M2C_FIELD(arg0, s8 *, 0x59) = -0xA;
                }
                if (M2C_FIELD(arg0, s8 *, 0x59) >= 0xB) {
                    M2C_FIELD(arg0, s8 *, 0x59) = 0xA;
                }
                temp_f0_11 = (s32) ((f32) M2C_FIELD(arg0, s8 *, 0x5A) + ((f32) M2C_FIELD(temp_t5, s8 *, 0x27) * temp_f3));
                M2C_FIELD(arg0, s8 *, 0x5A) = (s8) temp_f0_11;
                if ((s8) temp_f0_11 < -0xA) {
                    M2C_FIELD(arg0, s8 *, 0x5A) = -0xA;
                }
                if (M2C_FIELD(arg0, s8 *, 0x5A) >= 0xB) {
                    M2C_FIELD(arg0, s8 *, 0x5A) = 0xA;
                }
                temp_f0_12 = (s32) ((f32) M2C_FIELD(arg0, s8 *, 0x5B) + ((f32) M2C_FIELD(temp_t5, s8 *, 0x28) * temp_f3));
                M2C_FIELD(arg0, s8 *, 0x5B) = (s8) temp_f0_12;
                if ((s8) temp_f0_12 < -0xA) {
                    M2C_FIELD(arg0, s8 *, 0x5B) = -0xA;
                }
                if (M2C_FIELD(arg0, s8 *, 0x5B) >= 0xB) {
                    M2C_FIELD(arg0, s8 *, 0x5B) = 0xA;
                }
                temp_f0_13 = (s32) ((f32) M2C_FIELD(arg0, s8 *, 0x5C) + ((f32) M2C_FIELD(temp_t5, s8 *, 0x29) * temp_f3));
                M2C_FIELD(arg0, s8 *, 0x5C) = (s8) temp_f0_13;
                if ((s8) temp_f0_13 < -0xA) {
                    M2C_FIELD(arg0, s8 *, 0x5C) = -0xA;
                }
                if (M2C_FIELD(arg0, s8 *, 0x5C) >= 0xB) {
                    M2C_FIELD(arg0, s8 *, 0x5C) = 0xA;
                }
                temp_f0_14 = (s32) ((f32) M2C_FIELD(arg0, s8 *, 0x5D) + ((f32) M2C_FIELD(temp_t5, s8 *, 0x2A) * temp_f3));
                M2C_FIELD(arg0, s8 *, 0x5D) = (s8) temp_f0_14;
                if ((s8) temp_f0_14 < -0xA) {
                    M2C_FIELD(arg0, s8 *, 0x5D) = -0xA;
                }
                var_v0_2 = temp_s6 << 0x18;
                if (M2C_FIELD(arg0, s8 *, 0x5D) >= 0xB) {
                    M2C_FIELD(arg0, s8 *, 0x5D) = 0xA;
                    goto block_79;
                }
            } else {
                var_a3_2 = var_t3 + 1;
block_79:
                var_v0_2 = temp_s6 << 0x18;
            }
            var_t3 = var_a3_2;
            var_v0 = temp_s3 + var_t3;
        } while (var_t3 < (var_v0_2 >> 0x18));
    } else {
        var_t0 = M2C_FIELD(arg0, u16 *, 0x1E);
        var_s0 = M2C_FIELD(arg0, u16 *, 0x22);
        var_s1 = M2C_FIELD(arg0, u16 *, 0x26);
    }
    var_v0_3 = var_t0 << 0x10;
    if (var_t0 & 0x8000) {
        M2C_FIELD(arg0, u16 *, 0x1E) = 0U;
        var_t0 = 0;
        var_v0_3 = 0 << 0x10;
    }
    var_v0_4 = var_s0 << 0x10;
    if ((var_v0_3 >> 0x10) >= 0x2710) {
        var_t0 = 0x270F;
        M2C_FIELD(arg0, u16 *, 0x1E) = 0x270FU;
        var_v0_4 = var_s0 << 0x10;
    }
    var_v0_5 = var_s0 << 0x10;
    if (var_v0_4 < 0) {
        M2C_FIELD(arg0, u16 *, 0x22) = 0U;
        var_s0 = 0;
        var_v0_5 = 0 << 0x10;
    }
    var_v0_6 = var_s1 << 0x10;
    if ((var_v0_5 >> 0x10) >= 0x3E8) {
        var_s0 = 0x3E7;
        M2C_FIELD(arg0, u16 *, 0x22) = 0x3E7U;
        var_v0_6 = var_s1 << 0x10;
    }
    var_v0_7 = var_s1 << 0x10;
    if (var_v0_6 < 0) {
        M2C_FIELD(arg0, u16 *, 0x26) = 0U;
        var_s1 = 0;
        var_v0_7 = 0 << 0x10;
    }
    if ((var_v0_7 >> 0x10) >= 0x3E8) {
        var_s1 = 0x3E7;
        M2C_FIELD(arg0, u16 *, 0x26) = 0x3E7U;
    }
    if (temp_s2 == 1) {
        if (var_t7 < (s16) var_t0) {
            M2C_FIELD(arg0, u16 *, 0x1E) = (u16) var_t7;
        }
        if (var_t8 < (s16) var_s0) {
            M2C_FIELD(arg0, u16 *, 0x22) = (u16) var_t8;
        }
        if (var_t9 < (s16) var_s1) {
            M2C_FIELD(arg0, u16 *, 0x26) = (u16) var_t9;
        }
    } else {
        if (M2C_FIELD(arg0, s16 *, 0x1C) < (s16) var_t0) {
            M2C_FIELD(arg0, u16 *, 0x1E) = (u16) M2C_FIELD(arg0, s16 *, 0x1C);
        }
        if (M2C_FIELD(arg0, s16 *, 0x20) < (s16) var_s0) {
            M2C_FIELD(arg0, u16 *, 0x22) = (u16) M2C_FIELD(arg0, s16 *, 0x20);
        }
        if (M2C_FIELD(arg0, s16 *, 0x24) < (s16) var_s1) {
            M2C_FIELD(arg0, u16 *, 0x26) = (u16) M2C_FIELD(arg0, s16 *, 0x24);
        }
    }
    return arg0;
}
