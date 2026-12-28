/* Score 11785: m2c draft, only repaired until it compiles. Types and control
   flow are not worked out yet. */
#include "common.h"

#define M2C_FIELD(base, type, offset) (*(type)((u8 *)(base) + (offset)))
#define M2C_UNK s32
#define M2C_ERROR(msg) 0
#ifndef NULL
#define NULL 0
#endif

void *func_001CBB48();                              /* extern */
s32 func_001CBB58();                                /* extern */
f32 func_001CC380(s32, s8, void *);                 /* extern */
M2C_UNK func_001CCE50(s32);                      /* extern */
M2C_UNK func_001CD188(s32);                      /* extern */
M2C_UNK func_001CD498(s32);                         /* extern */
M2C_UNK func_001CD670(s32, M2C_UNK *);              /* extern */
M2C_UNK func_001CDE88(void *, s32);                 /* extern */
void *func_001CEE38(s32);                           /* extern */
void *func_001CF4E8(s32, s8);                       /* extern */
f32 func_001CF528(s32, M2C_UNK, s8);                /* extern */
M2C_UNK func_001CF5F0(s32, void *, s16);            /* extern */
s32 func_0020D248(M2C_UNK);                         /* extern */
extern M2C_UNK D_00239DB8;
extern s32 gFieldPad;

