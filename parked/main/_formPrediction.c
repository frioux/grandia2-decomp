/* score 10551: a compiling draft from the disc's code, not yet worked on. */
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

extern M2C_UNK D_003F9488;
extern M2C_UNK D_003F94A8;
extern M2C_UNK _sceMpegMbSlots;
extern s32 _sceMpegSprPred;

void _formPrediction(void *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg_sp0, s32 arg_sp8, s32 arg_sp10) {
    s32 sp0;
    s64 sp4;
    s32 sp8;
    s32 spC;
    s32 sp10;
    s32 *temp_t4_3;
    s32 temp_a0;
    s32 temp_a0_2;
    s32 temp_a0_3;
    s32 temp_a1;
    s32 temp_a2;
    u16 temp_a2_2;
    s32 temp_a2_3;
    s32 temp_a3;
    s32 temp_fp;
    s32 temp_s1;
    s16 temp_s3;
    s32 temp_s7;
    u16 temp_t0;
    u8 temp_t1;
    s16 temp_t1_2;
    s32 temp_t2;
    s32 temp_t3;
    s32 temp_t4;
    s32 temp_t4_2;
    s32 temp_t5;
    s32 temp_t5_3;
    s32 temp_t6;
    s32 temp_t8;
    s32 temp_t9;
    s32 temp_t9_2;
    s32 temp_v0;
    s32 temp_v0_2;
    s32 temp_v0_3;
    s32 temp_v0_4;
    s32 temp_v0_5;
    s32 temp_v0_6;
    s32 var_a2;
    s32 var_v0;
    s32 var_v1;
    void *temp_a2_4;
    void *temp_s0;
    void *temp_t5_2;

    temp_s1 = M2C_ERROR(/* Read from unset register $t3 */);
    temp_t8 = M2C_ERROR(/* Read from unset register $t0 */);
    temp_s3 = M2C_ERROR(/* Read from unset register $t2 */);
    temp_s7 = M2C_FIELD((&_sceMpegMbSlots + temp_t5), s32 *, 0x12C);
    sp4 = M2C_ERROR(/* Read from unset register $t1 */);
    { u32 tmp_ = M2C_FIELD(&_sceMpegMbSlots, s32 *, 0x280) * 0x140; temp_t5 = tmp_; }
    sp0 = arg2;
    temp_t1 = temp_s1 >> 1;
    sp8 = _sceMpegSprPred;
    temp_t4 = temp_s7 * 0x1C;
    temp_s0 = temp_t5 + (temp_t4 + (&_sceMpegMbSlots + 0xB8));
    temp_t5_2 = temp_t5 + (temp_t4 + (&_sceMpegMbSlots + 0x48));
    if (arg_sp8 != 0) {
        var_v1 = arg3 + arg1;
        var_v0 = (arg_sp0 >> 1) * 2;
    } else {
        var_v0 = arg_sp0 >> 1;
        var_v1 = arg3 + arg1;
    }
    temp_v0 = var_v0 + temp_s3;
    temp_t3 = (s32) (temp_t1 + sp4) >> 4;
    temp_t6 = (s32) (temp_v0 + var_v1) >> 4;
    M2C_FIELD(temp_t5_2, s32 *, 4) = (s32) ((temp_t1 + sp4) % 16);
    sp10 = (temp_t3 * M2C_FIELD(arg0, s32 *, 0x10)) + temp_t6;
    temp_a2 = (temp_v0 + var_v1) % 16;
    M2C_FIELD(temp_t5_2, s32 *, 0) = (s32) (sp8 + ((sp0 + arg3) << 5));
    temp_t9 = arg_sp0 & 1;
    if (temp_t9 != 0) {
        if ((temp_a2 + (temp_t8 << arg_sp8)) < 0x10) {
            M2C_FIELD(temp_t5_2, s32 *, 8) = temp_t8;
            goto block_12;
        }
        temp_v0_2 = ((0x10 >> arg_sp8) - (temp_a2 >> arg_sp8)) - 1;
        M2C_FIELD(temp_t5_2, s32 *, 8) = temp_v0_2;
        M2C_FIELD(temp_t5_2, s32 *, 0xC) = (s32) (temp_t8 - temp_v0_2);
    } else if ((temp_a2 + (temp_t8 << arg_sp8)) < 0x11) {
        M2C_FIELD(temp_t5_2, s32 *, 8) = temp_t8;
block_12:
        M2C_FIELD(temp_t5_2, s32 *, 0xC) = 0;
    } else {
        temp_v0_3 = (0x10 >> arg_sp8) - (temp_a2 >> arg_sp8);
        M2C_FIELD(temp_t5_2, s32 *, 8) = temp_v0_3;
        M2C_FIELD(temp_t5_2, s32 *, 0xC) = (s32) (temp_t8 - temp_v0_3);
    }
    temp_t1_2 = temp_a2 * 0x10;
    temp_a0 = temp_s1 + ((u32) temp_s1 >> 0x1F);
    temp_fp = arg_sp10 * 4;
    temp_a1 = *((M2C_FIELD(&_sceMpegMbSlots, s32 *, 0x280) * 0x140) + &_sceMpegMbSlots) + (temp_s7 * 0x600);
    spC = temp_fp | ((temp_s1 & 1) * 2) | temp_t9;
    temp_t4_2 = arg_sp0 + ((u32) arg_sp0 >> 0x1F);
    temp_a0_2 = temp_a0 >> 2;
    temp_v0_4 = sp4 >> 1;
    M2C_FIELD(temp_t5_2, s32 *, 0x10) = (s32) (0x10 << arg_sp8);
    M2C_FIELD(temp_t5_2, s32 *, 0x14) = (s32) (temp_a1 + temp_t1_2);
    temp_a3 = arg3 >> 1;
    M2C_FIELD(temp_t5_2, s32 *, 0x18) = (s32) (temp_a1 + (temp_t1_2 + 0x300));
    temp_t0 = temp_t8 >> 1;
    if (arg_sp8 != 0) {
        var_a2 = ((temp_t4_2 >> 2) * 2) + (temp_s3 >> 1) + (temp_a3 + arg1);
    } else {
        var_a2 = (temp_t4_2 >> 2) + (temp_s3 >> 1) + (temp_a3 + arg1);
    }
    temp_a2_2 = var_a2 % 8;
    temp_t9_2 = (temp_t4_2 >> 1) & 1;
    M2C_FIELD(temp_s0, s32 *, 4) = (s32) ((temp_a0_2 + temp_v0_4) % 8);
    M2C_FIELD(temp_s0, s32 *, 0) = (s32) (sp8 + (((sp0 + temp_a3) * 0x10) + 0x200));
    if (temp_t9_2 != 0) {
        if ((temp_a2_2 + (temp_t0 << arg_sp8)) < 8) {
            M2C_FIELD(temp_s0, s32 *, 8) = temp_t0;
            goto block_25;
        }
        temp_v0_5 = ((8 >> arg_sp8) - (temp_a2_2 >> arg_sp8)) - 1;
        M2C_FIELD(temp_s0, s32 *, 8) = temp_v0_5;
        M2C_FIELD(temp_s0, s32 *, 0xC) = (s32) (temp_t0 - temp_v0_5);
    } else if ((temp_a2_2 + (temp_t0 << arg_sp8)) < 9) {
        M2C_FIELD(temp_s0, s32 *, 8) = temp_t0;
block_25:
        M2C_FIELD(temp_s0, s32 *, 0xC) = 0;
    } else {
        temp_v0_6 = (8 >> arg_sp8) - (temp_a2_2 >> arg_sp8);
        M2C_FIELD(temp_s0, s32 *, 8) = temp_v0_6;
        M2C_FIELD(temp_s0, s32 *, 0xC) = (s32) (temp_t0 - temp_v0_6);
    }
    M2C_FIELD(temp_s0, s32 *, 0x10) = (s32) (8 << arg_sp8);
    temp_t2 = M2C_FIELD(&_sceMpegMbSlots, s32 *, 0x280) * 0x140;
    temp_t5_3 = M2C_FIELD(arg0, s32 *, 0);
    temp_a0_3 = ((((((s32) (temp_a0_2 + temp_v0_4) >> 3) - temp_t3) * 2) + ((var_a2 >> 3) - temp_t6)) * 0x180) + temp_a1;
    temp_t4_3 = temp_t2 + (&_sceMpegMbSlots + 0x12C);
    temp_a2_4 = &_sceMpegMbSlots + ((temp_s7 * 4) + temp_t2);
    M2C_FIELD(temp_s0, s32 *, 0x14) = (s32) (temp_a0_3 + (temp_a2_3 + 0x100));
    M2C_FIELD(temp_a2_4, s32 *, 8) = (s32) (temp_t5_3 + (sp10 * 0x180));
    temp_a2_3 = temp_a2_2 * 8;
    M2C_FIELD(temp_s0, s32 *, 0x18) = (s32) (temp_a0_3 + (temp_a2_3 + 0x400));
    M2C_FIELD(temp_a2_4, s32 *, 0x28) = (s32) *((spC * 4) + &D_003F9488);
    *temp_t4_3 += 1;
    M2C_FIELD(temp_a2_4, s32 *, 0x18) = (s32) (((sp10 + M2C_FIELD(arg0, s32 *, 0x10)) * 0x180) + temp_t5_3);
    M2C_FIELD(temp_a2_4, s32 *, 0x38) = (s32) *(((temp_fp | (((temp_a0 >> 1) & 1) * 2) | temp_t9_2) * 4) + &D_003F94A8);
}
