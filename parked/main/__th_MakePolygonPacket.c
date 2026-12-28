/* score 12365: a compiling draft from the disc's code, not yet worked on. */
#include "common.h"
#pragma oldas

/* A compiling draft: a starting point, not a match. */
#define M2C_UNK s32
#define M2C_UNK8 u8
#define M2C_UNK16 s16
#define M2C_UNK32 s32
#define M2C_UNK64 s64
#define M2C_FIELD(e, t, o) (*(t)((s8 *)(e) + (o)))
#define M2C_ERROR(x) 0
#define M2C_BITWISE(t, e) ((t)(e))

s32 fptoui(f32);                                    /* extern */
s32 func_0025FF88(s32, M2C_UNK *);                  /* extern */
M2C_UNK func_002610E8(M2C_UNK *, s32);              /* extern */
M2C_UNK func_00264210(s32, s32, s32, s32);          /* extern */
s32 func_00265C50();   /* extern */
M2C_UNK func_00273BB8(void *, void *, s32, void *); /* extern */
s32 func_00273E40(void *, M2C_UNK *, void *, s32);  /* extern */
M2C_UNK scePrintf(M2C_UNK *, s32, M2C_UNK);         /* extern */
extern M2C_UNK D_002E6B08;
extern s32 D_002E7184;
extern s32 D_002E7188;
extern u32 njBlendSrcMode;
extern s32 njBlendDstMode;
extern M2C_UNK D_820F80;

