/* Parked: score 4840. m2c's draft made to compile; not worked over yet. */
#include "common.h"
#include "slots.h"

extern void *func_0010F410();
extern s32 D_00165680;
extern s32 D_00165DA8;
extern s32 D_00165DC8;
extern s32 D_16F528;
extern s32 gItems;

void func_00131F40(s32 arg0, void *arg1) {
    f32 temp_f0;
    f32 temp_f0_2;
    s32 *temp_a0;
    s32 *var_a0;
    s32 *var_a0_2;
    s32 *var_a0_3;
    s32 *var_a3;
    s32 temp_v1;
    s32 var_a1;
    s32 var_a1_2;
    s32 var_a2;
    s32 var_a2_2;
    s32 var_s0;
    s32 var_s2;
    s32 var_v1;
    s32 var_v1_2;
    void *temp_v0;
    void *temp_v0_2;
    void *temp_v0_3;
    void *temp_v1_2;
    void *var_s0_2;

    if (arg0 != 3) {
        var_s0 = 0;
        var_a0 = &D_16F528;
        if ((*(s32 *)((u8 *)(&D_16F528) + -0xAD8)) != 0) {
            var_s0 = 1;
loop_3:
            var_v1 = var_s0 < 8;
            var_a0 += 1;
            if (var_v1 != 0) {
                if (*var_a0 != 0) {
                    var_s0 += 1;
                    goto loop_3;
                }
                goto block_9;
            }
        } else {
            var_v1 = 1;
block_9:
            if (var_v1 != 0) {
                temp_v0 = func_0010F410(0x24);
                (*(s32 *)((u8 *)(temp_v0) + 4)) = 0;
                *((var_s0 * 4) + &D_16F528) = temp_v0;
                (*(f32 *)((u8 *)(temp_v0) + 0xC)) = 1.0f;
                (*(s32 *)((u8 *)(temp_v0) + 8)) = 0;
                (*(s64 *)((u8 *)(temp_v0) + 0x14)) = (s64) (*(s64 *)((u8 *)(arg1) + 0));
                (*(s32 *)((u8 *)(temp_v0) + 0x1C)) = (s32) (*(s32 *)((u8 *)(arg1) + 8));
                (*(void **)((u8 *)(temp_v0) + 0x20)) = 0;
                if (arg0 < 3) {
                    var_a1 = D_00165DC8;
                    if (var_a1 < 8) {
                        temp_a0 = (var_a1 * 4) + &D_00165DA8;
                        var_a1 += 1;
                        *temp_a0 = arg0 + 1;
                        D_00165DC8 = var_a1;
                    }
                    (*(s32 *)((u8 *)(temp_v0) + 0)) = arg0;
                    if (arg0 == 0) {
                        temp_v0_2 = func_0010F410(0x2C, var_a1, &D_00165DC8);
                        (*(void **)((u8 *)(temp_v0) + 0x20)) = temp_v0_2;
                        (*(s64 *)((u8 *)(temp_v0_2) + 0)) = (s64) (*(s64 *)((u8 *)(arg1) + 0));
                        (*(s32 *)((u8 *)(temp_v0_2) + 8)) = (s32) (*(s32 *)((u8 *)(arg1) + 8));
                        (*(s32 *)((u8 *)(temp_v0_2) + 0xC)) = 0;
                        (*(s32 *)((u8 *)(temp_v0_2) + 0x14)) = 0;
                        (*(f32 *)((u8 *)(temp_v0_2) + 4)) = 100.0f;
                        (*(f32 *)((u8 *)(temp_v0_2) + 0x10)) = 10.0f;
                        (*(s32 *)((u8 *)(temp_v0_2) + 0x18)) = (s32) ((f32) ((s32 (*)())*(s32 *)syRandSlot)() * 0.000030517578f * 65536.0f);
                        (*(s32 *)((u8 *)(temp_v0_2) + 0x20)) = (s32) ((f32) ((s32 (*)())*(s32 *)syRandSlot)() * 0.000030517578f * 65536.0f);
                        (*(s32 *)((u8 *)(temp_v0_2) + 0x1C)) = (s32) (8192.0f - ((f32) ((s32 (*)())*(s32 *)syRandSlot)() * 0.000030517578f * 16384.0f));
                        temp_f0 = (f32) ((s32 (*)())*(s32 *)syRandSlot)();
                        (*(s32 *)((u8 *)(temp_v0_2) + 0x28)) = 0;
                        (*(s32 *)((u8 *)(temp_v0_2) + 0x24)) = (s32) (8192.0f - (temp_f0 * 0.000030517578f * 16384.0f));
                    } else {
                        temp_v0_3 = func_0010F410(0x210, var_a1, &D_00165DC8);
                        (*(void **)((u8 *)(temp_v0) + 0x20)) = temp_v0_3;
                        var_s0_2 = temp_v0_3;
                        var_s2 = 0xB;
                        do {
                            (*(s64 *)((u8 *)(var_s0_2) + 0)) = (s64) (*(s64 *)((u8 *)(arg1) + 0));
                            var_s2 -= 1;
                            (*(s32 *)((u8 *)(var_s0_2) + 8)) = (s32) (*(s32 *)((u8 *)(arg1) + 8));
                            (*(f32 *)((u8 *)(var_s0_2) + 4)) = 100.0f;
                            (*(f32 *)((u8 *)(var_s0_2) + 0xC)) = (f32) ((((f32) ((s32 (*)())*(s32 *)syRandSlot)() * 0.000030517578f) - 0.5f) * 4.0f);
                            (*(f32 *)((u8 *)(var_s0_2) + 0x10)) = (f32) ((f32) ((s32 (*)())*(s32 *)syRandSlot)() * 0.000030517578f * 10.0f);
                            (*(f32 *)((u8 *)(var_s0_2) + 0x14)) = (f32) ((((f32) ((s32 (*)())*(s32 *)syRandSlot)() * 0.000030517578f) - 0.5f) * 4.0f);
                            (*(s32 *)((u8 *)(var_s0_2) + 0x18)) = (s32) ((f32) ((s32 (*)())*(s32 *)syRandSlot)() * 0.000030517578f * 65536.0f);
                            (*(s32 *)((u8 *)(var_s0_2) + 0x20)) = (s32) ((f32) ((s32 (*)())*(s32 *)syRandSlot)() * 0.000030517578f * 65536.0f);
                            (*(s32 *)((u8 *)(var_s0_2) + 0x1C)) = (s32) (8192.0f - ((f32) ((s32 (*)())*(s32 *)syRandSlot)() * 0.000030517578f * 16384.0f));
                            temp_f0_2 = (f32) ((s32 (*)())*(s32 *)syRandSlot)();
                            (*(s32 *)((u8 *)(var_s0_2) + 0x28)) = 0;
                            (*(s32 *)((u8 *)(var_s0_2) + 0x24)) = (s32) (8192.0f - (temp_f0_2 * 0.000030517578f * 16384.0f));
                            var_s0_2 += 0x2C;
                        } while (var_s2 >= 0);
                    }
                } else {
                    var_a3 = &D_00165680 + 0x10;
                    var_a2 = 0;
                    var_a0_2 = &D_00165680 + 0x14;
                    (*(f32 *)((u8 *)(temp_v0) + 0x18)) = 100.0f;
                    (*(s32 *)((u8 *)(temp_v0) + 0)) = (s32) (*(s8 *)((u8 *)(((arg0 * 0x50) + gItems)) + 0x3C));
                    (*(f32 *)((u8 *)(temp_v0) + 0x10)) = 10.0f;
loop_19:
                    temp_v1 = *var_a3;
                    var_a2 += 1;
                    if ((temp_v1 <= 0) || (*var_a0_2 != arg0)) {
                        var_a3 += 2;
                        var_a0_2 += 2;
                        if (var_a2 >= 8) {
                            var_a2_2 = 0;
                            if ((*(s32 *)((u8 *)(&D_00165680) + 0x10)) != 0) {
                                var_a0_3 = &D_00165680 + 0x10;
                                var_v1_2 = 0;
loop_24:
                                var_a2_2 += 1;
                                var_a0_3 += 2;
                                var_v1_2 += 8;
                                if (var_a2_2 < 7) {
                                    var_a1_2 = var_v1_2;
                                    if (*var_a0_3 == 0) {

                                    } else {
                                        goto loop_24;
                                    }
                                } else {
                                    var_a1_2 = var_a2_2 * 8;
                                }
                            } else {
                                var_a1_2 = 0;
                            }
                            temp_v1_2 = &D_00165680 + var_a1_2;
                            (*(s32 *)((u8 *)(temp_v1_2) + 0x10)) = 1;
                            (*(s32 *)((u8 *)(temp_v1_2) + 0x14)) = arg0;
                        } else {
                            goto loop_19;
                        }
                    } else {
                        *var_a3 = temp_v1 + 1;
                    }
                }
            }
        }
    }
}