void func_001CC400(u8 *arg0) {
    f32 saved_reg_f23;
    f32 saved_reg_f27;
    f32 saved_reg_f22;
    s32 saved_reg_s2;
    s32 sp0;
    s32 sp4;
    f32 temp_f20;
    f32 temp_f20_2;
    f32 temp_f20_3;
    f32 temp_f20_4;
    f32 temp_f21;
    f32 temp_f29;
    f32 var_f20;
    f32 var_f21;
    f32 var_f21_2;
    f32 var_f22;
    f32 var_f23;
    f32 var_f24;
    f32 var_f25;
    f32 var_f26;
    f32 var_f27;
    f32 var_f28;
    s16 temp_v1;
    s16 temp_v1_4;
    s32 temp_s0;
    s32 var_fp;
    s32 var_s0;
    s32 var_s4;
    s32 var_s5;
    s8 var_s1;
    s8 var_s1_2;
    u8 temp_v1_8;
    u8 *temp_a1;
    u8 *temp_v0;
    u8 *temp_v0_2;
    u8 *temp_v0_3;
    u8 *temp_v1_2;
    u8 *temp_v1_3;
    u8 *temp_v1_5;
    u8 *temp_v1_6;
    u8 *temp_v1_7;
    u8 *var_s2;

    var_s2 = saved_reg_s2;
    var_f22 = saved_reg_f22;
    var_f23 = saved_reg_f23;
    var_f27 = saved_reg_f27;
    var_fp = 0;
    *(s32 *)0x246D60 = func_001CBB48();
    sp0 = func_001CBB58();
    temp_v0 = func_001CEE38(0);
    if ((temp_v0 != NULL) && (M2C_FIELD(temp_v0, u16 *, 8) & 2)) {
        temp_v1 = M2C_FIELD(temp_v0, s16 *, 6);
        switch (temp_v1) {                          /* irregular */
        default:
        case 0:
            func_001CD670(gFieldPad, &D_00239DB8);
            break;
        case 2:
            func_001CDE88(temp_v0, 0);
            break;
        }
        func_001CCE50(temp_v0);
        if (M2C_FIELD(M2C_FIELD(temp_v0, s32 *, 0x24), s16 *, 0x38) == 4) {
            sp4 = 4;
            M2C_FIELD(arg0, u8 *, 1) = (u8) (M2C_FIELD(arg0, u8 *, 1) | 3);
        }
        temp_v1_2 = M2C_FIELD(temp_v0, s32 *, 0x24);
        var_s2 = func_001CF4E8(M2C_FIELD(*(s32 *)0x246D60, s32 *, 0x44), 0);
        var_f23 = M2C_FIELD(var_s2, f32 *, 0) - M2C_FIELD(temp_v1_2, f32 *, 8);
        var_f22 = M2C_FIELD(var_s2, f32 *, 8) - M2C_FIELD(temp_v1_2, f32 *, 0x10);
        var_f27 = M2C_FIELD(var_s2, f32 *, 4) - M2C_FIELD(temp_v1_2, f32 *, 0xC);
        (*(f32 (**)(f32))0x101994)((var_f23 * var_f23) + (var_f22 * var_f22));
        temp_v1_3 = *(s32 *)0x246D60;
        if ((M2C_FIELD(temp_v1_3, u8 *, 1) & 1) || (M2C_FIELD(temp_v0, f32 *, 0x10) >= 0.1f)) {
            temp_a1 = M2C_FIELD(temp_v0, s32 *, 0x24);
            var_fp = 1;
            func_001CF5F0(M2C_FIELD(temp_v1_3, s32 *, 0x44), temp_a1 + 8, M2C_FIELD(temp_a1, s16 *, 0x38));
        }
    }
    var_f28 = 100.0f;
    var_s4 = 1;
    if (M2C_FIELD(temp_v0, f32 *, 0x10) >= 20.0f) {
        var_f28 = 150.0f;
    }
    var_s5 = 1;
    temp_f29 = var_f28;
    if (sp0 > 1) {
        do {
            temp_v0_2 = func_001CEE38(var_s5);
            var_s0 = var_s5 + 1;
            if ((temp_v0_2 != NULL) && (M2C_FIELD(temp_v0_2, u16 *, 8) & 2)) {
                temp_v1_4 = M2C_FIELD(temp_v0_2, s16 *, 6);
                if (temp_v1_4 != 2) {
                    if (temp_v1_4 < 3) {
                        if (temp_v1_4 != 0) {
                            var_s4 += 1;
                        } else {
                            goto block_27;
                        }
                    } else if (temp_v1_4 < 5) {
block_27:
                        var_s0 = var_s5 + 1;
                        if (M2C_FIELD(*(s32 *)0x246D60, u8 *, 1) & 1) {
                            var_s1 = M2C_FIELD(temp_v0_2, s8 *, 0xA);
                            var_s4 += 1;
                            temp_v1_5 = M2C_FIELD(temp_v0_2, s32 *, 0x24);
                            var_s2 = func_001CF4E8(M2C_FIELD(*(s32 *)0x246D60, s32 *, 0x44), var_s1);
                            var_f23 = M2C_FIELD(var_s2, f32 *, 0) - M2C_FIELD(temp_v1_5, f32 *, 8);
                            var_f27 = M2C_FIELD(var_s2, f32 *, 4) - M2C_FIELD(temp_v1_5, f32 *, 0xC);
                            var_f22 = M2C_FIELD(var_s2, f32 *, 8) - M2C_FIELD(temp_v1_5, f32 *, 0x10);
                        } else {
                            temp_s0 = M2C_FIELD(*(s32 *)0x246D60, s32 *, 0x44);
                            var_s1_2 = M2C_FIELD(temp_v0_2, s8 *, 0xA) + var_fp;
                            temp_f20 = func_001CF528(temp_s0, 0, var_s1_2);
                            temp_f20_2 = (temp_f20 + func_001CC380(temp_s0, var_s1_2, M2C_FIELD(temp_v0_2, s32 *, 0x24) + 8)) - var_f28;
                            temp_f21 = M2C_FIELD(temp_v0_2, f32 *, 0x10);
                            if (temp_f20_2 <= 0.0f) {
                                var_f21 = temp_f21 * 0.5f;
                                if (var_f21 < 0.1f) {
                                    var_f21 = 0.0f;
                                }
                                var_f27 = 0.0f;
                                var_f23 = 0.0f;
                                var_f22 = 0.0f;
                            } else if (temp_f20_2 < temp_f21) {
                                var_f21 = temp_f20_2;
                            } else if (fabsf(temp_f20_2 - temp_f21) < 10.0f) {
                                var_f21 = temp_f20_2;
                            } else {
                                var_f21 = temp_f21 + 10.0f;
                            }
                            if (!(temp_f20_2 <= 0.0f)) {
                                temp_v1_6 = M2C_FIELD(temp_v0_2, s32 *, 0x24);
                                var_s2 = func_001CF4E8(M2C_FIELD(*(s32 *)0x246D60, s32 *, 0x44), var_s1_2);
                                var_f26 = M2C_FIELD(var_s2, f32 *, 0);
                                var_f25 = M2C_FIELD(var_s2, f32 *, 8);
                                var_f22 = var_f25 - M2C_FIELD(temp_v1_6, f32 *, 0x10);
                                var_f24 = M2C_FIELD(var_s2, f32 *, 4);
                                var_f23 = var_f26 - M2C_FIELD(temp_v1_6, f32 *, 8);
                                var_f27 = var_f24 - M2C_FIELD(temp_v1_6, f32 *, 0xC);
                                var_f20 = (*(s32 (**)())0x101994)((var_f23 * var_f23) + (var_f22 * var_f22));
                                if (var_f20 < 0.1f) {
                                    var_s1_2 -= 1;
                                    if (var_s1_2 != 0) {
                                        temp_v1_7 = M2C_FIELD(temp_v0_2, s32 *, 0x24);
                                        var_s2 = func_001CF4E8(M2C_FIELD(*(s32 *)(s32)0x246D60, s32 *, 0x44), var_s1_2);
                                        var_f26 = M2C_FIELD(var_s2, f32 *, 0);
                                        var_f25 = M2C_FIELD(var_s2, f32 *, 8);
                                        var_f22 = var_f25 - M2C_FIELD(temp_v1_7, f32 *, 0x10);
                                        var_f24 = M2C_FIELD(var_s2, f32 *, 4);
                                        var_f23 = var_f26 - M2C_FIELD(temp_v1_7, f32 *, 8);
                                        var_f27 = var_f24 - M2C_FIELD(temp_v1_7, f32 *, 0xC);
                                        var_f20 = (*(s32 (**)())0x101994)((var_f23 * var_f23) + (var_f22 * var_f22));
                                        goto block_46;
                                    }
                                    goto block_60;
                                }
block_46:
                                if (var_f20 <= var_f21) {
                                    var_s1_2 -= 1;
                                    var_f21_2 = var_f21 - var_f20;
                                    if (var_s1_2 != 0) {
                                        var_f28 += temp_f29;
                                        var_s4 += 1;
                                        var_s0 = var_s5 + 1;
loop_49:
                                        var_s2 = func_001CF4E8(M2C_FIELD(*(s32 *)0x246D60, s32 *, 0x44), var_s1_2);
                                        var_f23 = M2C_FIELD(var_s2, f32 *, 0) - var_f26;
                                        var_f22 = M2C_FIELD(var_s2, f32 *, 8) - var_f25;
                                        var_f27 = M2C_FIELD(var_s2, f32 *, 4) - var_f24;
                                        var_f20 = (*(s32 (**)())0x101994)((var_f23 * var_f23) + (var_f22 * var_f22));
                                        if (!(var_f21_2 < var_f20)) {
                                            var_f26 = M2C_FIELD(var_s2, f32 *, 0);
                                            var_f21_2 -= var_f20;
                                            var_f24 = M2C_FIELD(var_s2, f32 *, 4);
                                            var_s1_2 -= 1;
                                            var_f25 = M2C_FIELD(var_s2, f32 *, 8);
                                            if (var_s1_2 == 0) {

                                            } else {
                                                goto loop_49;
                                            }
                                        }
                                    } else {
                                        var_f28 += temp_f29;
                                        var_s4 += 1;
                                        var_s0 = var_s5 + 1;
                                    }
                                    if (!(var_f20 < 0.01f)) {
                                        temp_f20_3 = var_f21_2 / var_f20;
                                        temp_v0_3 = M2C_FIELD(temp_v0_2, s32 *, 0x24);
                                        var_f22 = (var_f25 + (var_f22 * temp_f20_3)) - M2C_FIELD(temp_v0_3, f32 *, 0x10);
                                        var_f23 = (var_f26 + (var_f23 * temp_f20_3)) - M2C_FIELD(temp_v0_3, f32 *, 8);
                                        var_f27 = (var_f24 + (var_f27 * temp_f20_3)) - M2C_FIELD(temp_v0_3, f32 *, 0xC);
                                    } else {
                                        var_f27 = 0.0f;
                                        var_s1_2 = (var_fp == 0) ? (var_s1_2 - 1) : var_s1_2;
                                        goto block_59;
                                    }
                                } else {
                                    var_s0 = var_s5 + 1;
                                    if (!(var_f20 < 0.01f)) {
                                        temp_f20_4 = var_f21 / var_f20;
                                        var_s4 += 1;
                                        var_f28 += temp_f29;
                                        var_f22 *= temp_f20_4;
                                        var_f23 *= temp_f20_4;
                                        var_f27 *= temp_f20_4;
                                    } else {
                                        var_f27 = 0.0f;
                                        var_s1_2 = (var_fp == 0) ? (var_s1_2 - 1) : var_s1_2;
                                        var_f28 += temp_f29;
                                        var_s4 += 1;
block_59:
                                        var_f23 = 0.0f;
                                        var_f22 = 0.0f;
                                    }
                                }
                            } else {
block_60:
                                var_f28 += temp_f29;
                                var_s4 += 1;
                                var_s0 = var_s5 + 1;
                            }
                            var_s1 = (var_s1_2 <= -1) ? 0 : var_s1_2;
                        }
                        sp4 = ((M2C_FIELD(var_s2, s32 *, 0xC) ^ 4) == 0) ? 4 : sp4;
                        M2C_FIELD(temp_v0_2, s8 *, 0xA) = (s8) ((var_s1 >= 0x80) ? 0x7F : var_s1);
                        M2C_FIELD(temp_v0_2, f32 *, 0x14) = var_f23;
                        M2C_FIELD(temp_v0_2, f32 *, 0x18) = var_f27;
                        M2C_FIELD(temp_v0_2, f32 *, 0x1C) = var_f22;
                    } else {
                        goto block_64;
                    }
                } else {
                    func_001CDE88(temp_v0_2, var_s4);
block_64:
                    var_s4 += 1;
                    var_s0 = var_s5 + 1;
                }
                func_001CD188(temp_v0_2);
            }
            var_s5 = var_s0;
        } while (var_s5 < sp0);
    }
    temp_v1_8 = M2C_FIELD(arg0, u8 *, 1);
    if ((temp_v1_8 & 2) && (sp4 != 4)) {
        M2C_FIELD(arg0, u8 *, 1) = (u8) (temp_v1_8 & 0xFC);
    }
    func_001CD498(func_0020D248(9));
}
