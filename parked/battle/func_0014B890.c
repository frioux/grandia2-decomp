/* Parked: score 8906. m2c draft made to compile (levers only), not yet worked on by hand. */
#include "common.h"

extern s32 func_0014B378();
extern s32 func_0014B630();
extern s32 D_00161B18;
extern s32 D_00163708;
extern s32 D_00164AC8;
extern s32 D_00164AD0;
extern s32 D_00164AD8;
extern s32 D_00164AF8;
extern u8 D_001655D8;

void func_0014B890(s32 arg0) {
    u8 sp[32];
    s32 *var_a2;
    s32 *var_s0;
    s32 *var_s2_3;
    s32 *var_v1;
    f32 temp_f0;
    f32 temp_f0_2;
    f32 temp_f0_3;
    f32 temp_f1;
    f32 temp_f1_2;
    s32 *temp_a2;
    s32 *temp_a3;
    s32 *temp_s2;
    s32 *temp_v1_3;
    s32 *var_a0;
    s32 *var_a2_2;
    s32 *var_s0_2;
    s32 *var_s1;
    s32 *var_v1_3;
    s32 temp_a0;
    s32 temp_a1_2;
    s32 temp_s0_2;
    s32 temp_s3;
    s32 temp_v0;
    s32 temp_v0_2;
    s32 temp_v0_3;
    s32 temp_v0_4;
    s32 temp_v1;
    s32 temp_v1_2;
    s32 temp_v1_4;
    s32 var_a1;
    s32 var_a1_2;
    s32 var_a1_3;
    s32 var_a1_4;
    s32 var_a3;
    s32 var_a3_2;
    s32 var_s1_2;
    s32 var_s1_3;
    s32 var_s1_4;
    s32 var_s1_5;
    s32 var_s1_6;
    s32 var_s1_7;
    s32 var_s2;
    s32 var_s2_2;
    s32 var_s3;
    s32 var_s4;
    s32 var_t0;
    s32 var_t1;
    s32 var_v0;
    u8 *var_v1_2;
    u8 *temp_a1;
    u8 *temp_s0;
    u8 *temp_s2_2;
    var_v1 = &D_00161B18;
    var_s2 = 0;
    do {
        *((s32 *) (((u8 *) var_v1) + 0)) = var_s2;
        *((s32 *) (((u8 *) var_v1) + 0x48)) = 0;
        var_s2 += 1;
        *((s32 *) (((u8 *) var_v1) + 4)) = 0;
        var_v1 += 0x254;
    }
    while (var_s2 < 0xC);
    var_s4 = 0;
    var_s2_2 = 0;
    var_v1_2 = &D_001655D8;
    do {
        if ((*var_v1_2) != 0) {
            var_s1 = &D_00163708;
            var_a3 = 0;
            temp_s0 = (var_s4 * 0x254) + (&D_00161B18);
            if (D_00163708 != (*var_v1_2)) {
                var_s3 = var_s2_2 + 1;
                loop_6:
                var_a3 += 1;
                var_a1 = var_a3 < 4;
                var_s1 += 0xE0;
                if (var_a1 != 0) {
                    if ((*var_s1) == (&D_001655D8)[var_s2_2]) {
                        goto block_10;
                    }
                    goto loop_6;
                }
            } else {
                var_s3 = var_s2_2 + 1;
                var_a1 = 1;
                block_10:
                if (var_a1 != 0) {
                    *((s32 *) (((u8 *) temp_s0) + 8)) = 5;
                    *((void **) (((u8 *) temp_s0) + 0x120)) = (void *) ((var_a3 * 0xE0) + (&D_00163708));
                    func_0014B378(temp_s0, var_s1, &D_00163708, var_a3);
                    temp_a1 = *((void **) (((u8 *) var_s1) + 0x38));
                    temp_v1 = *((s32 *) (((u8 *) var_s1) + 0x70));
                    *((s32 *) (((u8 *) temp_s0) + 0x20)) = (s32) (*((s32 *) (((u8 *) var_s1) + 8)));
                    *((s32 **) (((u8 *) temp_s0) + 0x24)) = (s32 *) (var_s1 + 0x20);
                    *((s32 *) (((u8 *) temp_s0) + 0x30)) = temp_v1;
                    *((void **) (((u8 *) temp_s0) + 0x28)) = temp_a1;
                    *((s32 *) (((u8 *) temp_s0) + 0x34)) = temp_v1;
                    *((s32 *) (((u8 *) temp_s0) + 0x40)) = 0;
                    *((s32 *) (((u8 *) temp_s0) + 0x38)) = 0;
                    *((s32 *) (((u8 *) temp_s0) + 0x2C)) = 0;
                    *((s32 *) (((u8 *) temp_s0) + 0x38)) = 0;
                    var_s4 += 1;
                    *((s32 *) (((u8 *) temp_s0) + 0x40)) = 0;
                    *((s32 *) (((u8 *) temp_s0) + 0x44)) = 0;
                    *((s32 *) (((u8 *) temp_s0) + 0x48)) = 0x80;
                    *((s32 *) (((u8 *) temp_s0) + 0x54)) = 0;
                    *((s32 *) (((u8 *) temp_s0) + 0x48)) = 0;
                    *((s32 *) (((u8 *) temp_s0) + 0x100)) = 0;
                    *((s32 *) (((u8 *) temp_s0) + 0x104)) = 0;
                    *((f32 *) (((u8 *) temp_s0) + 0x3C)) = 0.5f;
                    (*((s32 (**)()) (((u8 *) var_s1) + 0x14)))(temp_s0, 0x80, *((s32 *) (((u8 *) temp_a1) + 4)));
                    *((s32 *) (((u8 *) temp_s0) + 0x48)) = 1;
                    *((s32 *) (((u8 *) temp_s0) + 0xEC)) = 0;
                    *(((*((s32 *) (((u8 *) temp_s0) + 0))) * 4) + (&D_00164AF8)) = 0;
                    *((s32 *) (((u8 *) temp_s0) + 0xF0)) = 0;
                    *((s32 *) (((u8 *) temp_s0) + 0xF4)) = 0;
                    *((s32 *) (((u8 *) temp_s0) + 0xF8)) = 0;
                    *((s32 *) (((u8 *) temp_s0) + 0xFC)) = 0;
                    *((s32 *) (((u8 *) temp_s0) + 0xDC)) = 0x80;
                    *((s32 *) (((u8 *) temp_s0) + 0xE0)) = 0;
                    *((s32 *) (((u8 *) temp_s0) + 0xAC)) = 0;
                    *((s32 *) (((u8 *) temp_s0) + 0xA4)) = 0;
                    *((s32 *) (((u8 *) temp_s0) + 0xA8)) = 0;
                    *((s32 *) (((u8 *) temp_s0) + 0xB0)) = 0;
                    *((f32 *) (((u8 *) temp_s0) + 0xBC)) = 1.0f;
                    *((f32 *) (((u8 *) temp_s0) + 0xB8)) = 1.0f;
                    *((f32 *) (((u8 *) temp_s0) + 0xB4)) = 1.0f;
                    *((f32 *) (((u8 *) temp_s0) + 0x1C)) = 0.0f;
                    *((f32 *) (((u8 *) temp_s0) + 0x18)) = 0.0f;
                    *((f32 *) (((u8 *) temp_s0) + 0x14)) = 0.0f;
                    *((f32 *) (((u8 *) temp_s0) + 0x10)) = 0.0f;
                    *((f32 *) (((u8 *) temp_s0) + 0xC)) = 1.0f;
                    *((s32 *) (((u8 *) temp_s0) + 0xC0)) = 0;
                    *((f32 *) (((u8 *) temp_s0) + 0xD0)) = 0.0f;
                    *((f32 *) (((u8 *) temp_s0) + 0xD4)) = 1.0f;
                    *((s32 *) (((u8 *) temp_s0) + 0xD8)) = 0;
                    *((s32 *) (((u8 *) temp_s0) + 0x4C)) = 0;
                    *((s32 *) (((u8 *) temp_s0) + 0x60)) = 0;
                    *((s32 *) (((u8 *) temp_s0) + 0x64)) = 0;
                    *((s32 *) (((u8 *) temp_s0) + 0x6C)) = 0;
                    func_0014B630(temp_s0, var_s1);
                    goto block_13;
                }
            }
        } else {
            var_s3 = var_s2_2 + 1;
            block_13:
            *((var_s2_2 * 4) + (&D_00164AD8)) = 0;
        }
        var_s2_2 = var_s3;
        var_v1_2 = &(&D_001655D8)[var_s2_2];
    }
    while (var_s2_2 < 4);
    D_00164AC8 = var_s4;
    D_00164AD0 = var_s4;
    var_s0 = &D_00161B18;
    var_s1_2 = 3;
    do {
        if ((*((s32 *) (((u8 *) var_s0) + 0x48))) <= 0) {
            var_s1_2 -= 1;
        } else
            if ((*((s32 *) (((u8 *) var_s0) + 0x134))) > 0) {
            var_s1_2 -= 1;
        } else {
            *((s32 *) (((u8 *) var_s0) + 0x134)) = 0;
            *((s32 *) (((u8 *) var_s0) + 0x1C0)) = 0x80;
            *((s32 *) (((u8 *) var_s0) + 0x48)) = 2;
            *((s32 *) (((u8 *) var_s0) + 0x54)) = 0;
            *((s32 *) (((u8 *) var_s0) + 0x48)) = 0;
            *((s32 *) (((u8 *) var_s0) + 0x100)) = 0;
            *((s32 *) (((u8 *) var_s0) + 0x104)) = 0;
            (*((s32 (**)()) (((u8 *) (*((void **) (((u8 *) var_s0) + 0x120)))) + 0x14)))(var_s0, 2);
            *((s32 *) (((u8 *) var_s0) + 0x48)) = 2;
            *((f32 *) (((u8 *) var_s0) + 0xC8)) = 1.0f;
            var_s1_2 -= 1;
            temp_f0 = ((f32) (*((s32 (**)()) 0x101970))()) * 0.000030517578f;
            D_00164AC8 -= 1;
            *((s32 *) (((u8 *) var_s0) + 0xA8)) = (s32) (temp_f0 * 65536.0f);
        }
        var_s0 += 0x254;
    }
    while (var_s1_2 >= 0);
    var_a1_2 = 0;
    if (D_00164AD0 > 0) {
        var_v1_3 = sp;
        do {
            *var_v1_3 = var_a1_2;
            var_a1_2 += 1;
            var_v1_3 += 4;
        }
        while (var_a1_2 < D_00164AD0);
    }
    var_a1_3 = 0;
    if (D_00164AD0 > 0) {
        temp_v0 = D_00164AC8;
        do {
            temp_s3 = var_a1_3 + 1;
            var_s1_3 = temp_s3;
            if (temp_s3 < temp_v0) {
                temp_s2 = sp + (var_a1_3 * 4);
                var_s0_2 = (temp_s3 * 4) + sp;
                do {
                    if ((((f32) (*((s32 (**)()) 0x101970))()) * 0.000030517578f) < 0.5f) {
                        temp_v1_2 = *temp_s2;
                        *temp_s2 = *var_s0_2;
                        *var_s0_2 = temp_v1_2;
                    }
                    var_s1_3 += 1;
                    var_s0_2 += 4;
                }
                while (var_s1_3 < D_00164AC8);
            }
            var_a1_3 = temp_s3;
        }
        while (var_a1_3 < D_00164AD0);
    }
    var_a2 = &D_00161B18;
    var_a1_4 = 0;
    if (D_00164AD0 > 0) {
        do {
            temp_v1_3 = sp + (var_a1_4 * 4);
            var_a1_4 += 1;
            temp_v0_2 = (*temp_v1_3) * 8;
            temp_f0_2 = *((f32 *) ((((u8 *) arg0) + 0x40) + temp_v0_2));
            *((f32 *) (((u8 *) var_a2) + 0x90)) = 0.0f;
            *((f32 *) (((u8 *) var_a2) + 0x8C)) = temp_f0_2;
            *((f32 *) (((u8 *) var_a2) + 0x80)) = temp_f0_2;
            *((f32 *) (((u8 *) var_a2) + 0x84)) = 0.0f;
            temp_f0_3 = *((f32 *) ((((u8 *) arg0) + 0x44) + temp_v0_2));
            *((f32 *) (((u8 *) var_a2) + 0x94)) = temp_f0_3;
            *((f32 *) (((u8 *) var_a2) + 0x88)) = temp_f0_3;
            var_a2 += 0x254;
        }
        while (var_a1_4 < D_00164AD0);
    }
    var_a3_2 = 0;
    var_s2_3 = &D_00161B18;
    if (D_00164AC8 > 0) {
        var_s1_4 = D_00164AC8;
        var_a2_2 = sp;
        do {
            if ((*((s32 *) (((u8 *) var_s2_3) + 0x48))) >= 0x40) {
                var_s1_4 -= 1;
                *var_a2_2 = *((s32 *) (((u8 *) var_s2_3) + 0));
                var_a3_2 += *((s16 *) (((u8 *) (*((void **) (((u8 *) (*((void **) (((u8 *) var_s2_3) + 0x120)))) + 0x10)))) + 0x2C));
                var_a2_2 += 4;
            }
            var_s2_3 += 0x254;
        }
        while (var_s1_4 != 0);
    }
    var_s1_5 = 0;
    if (D_00164AC8 > 0) {
        do {
            temp_s0_2 = var_s1_5 * 4;
            temp_v1_4 = *(sp + temp_s0_2);
            var_s1_5 += 1;
            *(((s32 *) (sp + 0x10)) + temp_s0_2) = (((f32) (*((s16 *) (((u8 *) (*((void **) (((u8 *) (*((void **) (((u8 *) ((temp_v1_4 * 0x254) + (&D_00161B18))) + 0x120)))) + 0x10)))) + 0x2C)))) / ((f32) var_a3_2)) * (((f32) (*((s32 (**)()) 0x101970))(&D_00161B18, 0x254)) * 0.000030517578f);
        }
        while (var_s1_5 < D_00164AC8);
    }
    temp_v0_3 = D_00164AC8 - 1;
    var_s1_6 = 0;
    if (temp_v0_3 > 0) {
        var_t1 = 1;
        do {
            var_t0 = var_t1;
            if (var_t1 < D_00164AC8) {
                var_v0 = var_t0 * 4;
                do {
                    temp_a2 = sp + (var_s1_6 * 4);
                    temp_a3 = sp + var_v0;
                    temp_a1_2 = *temp_a2;
                    temp_a0 = *temp_a3;
                    var_t0 += 1;
                    if (((s32 *) (sp + 0x10))[temp_a1_2] < ((s32 *) (sp + 0x10))[temp_a0]) {
                        *temp_a2 = temp_a0;
                        *temp_a3 = temp_a1_2;
                    }
                    var_v0 = var_t0 * 4;
                }
                while (var_t0 < D_00164AC8);
            }
            var_s1_6 = var_t1;
            var_t1 = var_s1_6 + 1;
        }
        while (var_s1_6 < temp_v0_3);
    }
    var_s1_7 = 0;
    if (D_00164AC8 > 0) {
        var_a0 = sp;
        do {
            temp_f1 = (f32) var_s1_7;
            temp_v0_4 = *var_a0;
            var_s1_7 += 1;
            var_a0 += 4;
            temp_f1_2 = (temp_f1 + 0.5f) * 0.25f;
            temp_s2_2 = (temp_v0_4 * 0x254) + (&D_00161B18);
            *((f32 *) (((u8 *) temp_s2_2) + 0xC8)) = temp_f1_2;
            *((f32 *) (((u8 *) temp_s2_2) + 0xC4)) = (f32) (200.0f - (temp_f1_2 * 200.0f));
        }
        while (var_s1_7 < D_00164AC8);
    }
}
