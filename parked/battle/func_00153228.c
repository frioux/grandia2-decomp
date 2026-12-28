/* Parked: score 16670. m2c draft made to compile (levers only), not yet worked on by hand. */
#include "common.h"

extern s32 *D_00161874;
extern s32 D_00161B00;
extern u8 *gItems;
extern s32 BattleFree();
extern s32 CameraStart();
extern s32 KeyListFind();
extern s32 MessageShow();
extern u8 *PackEntry();
extern s32 func_0010D5D8();
extern s32 func_0010DB98();
extern s32 *func_0010F410();
extern s32 *func_0010F748();
extern s32 func_0010F7F0();
extern s32 func_0011A2C8();
extern s32 func_0011A370();
extern s32 func_0011A400();
extern s32 func_0011BA20();
extern s32 func_00153748();
extern s32 func_001537E0();
extern s32 func_00153840();

void func_00153228(void *arg0, s32 arg1, s32 arg2, s32 arg3) {
    u8 sp[16];
    f32 temp_f0;
    f32 var_f1;
    f32 var_f1_2;
    s32 temp_a0;
    s32 temp_a0_2;
    s32 temp_a0_3;
    s32 temp_v0;
    s32 temp_v0_4;
    s32 temp_v1;
    s32 temp_v1_4;
    s32 var_v0;
    s8 temp_v1_5;
    s8 temp_v1_6;
    u8 *temp_s0;
    u8 *temp_s0_2;
    u8 *temp_s1;
    u8 *temp_s3;
    u8 *temp_v0_2;
    u8 *temp_v0_3;
    u8 *temp_v0_5;
    u8 *temp_v1_2;
    u8 *temp_v1_3;
    u8 *var_s0;
    s16 temp_new;
    var_s0 = *((void **) (((u8 *) arg0) + 0x118));
    temp_a0 = *((s32 *) (((u8 *) arg0) + 0x50));
    temp_s3 = *((void **) (((u8 *) arg0) + 0x120));
    temp_new = ((u8 *) arg0) + 0x4C;
    switch (temp_a0) {
        case 0:
            *((f32 *) (((u8 *) arg0) + 0xC8)) = 0.0f;
            *((f32 *) (((u8 *) arg0) + 0xCC)) = 0.0f;
            func_0011A370(arg0);
            MessageShow(gItems + ((*((s32 *) (((u8 *) arg0) + 0x78))) * 0x50), 0x12, 0xB4);
            CameraStart(0, 0, arg0, func_00153840);
            block_15:
        *((s32 *) (((u8 *) arg0) + 0x54)) = 0;
            *((s32 *) (((u8 *) arg0) + 0x50)) = (s32) ((*((s32 *) (((u8 *) arg0) + 0x50))) + 1);
            return;
        case 1:
            temp_v0 = *((s32 *) (((u8 *) arg0) + 0x54));
            switch (temp_v0) {
            case 0:
                temp_v0_2 = func_0010F410(0x10);
                var_s0 = temp_v0_2;
                *((void **) (((u8 *) arg0) + 0x118)) = temp_v0_2;
                *((s32 *) (((u8 *) var_s0) + 0xC)) = 1;
                *((s32 *) temp_new) = 0;
                *((s32 *) (((u8 *) arg0) + 0x54)) = (s32) ((*((s32 *) (((u8 *) arg0) + 0x54))) + 1);
            case 1:
                func_00153748(arg0);
                if ((*((s32 *) (((u8 *) var_s0) + 0xC))) == 0) {
                if ((*((s32 *) temp_new)) >= 0x10) {
                    goto block_15;
                }
            }
                break;
        }
            break;
        case 2:
            temp_v1 = *((s32 *) (((u8 *) arg0) + 0x0));
            switch (temp_v1) {
            default:
                break;
                if (temp_v1 != temp_a0) {
                if (temp_v1 != 3) {
                } else
                    if ((*((f32 *) (((u8 *) arg0) + 0x38))) == (*((f32 *) (((u8 *) arg0) + 0x40)))) {
                    temp_v0_3 = *((void **) (((u8 *) temp_s3) + 0x38));
                    temp_v1_2 = *((void **) (((u8 *) temp_s3) + 0x70));
                    temp_a0_2 = *((s32 *) (((u8 *) temp_v0_3) + 4));
                    *((void **) (((u8 *) arg0) + 0x30)) = temp_v1_2;
                    *((f32 *) (((u8 *) arg0) + 0x38)) = 0.0f;
                    *((void **) (((u8 *) arg0) + 0x28)) = temp_v0_3;
                    *((void **) (((u8 *) arg0) + 0x34)) = temp_v1_2;
                    *((f32 *) (((u8 *) arg0) + 0x40)) = 0.0f;
                    if (temp_a0_2 >= 0) {
                        var_f1 = (f32) temp_a0_2;
                    } else {
                        var_f1 = 2.0f * ((f32) ((temp_a0_2 & 1) | (((u32) temp_a0_2) >> 1)));
                    }
                    *((s32 *) (((u8 *) arg0) + 0xC0)) = 1;
                    *((f32 *) (((u8 *) arg0) + 0x44)) = (f32) (var_f1 - 1.0f);
                    *((f32 *) (((u8 *) arg0) + 0xC8)) = (f32) (((f32) (*((s16 *) (((u8 *) (((*((s32 *) (((u8 *) temp_s3) + 0))) * 0x50) + D_00161B00)) + (-0x32))))) * 0.0001f);
                    *((s64 *) (((u8 *) arg0) + 0x8C)) = (s64) (*((s64 *) (((u8 *) arg0) + 0x80)));
                    *((s32 *) (((u8 *) arg0) + 0x94)) = (s32) (*((s32 *) (((u8 *) arg0) + 0x88)));
                    func_0011A2C8(arg0, 0x80);
                    func_0011A400(*((s32 *) (((u8 *) arg0) + 0)));
                    CameraStart(1, 0x40, 0, 0);
                    BattleFree(*((void **) (((u8 *) var_s0) + 0)));
                    BattleFree(*((void **) (((u8 *) var_s0) + 4)));
                    BattleFree(*((void **) (((u8 *) arg0) + 0x118)));
                }
            } else {
                temp_v0_4 = *((s32 *) temp_new);
                if (temp_v0_4 == 1) {
                    if ((*((s32 *) (((u8 *) var_s0) + 8))) >= 0) {
                        temp_s0 = temp_s3 + 8;
                        temp_s1 = temp_s3 + 0x30;
                        BattleFree(func_0010F748(sp, PackEntry(D_00161874, 0)));
                        func_0011BA20(*((s32 *) (((u8 *) arg0) + 0)));
                        func_0010D5D8(temp_s0, temp_s1, *((s32 *) (((u8 *) temp_s3) + 0x28)));
                        func_0010F7F0(sp, *((void **) (((u8 *) temp_s3) + 0x30)));
                        func_0010DB98(*((void **) (((u8 *) temp_s3) + 0x30)), *((s32 *) (((u8 *) (*((void **) (((u8 *) temp_s3) + 0xD8)))) + 4)));
                        func_0010D5D8(temp_s0, temp_s1, *((s32 *) (((u8 *) temp_s3) + 0x28)));
                    }
                } else
                    if (temp_v0_4 == temp_v1) {
                    if ((*((s32 *) (((u8 *) var_s0) + 8))) >= 0) {
                        (*((s32 (**)()) 0x100A14))(*((s32 *) (((u8 *) arg0) + 0x24)));
                        temp_s0_2 = *((void **) (((u8 *) temp_s3) + 0xD8));
                        (*((s32 (**)()) 0x1008C8))(*((s32 *) (((u8 *) temp_s0_2) + 4)), PackEntry(D_00161874, 1) + 0x20, 0x40000000, 0);
                        BattleFree(D_00161874);
                    }
                    *((s32 *) (((u8 *) arg0) + 0x54)) = (s32) ((*((s32 *) (((u8 *) arg0) + 0x54))) + 1);
                    *((f32 *) (((u8 *) arg0) + 0x3C)) = 0.5f;
                }
            }
                break;
            case 0:
                temp_v0_5 = *((void **) (((u8 *) var_s0) + 0));
                temp_v1_3 = *((void **) (((u8 *) var_s0) + 4));
                temp_a0_3 = *((s32 *) (((u8 *) temp_v0_5) + 4));
                *((void **) (((u8 *) arg0) + 0x30)) = temp_v1_3;
                *((f32 *) (((u8 *) arg0) + 0x38)) = 0.0f;
                *((void **) (((u8 *) arg0) + 0x28)) = temp_v0_5;
                *((s32 *) (((u8 *) arg0) + 0x2C)) = 0;
                *((void **) (((u8 *) arg0) + 0x34)) = temp_v1_3;
                *((f32 *) (((u8 *) arg0) + 0x40)) = 0.0f;
                if (temp_a0_3 >= 0) {
                var_f1_2 = (f32) temp_a0_3;
            } else {
                var_f1_2 = 2.0f * ((f32) ((temp_a0_3 & 1) | (((u32) temp_a0_3) >> 1)));
            }
                temp_v1_4 = *((s32 *) (((u8 *) temp_s3) + 0));
                temp_f0 = var_f1_2 - 1.0f;
                *((void **) (((u8 *) arg0) + 0x34)) = 0;
                *((f32 *) (((u8 *) arg0) + 0x40)) = temp_f0;
                *((f32 *) (((u8 *) arg0) + 0x44)) = temp_f0;
                if (temp_v1_4 == 1) {
                *((s32 *) (((u8 *) var_s0) + 0xC)) = 1;
                temp_v1_5 = *((s8 *) (((u8 *) (((*((s32 *) (((u8 *) arg0) + 0x78))) * 0x50) + gItems)) + 0x3E));
                if (temp_v1_5 == 1) {
                    var_v0 = 2;
                    goto block_38;
                }
                if (temp_v1_5 != 0xE) {
                    var_v0 = -1;
                    if (temp_v1_5 != 0xF) {
                        goto block_37;
                    }
                    goto block_34;
                }
                goto block_36;
            }
                var_v0 = -1;
                if (temp_v1_4 == 7) {
                *((s32 *) (((u8 *) var_s0) + 0xC)) = 1;
                temp_v1_6 = *((s8 *) (((u8 *) (((*((s32 *) (((u8 *) arg0) + 0x78))) * 0x50) + gItems)) + 0x3E));
                if (temp_v1_6 == 0x12) {
                    block_34:
                    *((s32 *) (((u8 *) var_s0) + 8)) = 0;
                } else {
                    var_v0 = -1;
                    if (temp_v1_6 == 0x13) {
                        block_36:
                        *((s32 *) (((u8 *) var_s0) + 8)) = 1;
                    } else {
                        goto block_37;
                    }
                }
            } else {
                block_37:
                *((s32 *) (((u8 *) var_s0) + 0xC)) = 0;
                block_38:
                *((s32 *) (((u8 *) var_s0) + 8)) = var_v0;
            }
                *((s32 *) (((u8 *) arg0) + 0x54)) = (s32) ((*((s32 *) (((u8 *) arg0) + 0x54))) + 1);
            case 1:
                if ((*((s32 *) (((u8 *) var_s0) + 8))) >= 0) {
                func_001537E0(arg0);
            }
                if (KeyListFind((s32) arg0, 3, 0) != 0) {
                *((f32 *) (((u8 *) arg0) + 0x3C)) = 0.0f;
            }
                if ((*((s32 *) (((u8 *) var_s0) + 0xC))) == 0) {
                if ((*((f32 *) (((u8 *) arg0) + 0x3C))) == 0.0f) {
                    *((s32 *) temp_new) = 0;
                    *((s32 *) (((u8 *) arg0) + 0x54)) = (s32) ((*((s32 *) (((u8 *) arg0) + 0x54))) + 1);
                    return;
                }
            }
                break;
        }
            break;
    }
}
