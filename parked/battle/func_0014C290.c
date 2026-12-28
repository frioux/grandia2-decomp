/* Parked: score 11940. m2c draft made to compile (levers only), not yet worked on by hand. */
#include "common.h"
static f32 saved_reg_f22;

extern s32 D_00164AD4;
extern s32 D_001655DC;
extern s32 D_00162468;
extern char D_00163A88[];
extern char D_00164ACC[];
extern char D_00164AF8[];
extern char D_001655C8[];
extern s32  func_0014BF38();
extern s32 gSpecialBattle;

void func_0014C290(s32 arg0) {
    u8 sp[80];
    f32 sp20;
    f32 *sp40;
    f32 *temp_v0;
    f32 *var_s2_2;
    f32 temp_f0;
    f32 temp_f0_2;
    f32 temp_f0_3;
    f32 temp_f0_4;
    f32 temp_f1;
    f32 temp_f1_2;
    f32 var_f22;
    s32 *temp_a2_2;
    s32 *temp_a3_2;
    s32 *temp_s2;
    s32 *temp_v1_3;
    s32 *var_a0_2;
    s32 *var_a0_3;
    s32 *var_a0_4;
    s32 *var_a2_2;
    s32 *var_s0;
    s32 *var_s1_3;
    s32 *var_s1_4;
    s32 *var_v1;
    s32 temp_a0;
    s32 temp_a1;
    s32 temp_a2;
    s32 temp_a3;
    s32 temp_s3;
    s32 temp_v0_2;
    s32 temp_v0_4;
    s32 temp_v0_5;
    s32 temp_v0_6;
    s32 temp_v1;
    s32 temp_v1_2;
    s32 temp_v1_4;
    s32 var_a0;
    s32 var_a1;
    s32 var_a1_2;
    s32 var_a1_3;
    s32 var_a1_4;
    s32 var_a1_5;
    s32 var_a2;
    s32 var_s0_2;
    s32 var_s0_3;
    s32 var_s0_4;
    s32 var_s0_5;
    s32 var_s1_2;
    s32 var_s2;
    s32 var_s6;
    s32 var_t0;
    s32 var_t1;
    s32 var_v0;
    s8 *var_s1;
    s8 *var_s3;
    u8 *temp_s0;
    u8 *temp_s1;
    u8 *temp_v0_3;

    var_f22 = saved_reg_f22;
    var_s6 = 0;
    var_s3 = D_001655C8 + 0x14;
    var_s2 = 0;
    sp40 = &sp20;
loop_1:
    if ((u8) *var_s3 != 0) {
        var_s1 = D_00163A88;
        var_a2 = 0;
        temp_s0 = (var_s2 * 0x254) + &D_00162468;
        if (*D_00163A88 != (u8) *var_s3) {
            var_a2 = 1;
loop_4:
            var_a0 = var_a2 < 8;
            var_s1 += 0x208;
            if (var_a0 != 0) {
                if (*var_s1 != *(var_s6 + &D_001655DC)) {
                    var_a2 += 1;
                    goto loop_4;
                }
                goto block_10;
            }
        } else {
            var_a0 = 1;
block_10:
            if (var_a0 != 0) {
                (*(s32 *)((u8 *)(temp_s0) + 8)) = 5;
                temp_a3 = (*(s32 *)((u8 *)(var_s1) + 0x50));
                temp_a2 = (*(s32 *)((u8 *)(var_s1) + 0x3C));
                (*(void **)((u8 *)(temp_s0) + 0x120)) = (void *) ((var_a2 * 0x208) + D_00163A88);
                (*(s32 *)((u8 *)(temp_s0) + 0x20)) = (s32) (*(s32 *)((u8 *)(var_s1) + 8));
                (*(s32 *)((u8 *)(temp_s0) + 0x24)) = (s32) (*(s32 *)((u8 *)(var_s1) + 0xC));
                (*(s32 *)((u8 *)(temp_s0) + 0x2C)) = temp_a2;
                (*(s32 *)((u8 *)(temp_s0) + 0x30)) = temp_a3;
                (*(void **)((u8 *)(temp_s0) + 0x28)) = (void *) (*(void **)((u8 *)(var_s1) + 0x28));
                (*(s32 *)((u8 *)(temp_s0) + 0x34)) = temp_a3;
                (*(s32 *)((u8 *)(temp_s0) + 0x40)) = 0;
                (*(s32 *)((u8 *)(temp_s0) + 0x38)) = 0;
                (*(s32 *)((u8 *)(temp_s0) + 0x38)) = 0;
                (*(s32 *)((u8 *)(temp_s0) + 0x40)) = 0;
                var_s2 += 1;
                (*(s32 *)((u8 *)(temp_s0) + 0x44)) = 0;
                (*(s32 *)((u8 *)(temp_s0) + 0x48)) = 0x80;
                (*(s32 *)((u8 *)(temp_s0) + 0x54)) = 0;
                (*(s32 *)((u8 *)(temp_s0) + 0x50)) = 0;
                (*(s32 *)((u8 *)(temp_s0) + 0x100)) = 0;
                (*(s32 *)((u8 *)(temp_s0) + 0x104)) = 0;
                (*(f32 *)((u8 *)(temp_s0) + 0x3C)) = 0.5f;
                (*(s32 (**)())((u8 *)(var_s1) + 0x14))(temp_s0, 0x80, temp_a2, temp_a3);
                (*(s32 *)((u8 *)(temp_s0) + 0xEC)) = 0;
                (*(s32 *)((u8 *)(temp_s0) + 0x50)) = 1;
                *(((*(s32 *)((u8 *)(temp_s0) + 0)) * 4) + D_00164AF8) = 0;
                (*(f32 *)((u8 *)(temp_s0) + 0x70)) = (f32) (*(s16 *)((u8 *)(var_s1) + 0xA4));
                (*(s32 *)((u8 *)(temp_s0) + 0xF0)) = 0;
                (*(s32 *)((u8 *)(temp_s0) + 0xF4)) = 0;
                (*(s32 *)((u8 *)(temp_s0) + 0xF8)) = 0;
                (*(s32 *)((u8 *)(temp_s0) + 0xFC)) = 0;
                (*(s32 *)((u8 *)(temp_s0) + 0xDC)) = 0x80;
                (*(s32 *)((u8 *)(temp_s0) + 0xE0)) = 0;
                (*(s32 *)((u8 *)(temp_s0) + 0xAC)) = 0;
                (*(s32 *)((u8 *)(temp_s0) + 0xA4)) = 0;
                (*(s32 *)((u8 *)(temp_s0) + 0xA8)) = 0;
                (*(s32 *)((u8 *)(temp_s0) + 0xB0)) = 0;
                (*(f32 *)((u8 *)(temp_s0) + 0xBC)) = 1.0f;
                (*(f32 *)((u8 *)(temp_s0) + 0xB8)) = 1.0f;
                (*(f32 *)((u8 *)(temp_s0) + 0xB4)) = 1.0f;
                (*(f32 *)((u8 *)(temp_s0) + 0x1C)) = 0.0f;
                (*(f32 *)((u8 *)(temp_s0) + 0x18)) = 0.0f;
                (*(f32 *)((u8 *)(temp_s0) + 0x14)) = 0.0f;
                (*(f32 *)((u8 *)(temp_s0) + 0x10)) = 0.0f;
                (*(f32 *)((u8 *)(temp_s0) + 0xC)) = 1.0f;
                (*(s32 *)((u8 *)(temp_s0) + 0xC0)) = 0;
                (*(f32 *)((u8 *)(temp_s0) + 0xD0)) = 0.0f;
                (*(f32 *)((u8 *)(temp_s0) + 0xD4)) = 1.0f;
                (*(s32 *)((u8 *)(temp_s0) + 0xD8)) = 0;
                (*(s32 *)((u8 *)(temp_s0) + 0x60)) = 0;
                (*(s32 *)((u8 *)(temp_s0) + 0x64)) = 0;
                (*(s32 *)((u8 *)(temp_s0) + 0x6C)) = 0;
                (*(s32 *)((u8 *)(temp_s0) + 0x74)) = 5;
                func_0014BF38(temp_s0, (s32) var_s1);
                goto block_12;
            }
        }
    } else {
block_12:
        var_s6 += 1;
        var_s3 += 1;
        if (var_s6 < 8) {
            goto loop_1;
        }
    }
    D_00164AD4 = var_s2;
    *D_00164ACC = var_s2;
    if (gSpecialBattle != 0) {
        var_a0_2 = &D_00162468;
        var_a1 = 0;
        if (var_s2 > 0) {
            do {
                temp_v1 = var_a1 * 8;
                temp_v0 = arg0 + temp_v1;
                var_a1 += 1;
                temp_f0 = *temp_v0;
                (*(f32 *)((u8 *)(var_a0_2) + 0x90)) = 0.0f;
                (*(f32 *)((u8 *)(var_a0_2) + 0x8C)) = temp_f0;
                (*(f32 *)((u8 *)(var_a0_2) + 0x80)) = temp_f0;
                (*(f32 *)((u8 *)(var_a0_2) + 0x84)) = 0.0f;
                temp_f0_2 = *(f32 *)((u8 *)arg0 + 4 + temp_v1);
                (*(f32 *)((u8 *)(var_a0_2) + 0x94)) = temp_f0_2;
                (*(f32 *)((u8 *)(var_a0_2) + 0x88)) = temp_f0_2;
                var_a0_2 += 0x254;
            } while (var_a1 < var_s2);
        }
    } else {
        var_a1_2 = 0;
        if (var_s2 > 0) {
            var_v1 = sp;
            do {
                *var_v1 = var_a1_2;
                var_a1_2 += 1;
                var_v1 += 4;
            } while (var_a1_2 < var_s2);
        }
        var_a1_3 = 0;
        if (*D_00164ACC > 0) {
            do {
                temp_s3 = var_a1_3 + 1;
                var_s1_2 = temp_s3;
                if (temp_s3 < *D_00164ACC) {
                    temp_s2 = sp + (var_a1_3 * 4);
                    var_s0 = (temp_s3 * 4) + sp;
                    do {
                        if (((f32) (*(s32 (**)())0x101970)() * 0.000030517578f) < 0.5f) {
                            temp_v1_2 = *temp_s2;
                            *temp_s2 = *var_s0;
                            *var_s0 = temp_v1_2;
                        }
                        var_s1_2 += 1;
                        var_s0 += 4;
                    } while (var_s1_2 < *D_00164ACC);
                }
                var_a1_3 = temp_s3;
            } while (var_a1_3 < *D_00164ACC);
        }
        var_a2_2 = &D_00162468;
        var_a1_4 = 0;
        if (*D_00164ACC > 0) {
            do {
                temp_v1_3 = sp + (var_a1_4 * 4);
                var_a1_4 += 1;
                temp_v0_2 = *temp_v1_3 * 8;
                temp_f0_3 = *(f32 *)((u8 *)arg0 + temp_v0_2);
                (*(f32 *)((u8 *)(var_a2_2) + 0x90)) = 0.0f;
                (*(f32 *)((u8 *)(var_a2_2) + 0x8C)) = temp_f0_3;
                (*(f32 *)((u8 *)(var_a2_2) + 0x80)) = temp_f0_3;
                (*(f32 *)((u8 *)(var_a2_2) + 0x84)) = 0.0f;
                temp_f0_4 = *(f32 *)((u8 *)arg0 + 4 + temp_v0_2);
                (*(f32 *)((u8 *)(var_a2_2) + 0x94)) = temp_f0_4;
                (*(f32 *)((u8 *)(var_a2_2) + 0x88)) = temp_f0_4;
                var_a2_2 += 0x254;
            } while (var_a1_4 < *D_00164ACC);
        }
    }
    var_a1_5 = 0;
    var_a0_3 = sp;
    var_s1_3 = &D_00162468;
    var_s0_2 = 0;
    if (*D_00164ACC > 0) {
        do {
            temp_v0_3 = (*(void **)((u8 *)(var_s1_3) + 0x120));
            var_s1_3 += 0x254;
            *var_a0_3 = var_s0_2;
            var_s0_2 += 1;
            var_a1_5 += (*(s16 *)((u8 *)(temp_v0_3) + 0x86));
            var_a0_3 += 4;
        } while (var_s0_2 < *D_00164ACC);
    }
    temp_v0_4 = *D_00164ACC;
    var_s1_4 = &D_00162468;
    var_s2_2 = sp40;
    var_s0_3 = 0;
    if (temp_v0_4 > 0) {
        do {
            var_s0_3 += 1;
            temp_v0_5 = (*(s32 (**)())0x101970)(var_a0_3);
            var_a0_3 = (*(s32 **)((u8 *)(var_s1_4) + 0x120));
            var_s1_4 += 0x254;
            *var_s2_2 = ((f32) (*(s16 *)((u8 *)(var_a0_3) + 0x86)) / (f32) var_a1_5) * ((f32) temp_v0_5 * 0.000030517578f);
            var_s2_2 += 4;
        } while (var_s0_3 < *D_00164ACC);
    }
    temp_v1_4 = temp_v0_4 - 1;
    var_s0_4 = 0;
    if (temp_v1_4 > 0) {
        var_t1 = 1;
        do {
            var_t0 = var_t1;
            if (var_t1 < temp_v0_4) {
                var_v0 = var_t0 * 4;
                do {
                    temp_a2_2 = sp + (var_s0_4 * 4);
                    temp_a3_2 = sp + var_v0;
                    temp_a1 = *temp_a2_2;
                    temp_a0 = *temp_a3_2;
                    var_t0 += 1;
                    if (sp40[temp_a1] < sp40[temp_a0]) {
                        *temp_a2_2 = temp_a0;
                        *temp_a3_2 = temp_a1;
                    }
                    var_v0 = var_t0 * 4;
                } while (var_t0 < temp_v0_4);
            }
            var_s0_4 = var_t1;
            var_t1 = var_s0_4 + 1;
        } while (var_s0_4 < temp_v1_4);
    }
    switch ((*(s32 *)((u8 *)(D_001655C8) + 8))) {      
    case 0:
        var_f22 = 0.3f;
        break;
    case 1:
        var_f22 = 0.5f;
        break;
    case 2:
        var_f22 = 0.1f;
        break;
    }
    var_s0_5 = 0;
    if (*D_00164ACC > 0) {
        var_a0_4 = sp;
        do {
            temp_f1 = (f32) var_s0_5;
            temp_v0_6 = *var_a0_4;
            var_s0_5 += 1;
            var_a0_4 += 4;
            temp_f1_2 = ((0.5f / (f32) *D_00164ACC) * temp_f1) + var_f22;
            temp_s1 = (temp_v0_6 * 0x254) + &D_00162468;
            (*(f32 *)((u8 *)(temp_s1) + 0xC8)) = temp_f1_2;
            (*(f32 *)((u8 *)(temp_s1) + 0xC4)) = (f32) (200.0f - (temp_f1_2 * 200.0f));
        } while (var_s0_5 < *D_00164ACC);
    }
}
