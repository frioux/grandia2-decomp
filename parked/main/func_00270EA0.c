/* score 9580: a compiling draft from the disc's code, not yet worked on. */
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

void *func_0025DCA8(s16 *, s16 *, s16 *, void *, f32, f32, f32, f32); /* extern */
M2C_UNK func_0025F618(s16 *);                       /* extern */

void *func_00270EA0(s16 *arg0, s32 arg1, s32 arg2, void *arg3, f32 fparg0, f32 fparg1, f32 fparg2, f32 fparg3) {
    s32 sp0;
    f32 temp_f1;
    f32 temp_f1_2;
    f32 temp_f2;
    f32 temp_f4;
    f32 temp_f4_2;
    f32 temp_f6;
    f32 temp_f7;
    f32 temp_f9;
    f32 var_f0;
    f32 var_f24;
    s16 *temp_s2;
    s16 *temp_s7;
    s16 *temp_v1;
    s16 *temp_v1_10;
    s16 *temp_v1_11;
    s16 *temp_v1_12;
    s16 *temp_v1_13;
    s16 *temp_v1_14;
    s16 *temp_v1_15;
    s16 *temp_v1_16;
    s16 *temp_v1_17;
    s16 *temp_v1_18;
    s16 *temp_v1_19;
    s16 *temp_v1_2;
    s16 *temp_v1_3;
    s16 *temp_v1_4;
    s16 *temp_v1_5;
    s16 *temp_v1_6;
    s16 *temp_v1_7;
    s16 *temp_v1_8;
    s16 *temp_v1_9;
    s16 *var_s1;
    s16 *var_s3;
    s16 *var_s5;
    s16 *var_s7;
    s16 *var_v0_2;
    s16 *var_v1;
    s16 var_s4;
    s16 var_v0;
    s32 var_a0;
    s32 var_s2;
    s32 var_s4_2;
    s32 var_s6;
    void *temp_s0;
    void *temp_s0_10;
    void *temp_s0_11;
    void *temp_s0_12;
    void *temp_s0_13;
    void *temp_s0_14;
    void *temp_s0_15;
    void *temp_s0_16;
    void *temp_s0_17;
    void *temp_s0_18;
    void *temp_s0_19;
    void *temp_s0_20;
    void *temp_s0_21;
    void *temp_s0_22;
    void *temp_s0_23;
    void *temp_s0_24;
    void *temp_s0_2;
    void *temp_s0_3;
    void *temp_s0_4;
    void *temp_s0_5;
    void *temp_s0_6;
    void *temp_s0_7;
    void *temp_s0_8;
    void *temp_s0_9;
    void *var_s0;

    var_s7 = arg0;
    var_s5 = var_s7 + 2;
    var_s2 = arg2;
    var_s0 = arg3;
    do {
        var_s4 = *var_s7;
        var_f24 = 1.0f;
        var_s3 = arg1 + (M2C_FIELD(var_s5, s16 *, 0) << 6);
        func_0025F618(var_s3);
        if (var_s4 < 0) {
            var_f24 = -1.0f;
            var_s4 = -var_s4;
        }
        temp_s7 = var_s5 + 4;
        sp0 = var_s2 - 1;
        var_s1 = arg1 + (M2C_FIELD(var_s5, s16 *, 2) << 6);
        var_s4_2 = var_s4 - 2;
        func_0025F618(var_s1);
        var_s6 = 0;
        var_s5 += 6;
        var_v0 = *temp_s7;
loop_4:
        var_s7 = var_s5;
        temp_s2 = arg1 + (var_v0 << 6);
        func_0025F618(temp_s2);
        var_a0 = 0;
        if (!(M2C_FIELD(var_s3, f32 *, 0) <= 1.0f) && !(M2C_FIELD(var_s1, f32 *, 0) <= 1.0f)) {
            if (!(M2C_FIELD(temp_s2, f32 *, 0) <= 1.0f)) {
                temp_f1 = M2C_FIELD(var_s1, f32 *, 8);
                temp_f4 = M2C_FIELD(var_s1, f32 *, 4);
                var_f0 = (((temp_f4 - M2C_FIELD(var_s3, f32 *, 4)) * (M2C_FIELD(temp_s2, f32 *, 8) - temp_f1)) - ((temp_f1 - M2C_FIELD(var_s3, f32 *, 8)) * (M2C_FIELD(temp_s2, f32 *, 4) - temp_f4))) * var_f24;
            } else {
                goto block_9;
            }
        } else {
block_9:
            var_f0 = 1.0f;
            var_a0 = 1;
        }
        if (var_f0 < 0.0f) {
            var_v1 = var_s1 + 4;
            if (var_s6 == 0) {
                temp_v1 = var_s3 + 4;
                var_s6 = 1;
                M2C_FIELD(var_s0, s32 *, 0) = 0xE0000000;
                temp_v1_2 = temp_v1 + 4;
                temp_s0 = var_s0 + 4;
                M2C_FIELD(var_s0, f32 *, 4) = (f32) M2C_FIELD(var_s3, f32 *, 4);
                temp_s0_2 = temp_s0 + 4;
                temp_v1_3 = temp_v1_2 + 4;
                M2C_FIELD(temp_s0, f32 *, 4) = (f32) M2C_FIELD(temp_v1, f32 *, 4);
                temp_s0_3 = temp_s0_2 + 4;
                temp_v1_4 = temp_v1_3 + 4;
                M2C_FIELD(temp_s0_2, f32 *, 4) = (f32) M2C_FIELD(temp_v1_2, f32 *, 4);
                temp_s0_4 = temp_s0_3 + 4;
                temp_v1_5 = temp_v1_4 + 4;
                M2C_FIELD(temp_s0_3, f32 *, 4) = (f32) (fparg0 + M2C_FIELD(temp_v1_3, f32 *, 4));
                temp_s0_5 = temp_s0_4 + 4;
                M2C_FIELD(temp_s0_4, f32 *, 4) = (f32) (fparg1 * M2C_FIELD(temp_v1_4, f32 *, 4));
                temp_s0_6 = temp_s0_5 + 4;
                M2C_FIELD(temp_s0_5, f32 *, 4) = (f32) (fparg2 * M2C_FIELD(temp_v1_5, f32 *, 4));
                M2C_FIELD(temp_s0_6, f32 *, 4) = (f32) (fparg3 * M2C_FIELD((temp_v1_5 + 4), f32 *, 4));
                var_s0 = temp_s0_6 + 4 + 4;
                var_v1 = var_s1 + 4;
            }
            var_s6 += 1;
            M2C_FIELD(var_s0, s32 *, 0) = 0xE0000000;
            temp_v1_6 = var_v1 + 4;
            temp_s0_7 = var_s0 + 4;
            M2C_FIELD(var_s0, f32 *, 4) = (f32) M2C_FIELD(var_v1, f32 *, 0);
            temp_s0_8 = temp_s0_7 + 4;
            temp_v1_7 = temp_v1_6 + 4;
            M2C_FIELD(temp_s0_7, f32 *, 4) = (f32) M2C_FIELD(var_v1, f32 *, 4);
            temp_s0_9 = temp_s0_8 + 4;
            temp_v1_8 = temp_v1_7 + 4;
            M2C_FIELD(temp_s0_8, f32 *, 4) = (f32) M2C_FIELD(temp_v1_6, f32 *, 4);
            temp_s0_10 = temp_s0_9 + 4;
            temp_v1_9 = temp_v1_8 + 4;
            M2C_FIELD(temp_s0_9, f32 *, 4) = (f32) (fparg0 + M2C_FIELD(temp_v1_7, f32 *, 4));
            temp_s0_11 = temp_s0_10 + 4;
            M2C_FIELD(temp_s0_10, f32 *, 4) = (f32) (fparg1 * M2C_FIELD(temp_v1_8, f32 *, 4));
            temp_s0_12 = temp_s0_11 + 4;
            M2C_FIELD(temp_s0_11, f32 *, 4) = (f32) (fparg2 * M2C_FIELD(temp_v1_9, f32 *, 4));
            M2C_FIELD(temp_s0_12, f32 *, 4) = (f32) (fparg3 * M2C_FIELD((temp_v1_9 + 4), f32 *, 4));
            var_s0 = temp_s0_12 + 4 + 4;
            goto block_25;
        }
        temp_v1_10 = var_s1 + 4;
        if (var_s6 != 0) {
            var_s6 = 0;
            M2C_FIELD(var_s0, s32 *, 0) = 0xF0000000;
            temp_v1_11 = temp_v1_10 + 4;
            temp_s0_13 = var_s0 + 4;
            M2C_FIELD(var_s0, f32 *, 4) = (f32) M2C_FIELD(var_s1, f32 *, 4);
            temp_s0_14 = temp_s0_13 + 4;
            temp_v1_12 = temp_v1_11 + 4;
            M2C_FIELD(temp_s0_13, f32 *, 4) = (f32) M2C_FIELD(temp_v1_10, f32 *, 4);
            temp_s0_15 = temp_s0_14 + 4;
            temp_v1_13 = temp_v1_12 + 4;
            M2C_FIELD(temp_s0_14, f32 *, 4) = (f32) M2C_FIELD(temp_v1_11, f32 *, 4);
            temp_s0_16 = temp_s0_15 + 4;
            temp_v1_14 = temp_v1_13 + 4;
            M2C_FIELD(temp_s0_15, f32 *, 4) = (f32) (fparg0 + M2C_FIELD(temp_v1_12, f32 *, 4));
            temp_s0_17 = temp_s0_16 + 4;
            M2C_FIELD(temp_s0_16, f32 *, 4) = (f32) (fparg1 * M2C_FIELD(temp_v1_13, f32 *, 4));
            temp_s0_18 = temp_s0_17 + 4;
            M2C_FIELD(temp_s0_17, f32 *, 4) = (f32) (fparg2 * M2C_FIELD(temp_v1_14, f32 *, 4));
            M2C_FIELD(temp_s0_18, f32 *, 4) = (f32) (fparg3 * M2C_FIELD((temp_v1_14 + 4), f32 *, 4));
            var_s0 = temp_s0_18 + 4 + 4;
        }
        var_v0_2 = var_s5 + 2;
        if (var_a0 != 0) {
            temp_f2 = M2C_FIELD(var_s3, f32 *, 0);
            temp_f7 = M2C_FIELD(var_s1, f32 *, 0);
            if (!(temp_f2 > 1.0f)) {
                if (!(temp_f7 > 1.0f)) {
                    if (M2C_FIELD(temp_s2, f32 *, 0) > 1.0f) {
                        goto block_23;
                    }
                } else {
                    goto block_23;
                }
            } else {
block_23:
                temp_f9 = M2C_FIELD(var_s3, f32 *, 0x24);
                temp_f1_2 = M2C_FIELD(var_s1, f32 *, 0x24);
                temp_f6 = M2C_FIELD(var_s1, f32 *, 0x20);
                temp_f4_2 = M2C_FIELD(var_s3, f32 *, 0x20);
                if ((((M2C_FIELD(temp_s2, f32 *, 0x20) * ((temp_f7 * temp_f9) - (temp_f1_2 * temp_f2))) + (M2C_FIELD(temp_s2, f32 *, 0x24) * ((temp_f6 * temp_f2) - (temp_f7 * temp_f4_2))) + (M2C_FIELD(temp_s2, f32 *, 0) * ((temp_f1_2 * temp_f4_2) - (temp_f6 * temp_f9)))) * var_f24) < 0.0f) {
                    var_s0 = func_0025DCA8(var_s3, var_s1, temp_s2, var_s0, fparg0, fparg1, fparg2, fparg3);
                }
block_25:
                var_v0_2 = var_s5 + 2;
            }
        }
        var_s3 = var_s1;
        var_s5 = var_v0_2;
        var_f24 = -var_f24;
        var_s1 = temp_s2;
        func_0025F618(var_s5);
        var_s4_2 -= 1;
        if (var_s4_2 != 0) {
            var_v0 = *var_s7;
            goto loop_4;
        }
        temp_v1_15 = temp_s2 + 4;
        if (var_s6 != 0) {
            M2C_FIELD(var_s0, s32 *, 0) = 0xF0000000;
            temp_v1_16 = temp_v1_15 + 4;
            temp_s0_19 = var_s0 + 4;
            M2C_FIELD(var_s0, f32 *, 4) = (f32) M2C_FIELD(temp_s2, f32 *, 4);
            temp_s0_20 = temp_s0_19 + 4;
            temp_v1_17 = temp_v1_16 + 4;
            M2C_FIELD(temp_s0_19, f32 *, 4) = (f32) M2C_FIELD(temp_v1_15, f32 *, 4);
            temp_s0_21 = temp_s0_20 + 4;
            temp_v1_18 = temp_v1_17 + 4;
            M2C_FIELD(temp_s0_20, f32 *, 4) = (f32) M2C_FIELD(temp_v1_16, f32 *, 4);
            temp_s0_22 = temp_s0_21 + 4;
            temp_v1_19 = temp_v1_18 + 4;
            M2C_FIELD(temp_s0_21, f32 *, 4) = (f32) (fparg0 + M2C_FIELD(temp_v1_17, f32 *, 4));
            temp_s0_23 = temp_s0_22 + 4;
            M2C_FIELD(temp_s0_22, f32 *, 4) = (f32) (fparg1 * M2C_FIELD(temp_v1_18, f32 *, 4));
            temp_s0_24 = temp_s0_23 + 4;
            M2C_FIELD(temp_s0_23, f32 *, 4) = (f32) (fparg2 * M2C_FIELD(temp_v1_19, f32 *, 4));
            M2C_FIELD(temp_s0_24, f32 *, 4) = (f32) (fparg3 * M2C_FIELD((temp_v1_19 + 4), f32 *, 4));
            var_s0 = temp_s0_24 + 4 + 4;
        }
        var_s2 = sp0;
    } while (var_s2 != 0);
    return var_s0;
}
