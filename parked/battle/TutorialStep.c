/* Parked: score 8750. m2c draft made to compile (levers only), not yet worked on by hand. */
#include "common.h"

extern s32 D_00161808;
extern u32 D_00161818;
extern char D_00165B30[];
extern s32 TutorialCondition(u32);
extern s32 func_00117270(s32, s32, s32);
extern s32 func_001173A0(s32, s32);
extern s32 func_00117848(s32, s32, s32, s32);
extern s32 func_001395F8(s32);

void TutorialStep(void) {
    f32 temp_f0;
    f32 temp_f0_2;
    f32 temp_f1;
    f32 temp_f2;
    f32 temp_f5;
    f32 temp_f6;
    f32 temp_f7;
    f32 temp_f8;
    s32 temp_a0_3;
    s32 temp_a0_4;
    s32 temp_v1_2;
    s32 temp_v1_3;
    u32 temp_a0_2;
    u8 temp_v1;
    u8 var_a0;
    u8 *temp_a0;
    u8 *temp_a0_5;
    u8 *temp_a0_6;
    u8 *temp_a0_7;
    u8 *temp_a1;
    u8 *temp_a1_2;
    u8 *temp_a1_3;
    u8 *temp_a1_4;
    u8 *temp_a2;
    u8 *temp_a2_2;
    u8 *temp_a2_3;
    u8 *temp_a3;
    u8 *temp_a3_2;
    u8 *temp_s0;
    u8 *temp_s1;
    u8 *temp_t1;
    u8 *temp_v0;
    u8 *temp_v0_2;
    u8 *var_t0;
    u8 *var_v0;
    u8 *var_v0_2;
    temp_s0 = *((void **) 0x170900);
    loop_1:
    var_t0 = *((void **) (((u8 *) temp_s0) + 0x14));
    temp_v1 = *((u8 *) (((u8 *) var_t0) + 0));
    temp_a2 = var_t0;
    switch (temp_v1) {
        case 0:
            var_v0 = var_t0 - 1;
            if ((*((u8 *) (((u8 *) temp_a2) + 1))) == 0) {
            if ((*((s32 *) (((u8 *) temp_s0) + 4))) == 0) {
                func_00117848(1, 0, -0x01000000, 0x3C);
                *((s32 *) (((u8 *) temp_s0) + 4)) = 0x3C;
                return;
            }
            return;
        }
            block_43:
        var_t0 = var_v0;
            *((void **) (((u8 *) temp_s0) + 0x14)) = var_v0;
            block_52:
        var_v0_2 = var_t0 + 0x841;
            block_53:
        *((void **) (((u8 *) temp_s0) + 0x14)) = var_v0_2;
            goto loop_1;
        case 2:
            *((s32 *) (((u8 *) temp_s0) + 0)) = (s32) ((*((s32 *) (((u8 *) temp_s0) + 0))) + 1);
            if ((*((s32 *) (((u8 *) temp_s0) + 0x24))) < 2) {
            *((s32 *) (((u8 *) temp_s0) + 0x8C)) = 0;
            *((s32 *) (((u8 *) temp_s0) + 0x10)) = 0;
            *((s32 *) (((u8 *) temp_s0) + 0xC)) = 0;
            *((s32 *) (((u8 *) temp_s0) + 0x24)) = 2;
            func_001173A0(0, 0x200);
            func_001173A0(1, 0x200);
            func_001173A0(2, 0x200);
            *((void **) (((u8 *) temp_s0) + 0x14)) = (void *) ((*((void **) (((u8 *) temp_s0) + 0x14))) + 2);
            return;
        }
            *((s32 *) (((u8 *) temp_s0) + 0x24)) = 1;
            *((s32 *) (((u8 *) (&D_00161808)) + 8)) = 0;
            *((s32 *) (((u8 *) (&D_00161808)) + 0x14)) = 0;
            *((s32 *) (((u8 *) (&D_00161808)) + 0x10)) = 0;
            *((s32 *) (((u8 *) temp_s0) + 0x8C)) = 0x3F800000;
            block_9:
        *((s32 *) (((u8 *) temp_s0) + 8)) = 0;
            goto block_52;
        case 23:
            temp_a0 = temp_a2 + 2;
            temp_a1 = temp_a2 + 4;
            *((void **) (((u8 *) temp_s0) + 0x14)) = temp_a0;
            var_t0 = temp_a1;
            *((void **) (((u8 *) temp_s0) + 0x14)) = temp_a1;
            *((f32 *) (((u8 *) temp_s0) + 0x28)) = (f32) ((*((u8 *) (((u8 *) temp_a2) + 2))) + ((*((u8 *) (((u8 *) temp_a0) + 1))) << 8));
            *((f32 *) (((u8 *) temp_s0) + 0x2C)) = (f32) ((*((u8 *) (((u8 *) temp_a2) + 4))) + ((*((u8 *) (((u8 *) temp_a1) + 1))) << 8));
            goto block_52;
        case 26:
            if (D_00161818 & 4) {
            *((s32 *) (((u8 *) temp_s0) + 0x10)) = 0;
            *((s32 *) (((u8 *) temp_s0) + 0xC)) = 0;
            func_001173A0(0, 0x200);
            func_001173A0(1, 0x200);
            func_001173A0(2, 0x200);
            *((s32 *) (((u8 *) temp_s0) + 0x30)) = 0;
            var_t0 = *((void **) (((u8 *) temp_s0) + 0x14));
            goto block_52;
        }
            *((s32 *) (((u8 *) temp_s0) + 0x30)) = 2;
            return;
        case 27:
            if (D_00161818 & 4) {
            *((s32 *) (((u8 *) temp_s0) + 0x30)) = 0;
            goto block_52;
        }
            *((s32 *) (((u8 *) temp_s0) + 0x30)) = 1;
            return;
        case 31:
            var_v0_2 = var_t0 + 2;
            if ((*((s32 *) (((u8 *) temp_s0) + 0xC))) > 0) {
            *((s32 *) (((u8 *) temp_s0) + 0xC)) = 0;
            *((s32 *) (((u8 *) temp_s0) + 0x10)) = (s32) ((*((s32 *) (((u8 *) temp_s0) + 0x10))) + 1);
            goto block_52;
        }
            goto block_53;
        case 22:
            temp_a1_2 = temp_a2 + 4;
            *((void **) (((u8 *) temp_s0) + 0x14)) = temp_a1_2;
            temp_a0_2 = (*((u8 *) (((u8 *) temp_a1_2) + (-2)))) + ((*((u8 *) (((u8 *) temp_a1_2) + (-1)))) << 8);
            switch (temp_a0_2) {
            case 0:
                var_t0 = *((void **) (((u8 *) temp_s0) + 0x14));
                *((s32 *) (((u8 *) temp_s0) + 0x1C)) = (s32) ((*((u8 *) (((u8 *) var_t0) + 0))) + ((*((u8 *) (((u8 *) var_t0) + 1))) << 8));
                goto block_52;
            case 1:
                temp_v0 = *((void **) (((u8 *) temp_s0) + 0x14));
                if (TutorialCondition((*((u8 *) (((u8 *) temp_v0) + 0))) | ((*((u8 *) (((u8 *) temp_v0) + 1))) << 8)) != 0) {
                var_t0 = *((void **) (((u8 *) temp_s0) + 0x14));
                *((s32 *) (((u8 *) temp_s0) + 0)) = (s32) ((*((s32 *) (((u8 *) temp_s0) + 0))) + 1);
                goto block_52;
            }
                *((void **) (((u8 *) temp_s0) + 0x14)) = (void *) ((*((void **) (((u8 *) temp_s0) + 0x14))) - 4);
                return;
            case 2:
                var_t0 = *((void **) (((u8 *) temp_s0) + 0x14));
                temp_a0_3 = (*((u8 *) (((u8 *) var_t0) + 0))) + ((*((u8 *) (((u8 *) var_t0) + 1))) << 8);
                if (temp_a0_3 != 1) {
                if (temp_a0_3 < 2) {
                    if (temp_a0_3 != 0) {
                        *((void **) (((u8 *) temp_s0) + 0x14)) = (void *) (var_t0 + 2);
                    } else {
                        goto block_9;
                    }
                } else {
                    var_v0_2 = var_t0 + 2;
                    if (temp_a0_3 == 2) {
                        goto block_35;
                    }
                    goto block_53;
                }
            } else {
                block_35:
                *((s32 *) (((u8 *) temp_s0) + 8)) = temp_a0_3;
                goto block_52;
            }
                goto loop_1;
            case 3:
                temp_s1 = temp_s0 + 0xA8;
                temp_a0_4 = *((s32 *) (((u8 *) temp_s1) + 4));
                temp_f2 = *((f32 *) (((u8 *) temp_s1) + 8));
                *((f32 *) (((u8 *) temp_s1) + 0x1C)) = (f32) ((((*((f32 *) (((u8 *) temp_s1) + 0x1C))) - temp_f2) * (((f32) temp_a0_4) * 0.0625f)) + temp_f2);
                temp_f5 = *((f32 *) (((u8 *) temp_s1) + 0x2C));
                temp_f7 = *((f32 *) (((u8 *) temp_s1) + 0x20));
                temp_f8 = *((f32 *) (((u8 *) temp_s1) + 0x24));
                temp_f0 = ((*((f32 (**)()) 0x100598))(temp_a0_4 << 0xB, temp_a1_2, temp_a2) + 1.0f) * 0.5f;
                temp_f6 = *((f32 *) (((u8 *) temp_s1) + 0x28));
                temp_t1 = *((void **) (((u8 *) temp_s0) + 0x14));
                temp_f0_2 = (((*((f32 *) (((u8 *) temp_s1) + 0x18))) - temp_f5) * temp_f0) + temp_f5;
                temp_f1 = (((*((f32 *) (((u8 *) temp_s1) + 0x14))) - temp_f6) * temp_f0) + temp_f6;
                *((f32 *) (((u8 *) temp_s1) + 0x2C)) = temp_f0_2;
                *((f32 *) (((u8 *) temp_s1) + 0x20)) = (f32) ((((*((f32 *) (((u8 *) temp_s1) + 0xC))) - temp_f7) * temp_f0) + temp_f7);
                *((f32 *) (((u8 *) temp_s1) + 0x28)) = temp_f1;
                *((f32 *) (((u8 *) temp_s1) + 0x24)) = (f32) ((((*((f32 *) (((u8 *) temp_s1) + 0x10))) - temp_f8) * temp_f0) + temp_f8);
                temp_v1_2 = (*((u8 *) (((u8 *) temp_t1) + 0))) + ((*((u8 *) (((u8 *) temp_t1) + 1))) << 8);
                if (temp_v1_2 == 0) {
                temp_a0_6 = temp_t1 + 8;
                *((s32 *) (((u8 *) temp_s0) + 0xA8)) = 1;
                *((s32 *) (((u8 *) temp_s1) + 4)) = 0x10;
                var_t0 = temp_a0_6;
                *((f32 *) (((u8 *) temp_s1) + 0x18)) = (f32) (2.0f * temp_f0_2);
                *((f32 *) (((u8 *) temp_s1) + 0x14)) = (f32) (2.0f * temp_f1);
                *((f32 *) (((u8 *) temp_s1) + 8)) = 0.0f;
                *((void **) (((u8 *) temp_s0) + 0x14)) = temp_a0_6;
            } else {
                var_v0 = temp_t1 + 8;
                if (temp_v1_2 != 1) {
                    goto block_43;
                }
                temp_a0_5 = temp_t1 + 2;
                *((s32 *) (((u8 *) temp_s0) + 0xA8)) = 2;
                *((void **) (((u8 *) temp_s0) + 0x14)) = temp_a0_5;
                temp_a2_2 = temp_t1 + 4;
                *((s32 *) (((u8 *) temp_s1) + 4)) = 0x10;
                temp_a3 = temp_t1 + 6;
                *((f32 *) (((u8 *) temp_s1) + 8)) = 1.0f;
                temp_a1_3 = temp_t1 + 8;
                var_t0 = temp_a1_3;
                *((void **) (((u8 *) temp_s0) + 0x14)) = temp_a2_2;
                *((f32 *) (((u8 *) temp_s1) + 0xC)) = (f32) ((*((u8 *) (((u8 *) temp_t1) + 2))) + ((*((u8 *) (((u8 *) temp_a0_5) + 1))) << 8));
                *((void **) (((u8 *) temp_s0) + 0x14)) = temp_a3;
                *((f32 *) (((u8 *) temp_s1) + 0x10)) = (f32) ((*((u8 *) (((u8 *) temp_t1) + 4))) + ((*((u8 *) (((u8 *) temp_a2_2) + 1))) << 8));
                *((void **) (((u8 *) temp_s0) + 0x14)) = temp_a1_3;
                *((f32 *) (((u8 *) temp_s1) + 0x14)) = (f32) ((*((u8 *) (((u8 *) temp_t1) + 6))) + ((*((u8 *) (((u8 *) temp_a3) + 1))) << 8));
                *((f32 *) (((u8 *) temp_s1) + 0x18)) = (f32) ((*((u8 *) (((u8 *) temp_t1) + 8))) + ((*((u8 *) (((u8 *) temp_a1_3) + 1))) << 8));
            }
                goto block_52;
            case 4:
                temp_a2_3 = *((void **) (((u8 *) temp_s0) + 0x14));
                temp_a3_2 = temp_s0 + 0xD8;
                temp_v1_3 = (*((u8 *) (((u8 *) temp_a2_3) + 0))) + ((*((u8 *) (((u8 *) temp_a2_3) + 1))) << 8);
                *((s32 *) (((u8 *) temp_s0) + 0xD8)) = temp_v1_3;
                if ((temp_v1_3 & 0xFF00) == 0x100) {
                func_001395F8((s32) (((u32) (temp_v1_3 & 0xF0)) >> 4));
                var_v0 = (*((void **) (((u8 *) temp_s0) + 0x14))) + 4;
                goto block_43;
            }
                temp_a0_7 = temp_a2_3 + 2;
                temp_a1_4 = temp_a2_3 + 4;
                *((void **) (((u8 *) temp_s0) + 0x14)) = temp_a0_7;
                var_t0 = temp_a1_4;
                *((void **) (((u8 *) temp_s0) + 0x14)) = temp_a1_4;
                *((f32 *) (((u8 *) temp_a3_2) + 8)) = (f32) ((*((u8 *) (((u8 *) temp_a2_3) + 2))) + ((*((u8 *) (((u8 *) temp_a0_7) + 1))) << 8));
                *((f32 *) (((u8 *) temp_a3_2) + 0xC)) = (f32) ((*((u8 *) (((u8 *) temp_a2_3) + 4))) + ((*((u8 *) (((u8 *) temp_a1_4) + 1))) << 8));
                goto block_52;
            case 5:
                var_t0 = *((void **) (((u8 *) temp_s0) + 0x14));
                *D_00165B30 = (*((u8 *) (((u8 *) var_t0) + 0))) + ((*((u8 *) (((u8 *) var_t0) + 1))) << 8);
                goto block_52;
            case 6:
                temp_v0_2 = *((void **) (((u8 *) temp_s0) + 0x14));
                *((void **) (((u8 *) temp_s0) + 0x14)) = (void *) (temp_v0_2 + 2);
                *((s32 *) (((u8 *) temp_s0) + 0x34)) = (s32) (((*((u8 *) (((u8 *) temp_v0_2) + 0))) + ((*((u8 *) (((u8 *) temp_v0_2) + 1))) << 8)) - 1);
                return;
            default:
                break;
                var_t0 = temp_a1_2;
                goto block_52;
        }
            break;
        default:
            break;
            if (((u8) (*((u8 *) (((u8 *) temp_a2) + 1)))) >= 0xF0U) {
            *((void **) (((u8 *) temp_s0) + 0x14)) = (void *) (var_t0 + 2);
            var_a0 = (*((u8 *) (((u8 *) var_t0) + 0))) | ((*((u8 *) (((u8 *) var_t0) + 1))) << 8);
        } else {
            var_a0 = *((u8 *) (((u8 *) var_t0) + 0));
            *((void **) (((u8 *) temp_s0) + 0x14)) = (void *) (var_t0 + 1);
        }
            *((s32 *) (((u8 *) temp_s0) + 0xC)) = (s32) ((*((s32 *) (((u8 *) temp_s0) + 0xC))) + func_00117270((s32) var_a0, *((s32 *) (((u8 *) temp_s0) + 0x10)), *((s32 *) (((u8 *) temp_s0) + 0xC))));
            return;
    }
}