void __th_MakePolygonPacket(void *arg0, s32 arg1, s32 arg2, s32 arg3) {
    u8 sp[0x400];
    s32 sp0;
    s32 sp4;
    f32 var_f1;
    f32 var_f21;
    f32 var_f22;
    f32 var_f2;
    f32 var_f3;
    s32 temp_a2;
    s32 temp_a3;
    s32 temp_a3_3;
    s32 temp_s1;
    s32 temp_s3;
    s32 temp_t0;
    s32 temp_t1;
    s32 temp_v0;
    s32 temp_v0_9;
    s32 temp_v1_5;
    s32 var_a0;
    s64 var_a0_2;
    s32 var_a0_3;
    s32 var_a2;
    s32 var_a3;
    s32 var_s3;
    s32 var_s4;
    s32 var_t0;
    s32 var_v1;
    s64 *temp_v1_2;
    s64 temp_v0_3;
    s64 var_s2;
    u8 temp_a2_2;
    u32 temp_t2;
    u32 var_a1;
    u32 var_a2_2;
    void *temp_a1;
    void *temp_a3_2;
    void *temp_s0;
    void *temp_v0_2;
    void *temp_v0_4;
    void *temp_v0_5;
    void *temp_v0_6;
    void *temp_v0_7;
    void *temp_v0_8;
    void *temp_v1;
    void *temp_v1_3;
    void *temp_v1_4;

    temp_t1 = (arg3 >> 0x18) & 0xF;
    temp_t2 = (u32) arg3 >> 0x1C;
    temp_s1 = M2C_ERROR(0);
    var_s4 = 0;
    temp_s3 = (arg3 >> 1) & 1;
    sp4 = 1;
    temp_a3 = (arg3 >> 0xA) & 1;
    sp0 = 0;
    if (temp_t2 == njBlendSrcMode) {
        if (temp_t1 != njBlendDstMode) {
            goto block_4;
        }
    } else {
block_4:
        njBlendSrcMode = temp_t2;
        njBlendDstMode = temp_t1;
    }
    if (arg0 != NULL) {
        if (arg0 != *(void **)0x8459D4) {
            *(void **)0x8459D4 = arg0;
            *(s32 *)0x8459D8 = temp_s1;
            var_a2 = 0;
        } else if (M2C_FIELD(arg0, s32 *, 0x34) != 0) {
            var_a2 = -1;
        } else {
            var_a2 = 1;
            if (temp_s1 != 0xFFFFFFFF) {
                var_a2 = ((*(s32 *)0x8459D8 ^ temp_s1) != 0) ? 0 : 1;
            }
            *(s32 *)0x8459D8 = temp_s1;
        }
        if (var_a2 != -1) {
            func_00264210(temp_s3, temp_a3, var_a2, temp_a3);
            var_v1 = 4;
            if (func_00273E40(arg0, &D_820F80, sp, temp_s1) != 0) {
                goto block_20;
            }
        } else {
            goto block_19;
        }
    } else {
        sp4 = 0;
block_19:
        var_v1 = 4;
block_20:
        if (temp_s3 != 0) {
            var_v1 = 5;
            var_s4 = 1;
        }
        temp_v1 = (sp0 * 0x10) + &D_820F80;
        M2C_FIELD(temp_v1, s64 *, 0) = (s64) (((arg3 & 0x1840) ? (var_v1 + 1) : var_v1) | (0x8000 << 0x2D));
        M2C_FIELD(temp_v1, s64 *, 8) = 0xE;
        M2C_FIELD(temp_a1, s64 *, 8) = 0x47;
        temp_a1 = ((sp0 + 1) * 0x10) + &D_820F80;
        M2C_FIELD(temp_a1, s64 *, 0) = 0x5000D;
        sp0 = temp_v0;
        temp_a2 = sp0 + 3;
        temp_a3_2 = ((sp0 + 2) * 0x10) + &D_820F80;
        M2C_FIELD(temp_a3_2, s64 *, 0) = 1;
        M2C_FIELD(temp_a3_2, s64 *, 8) = 0x1A;
        sp0 = temp_a2;
        func_00273BB8((temp_a2 * 0x10) + &D_820F80, temp_a1, temp_a2, temp_a3_2);
        var_a0 = sp0;
        temp_v0 = var_a0 + 1;
        if (temp_s3 != 0) {
            temp_v0_2 = (temp_v0 * 0x10) + &D_820F80;
            var_a0 += 2;
            M2C_FIELD(temp_v0_2, s64 *, 8) = 0x4A;
            var_s2 = 1;
            M2C_FIELD(temp_v0_2, s64 *, 0) = 0;
            sp0 = var_a0;
        } else {
            var_s2 = 0;
        }
        M2C_FIELD(((sp0 * 0x10) + &D_820F80), s64 *, 8) = 0x4E;
        temp_v0_3 = func_0025FF88(var_a0, &D_820F80) | ((var_s2 << 0x20) | 0x3A000000);
        temp_a3_3 = temp_t0 + 1;
        temp_v1_2 = (temp_t0 * 0x10) + &D_820F80;
        sp0 = temp_a3_3;
        temp_t0 = sp0;
        *temp_v1_2 = temp_v0_3;
        if (arg3 & 0x40) {
            temp_v0_4 = (temp_a3_3 * 0x10) + &D_820F80;
            M2C_FIELD(temp_v0_4, s64 *, 8) = 8;
            M2C_FIELD(temp_v0_4, s64 *, 0) = 0;
            sp0 = temp_t0 + 2;
        } else if (arg3 & 0x1800) {
            temp_v1_3 = (temp_a3_3 * 0x10) + &D_820F80;
            M2C_FIELD(temp_v1_3, s64 *, 0) = (s64) (((!(arg3 & 0x1000) ? 0 : 1) * 4) | (!(arg3 & 0x800) ? 0 : 1));
            M2C_FIELD(temp_v1_3, s64 *, 8) = 8;
            sp0 = temp_t0 + 2;
        }
        var_a0_2 = 5;
        if (!(arg3 & 1)) {
            var_a0_2 = 6;
            if (!(arg3 & 4)) {
                var_a0_2 = 1;
                if (!(arg3 & 8)) {
                    var_a0_2 = 2;
                    if (!(arg3 & 0x10)) {
                        var_a0_2 = (arg3 & 0x20) ? 3 : 4;
                    }
                }
            }
        }
        var_s3 = 0;
        temp_v1_4 = (sp0 * 0x10) + &D_820F80;
        M2C_FIELD(temp_v1_4, s64 *, 8) = 0x512;
        M2C_FIELD(temp_v1_4, s64 *, 0) = (s64) (arg2 | 0x8000 | (0xC000 << 0x2E) | ((((sp4 * 0x10) | 8 | (var_a0_2 | (var_s4 << 6))) << 0x2F) | (0x8000 << 0x1F)));
        sp0 += 1;
        if (arg2 > 0) {
            do {
                if (sp4 != 0) {
                    temp_v0_5 = (var_s3 * 0x18) + arg1;
                    var_a1 = M2C_FIELD(temp_v0_5, u32 *, 0x14);
                    var_f3 = M2C_FIELD(temp_v0_5, f32 *, 0);
                    var_f21 = M2C_FIELD(temp_v0_5, f32 *, 4);
                    var_f22 = M2C_FIELD(temp_v0_5, f32 *, 8);
                    var_f2 = M2C_FIELD(temp_v0_5, f32 *, 0xC);
                    var_f1 = M2C_FIELD(temp_v0_5, f32 *, 0x10);
                } else {
                    var_f1 = 0.0f;
                    temp_v0_6 = (var_s3 * 0x10) + arg1;
                    var_f2 = 0.0f;
                    var_f3 = M2C_FIELD(temp_v0_6, f32 *, 0);
                    var_f21 = M2C_FIELD(temp_v0_6, f32 *, 4);
                    var_f22 = M2C_FIELD(temp_v0_6, f32 *, 8);
                    var_a1 = M2C_FIELD(temp_v0_6, u32 *, 0xC);
                }
                temp_v0_7 = (sp0 * 0x10) + &D_820F80;
                sp0 += 1;
                M2C_FIELD(temp_v0_7, f32 *, 0xC) = 1.0f;
                M2C_FIELD(temp_v0_7, f32 *, 0) = var_f2;
                M2C_FIELD(temp_v0_7, f32 *, 4) = var_f1;
                M2C_FIELD(temp_v0_7, f32 *, 8) = 1.0f;
                if (sp4 != 0) {
                    var_a0_3 = (var_a1 >> 1) & 0x7F;
                    var_a3 = (var_a1 >> 0x11) & 0x7F;
                    var_t0 = (var_a1 >> 9) & 0x7F;
                    temp_a2_2 = var_a1 >> 0x18;
                    if (temp_a2_2 == 0x80) {
                        var_a2_2 = 0x7F;
                    } else {
                        var_a2_2 = temp_a2_2 & 0x7F;
                    }
                } else {
                    var_a3 = (var_a1 >> 0x10) & 0xFF;
                    var_a0_3 = var_a1 & 0xFF;
                    var_t0 = (var_a1 >> 8) & 0xFF;
                    var_a2_2 = var_a1 >> 0x19;
                }
                var_s3 += 1;
                temp_v0_8 = (sp0 * 0x10) + &D_820F80;
                temp_v1_5 = sp0 + 1;
                M2C_FIELD(temp_v0_8, u32 *, 0xC) = var_a2_2;
                M2C_FIELD(temp_v0_8, s32 *, 0) = var_a3;
                M2C_FIELD(temp_v0_8, s32 *, 4) = var_t0;
                M2C_FIELD(temp_v0_8, s32 *, 8) = var_a0_3;
                M2C_FIELD(temp_s0, s32 *, 4) = func_00265C50(var_f21 + ((((f32) D_002E7188 + 2048.0f) - 480.0f) + M2C_FIELD(&D_002E6B08, f32 *, 0x10)));
                sp0 = temp_v1_5;
                *((temp_v1_5 * 0x10) + &D_820F80) = func_00265C50(M2C_BITWISE(f32, var_a0_3), &D_820F80, var_a2_2, var_a3, var_f3 + ((((f32) D_002E7184 + 2048.0f) - 640.0f) + M2C_FIELD(&D_002E6B08, f32 *, 0xC)));
                temp_s0 = (sp0 * 0x10) + &D_820F80;
                temp_v0_9 = fptoui(var_f22);
                M2C_FIELD(temp_s0, s32 *, 0xC) = 1;
                M2C_FIELD(temp_s0, s32 *, 8) = temp_v0_9;
                sp0 += 1;
            } while (var_s3 < arg2);
        }
        if (sp0 >= 0xBB9) {
            scePrintf(STR_003FDFE8, sp0, 0xBB8);
loop_47:
            goto loop_47;
        }
        func_002610E8(&D_820F80, sp0);
    }
}
