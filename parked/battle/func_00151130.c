/* Parked: score 10405. m2c draft made to compile (levers only), not yet worked on by hand. */
#include "common.h"

extern s32 D_00161B18;
extern s32 D_00165648;
extern s32 D_00166088;
extern s32 D_0016B958;
extern char D_001660B8[];
extern s32 D_001661B0;
extern s32 KeyListFind();
extern s32 SePlay();
extern s32 ShakeOffset();
extern s32 func_0011A2C8();
extern s32 func_0011E278();
extern s32 func_0012A5B0();
extern s32 func_00136A68();

void func_00151130(void *arg0) {
    f32 *temp_s1;
    f32 temp_f0;
    f32 temp_f12;
    f32 temp_f1;
    f32 temp_f20;
    f32 var_f0;
    f32 var_f1;
    f32 var_f1_2;
    s32 temp_a0;
    s32 temp_a0_2;
    s32 temp_a0_3;
    s32 temp_a1;
    s32 temp_v0_2;
    s32 temp_v0_3;
    s32 temp_v1;
    s32 temp_v1_2;
    s32 temp_v1_3;
    u8 *temp_s2;
    u8 *temp_v0;
    temp_v1 = *((s32 *) (((u8 *) arg0) + 0x50));
    temp_s2 = *((void **) (((u8 *) arg0) + 0x120));
    switch (temp_v1) {
        case 0:
            temp_v1_2 = *((s32 *) (((u8 *) arg0) + 0x54));
            switch (temp_v1_2) {
            default:
                break;
                temp_f1 = *((f32 *) (((u8 *) arg0) + 0x68));
                if (temp_f1 > 0.0f) {
                if ((*((s32 *) (((u8 *) arg0) + 0x60))) & 2) {
                    var_f0 = 0.25f;
                } else {
                    var_f0 = 3.0f;
                }
                *((f32 *) (((u8 *) arg0) + 0x68)) = (f32) (temp_f1 - var_f0);
                func_0012A5B0(arg0, (*((s32 *) (((u8 *) arg0) + 0xA8))) + 0x8000, 3, *((f32 *) (((u8 *) arg0) + 0x68)));
            }
                if (KeyListFind((s32) arg0, 2, 0) != 0) {
                *((s32 *) (((u8 *) arg0) + 0x3C)) = 0;
                if ((*((s32 *) (((u8 *) arg0) + 0x1C0))) & 6) {
                    *((s32 *) (((u8 *) arg0) + 0x54)) = 0;
                    *((s32 *) (((u8 *) arg0) + 0x50)) = (s32) ((*((s32 *) (((u8 *) arg0) + 0x50))) + 1);
                    return;
                }
                (&D_001661B0)[*((s32 *) (((u8 *) arg0) + 0))] = 0x1E;
                func_0011A2C8(arg0, 0x40);
                return;
            }
                return;
            case 0:
                if (!((*((s32 *) (((u8 *) arg0) + 0x1C0))) & 6)) {
                SePlay((*((((*((s32 *) (((u8 *) temp_s2) + 0))) - 1) * 4) + (&D_0016B958))) + 9, arg0 + 0x80);
            }
                temp_a0 = *((s32 *) (((u8 *) arg0) + 0));
                temp_a1 = temp_a0 * 4;
                if ((*(temp_a1 + D_001660B8)) > 0) {
                temp_s1 = temp_a1 + (&D_00166088);
                if ((*temp_s1) > 0.0f) {
                    if (((((f32) (*((s32 (**)()) 0x101970))(temp_a0, temp_a1)) * 0.000030517578f) <= (*temp_s1)) && (D_00165648 == 0xC)) {
                        temp_a0_2 = *(((*((s32 *) (((u8 *) arg0) + 0))) * 4) + D_001660B8);
                        func_0011E278(((temp_a0_2 >> 0x10) * 0x254) + (&D_00161B18), (s32) (((f32) (temp_a0_2 & 0xFFFF)) * 0.1f), 1);
                    }
                }
                *(((*((s32 *) (((u8 *) arg0) + 0))) * 4) + D_001660B8) = 0;
            }
                temp_v0 = *((void **) (((u8 *) temp_s2) + 0x5C));
                temp_v1_3 = *((s32 *) (((u8 *) temp_s2) + 0x94));
                temp_a0_3 = *((s32 *) (((u8 *) temp_v0) + 4));
                *((s32 *) (((u8 *) arg0) + 0x30)) = temp_v1_3;
                *((f32 *) (((u8 *) arg0) + 0x38)) = 0.0f;
                *((void **) (((u8 *) arg0) + 0x28)) = temp_v0;
                *((s32 *) (((u8 *) arg0) + 0x34)) = temp_v1_3;
                *((f32 *) (((u8 *) arg0) + 0x40)) = 0.0f;
                if (temp_a0_3 >= 0) {
                var_f1 = (f32) temp_a0_3;
            } else {
                var_f1 = 2.0f * ((f32) ((temp_a0_3 & 1) | (((u32) temp_a0_3) >> 1)));
            }
                temp_f0 = var_f1 - 1.0f;
                *((s32 *) (((u8 *) arg0) + 0x34)) = 0;
                *((s32 *) (((u8 *) arg0) + 0x84)) = 0;
                *((s32 *) (((u8 *) arg0) + 0x54)) = (s32) ((*((s32 *) (((u8 *) arg0) + 0x54))) + 1);
                *((f32 *) (((u8 *) arg0) + 0x40)) = temp_f0;
                *((f32 *) (((u8 *) arg0) + 0x44)) = temp_f0;
                *((s32 *) (((u8 *) arg0) + 0x4C)) = 0;
            case 1:
                temp_f20 = (*((f32 (**)()) 0x100A44))(*((s32 *) (((u8 *) arg0) + 0xA8))) * 5.0f;
                ShakeOffset(arg0, temp_f20, 0.0f, (*((f32 (**)()) 0x100598))(*((s32 *) (((u8 *) arg0) + 0xA8)), temp_f20) * 5.0f);
                if ((*((s32 *) (((u8 *) arg0) + 0x4C))) >= 7) {
                *((f32 *) (((u8 *) arg0) + 0x98)) = 0.0f;
                *((s32 *) (((u8 *) arg0) + 0x4C)) = -1;
                *((s32 *) (((u8 *) arg0) + 0x54)) = (s32) ((*((s32 *) (((u8 *) arg0) + 0x54))) + 1);
                *((f32 *) (((u8 *) arg0) + 0xA0)) = 0.0f;
                *((f32 *) (((u8 *) arg0) + 0x9C)) = 0.0f;
                return;
            }
                break;
        }
            break;
        case 1:
            temp_v0_2 = *((s32 *) (((u8 *) arg0) + 0x54));
            if (temp_v0_2 == 0) {
            *((s32 *) (((u8 *) arg0) + 0x54)) = temp_v1;
            *((f32 *) (((u8 *) arg0) + 0x108)) = 0.0f;
            goto block_41;
        }
            if (temp_v0_2 != temp_v1) {
            return;
        }
            block_41:
        temp_f12 = *((f32 *) (((u8 *) arg0) + 0x68));
            if (temp_f12 > 0.0f) {
            func_0012A5B0(arg0, (*((s32 *) (((u8 *) arg0) + 0xA8))) + 0x8000, 3);
            *((f32 *) (((u8 *) arg0) + 0x68)) = (f32) ((*((f32 *) (((u8 *) arg0) + 0x68))) - 1.0f);
        }
            if (D_00165648 == 0xC) {
            var_f1_2 = *((f32 *) (((u8 *) arg0) + 0x108));
            if (var_f1_2 >= 0.0f) {
                if (var_f1_2 >= 68.0f) {
                    func_00136A68(*((s32 *) (((u8 *) arg0) + 0)));
                    *((f32 *) (((u8 *) arg0) + 0x108)) = -1.0f;
                    var_f1_2 = -1.0f;
                }
                *((f32 *) (((u8 *) arg0) + 0x108)) = (f32) (var_f1_2 + 1.0f);
            }
            temp_v0_3 = (*((s32 *) (((u8 *) arg0) + 0x218))) - 1;
            *((s32 *) (((u8 *) arg0) + 0x218)) = temp_v0_3;
            if (temp_v0_3 <= 0) {
                *((s32 *) (((u8 *) arg0) + 0x1C0)) = (s32) ((*((s32 *) (((u8 *) arg0) + 0x1C0))) & (~6));
            }
        }
            if (!((*((s32 *) (((u8 *) arg0) + 0x1C0))) & 6)) {
            func_0011A2C8(arg0, 0x40);
            return;
        }
            break;
    }
}
