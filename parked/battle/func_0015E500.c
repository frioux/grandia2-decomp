/* Parked: score 14367. m2c draft made to compile (levers only), not yet worked on by hand. */
#include "common.h"

extern s32 *D_00161874;
extern s32 D_00165640;
extern s32 *ArchiveReadAsync(s32, s32, void *);
extern s32 BattleFree(void *);
extern u8 *PackEntry(s32 *, s32);
extern s32 SePlay(s32, void *);
extern s32 *func_0010F748(u8 **);
extern s32 func_0010F878(void *, void *);
extern s32 func_00117C88(void *, s16, s16);
extern s32 func_00142C70(void);
extern s32 func_0015E388(s32, s32);

void func_0015E500(void *arg0, void *arg1) {
    u8 sp[64];
    u8 *sp30;
    f32 *temp_a0;
    f32 temp_f0;
    f32 temp_f0_2;
    f32 temp_f0_3;
    f32 temp_f0_4;
    f32 temp_f0_5;
    f32 temp_f0_6;
    f32 temp_f1;
    f32 temp_f1_2;
    f32 temp_f1_3;
    f32 temp_f1_4;
    f32 temp_f4;
    f32 var_f0;
    f32 var_f1;
    s32 *temp_v0_8;
    s32 temp_v0;
    s32 temp_v0_2;
    s32 temp_v0_4;
    s32 temp_v0_5;
    s32 temp_v0_6;
    s32 temp_v0_7;
    s32 temp_v1;
    s32 temp_v1_2;
    s32 temp_v1_3;
    s32 temp_v1_4;
    s32 var_a0_2;
    s32 var_a1;
    s32 var_v0;
    s32 var_v0_2;
    s32 var_v0_3;
    s32 var_v0_4;
    u8 *temp_v0_10;
    u8 *temp_v0_3;
    u8 *temp_v0_9;
    u8 *var_a0;
    u8 *var_s3;
    temp_v0 = *((s32 *) (((u8 *) arg0) + 0));
    switch (temp_v0) {
        case 1:
            if (((*((s32 *) (((u8 *) arg1) + 0xC0))) < 2) || (D_00165640 != 0x80)) {
            func_0015E388(*((s32 *) (((u8 *) arg1) + 0)), 5);
        }
            temp_f1 = *((f32 *) (((u8 *) arg0) + 0xC));
            if (temp_f1 < 1.0f) {
            *((f32 *) (((u8 *) arg0) + 0xC)) = (f32) (temp_f1 + 0.0625f);
        }
            temp_v0_2 = (*((s32 *) (((u8 *) arg0) + 0x14))) + 1;
            *((s32 *) (((u8 *) arg0) + 0x14)) = temp_v0_2;
            if (temp_v0_2 >= 0x60) {
            *((s32 *) (((u8 *) arg0) + 0x14)) = 0;
        }
        default:
            break;
            block_56:
        *((s32 *) (((u8 *) arg0) + 0x10)) = (s32) (((f32) (*((s32 *) (((u8 *) arg0) + 0x10)))) + (-170.66667f));
            if ((*((f32 *) (((u8 *) arg0) + 0x1AC))) > 0.0f) {
            temp_v0_3 = *((u8 **) (((u8 *) arg0) + 0x1A4));
            *((s32 *) (((u8 *) temp_v0_3) + 0x18)) = (s32) (((f32) (*((s32 *) (((u8 *) temp_v0_3) + 0x18)))) + (-682.6667f));
            func_00117C88(temp_v0_3, -5, 0);
        }
            var_a1 = *((s32 *) (((u8 *) arg0) + 0x19C));
            if ((((u32) ((*((s32 *) (((u8 *) arg0) + 0))) - 4)) >= 2U) && ((((*((f32 *) (((u8 *) arg1) + 0xC8))) * 12.0f) + 4.0f) <= ((f32) var_a1))) {
            var_s3 = arg0 + 0x1C;
            temp_v1 = (*((s32 *) (((u8 *) arg0) + 0x1A0))) * 0xC;
            temp_a0 = var_s3 + temp_v1;
            *temp_a0 = (((((f32) (*((s32 (**)()) 0x101970))()) * 0.000030517578f) - 0.5f) * 128.0f) + (*((f32 *) (((u8 *) arg1) + 0x80)));
            *((f32 *) (((u8 *) (arg0 + temp_v1)) + 0x20)) = 0.0f;
            temp_v0_4 = *((s32 *) (((u8 *) arg0) + 0x1A0));
            temp_f0 = ((f32) (*((s32 (**)()) 0x101970))(temp_a0)) * 0.000030517578f;
            temp_v0_5 = temp_v0_4 + 1;
            *((s32 *) (((u8 *) arg0) + 0x1A0)) = temp_v0_5;
            *((f32 *) (((u8 *) ((temp_v0_4 * 0xC) + arg0)) + 0x24)) = (f32) (((temp_f0 - 0.5f) * 128.0f) + (*((f32 *) (((u8 *) arg1) + 0x88))));
            if (temp_v0_5 >= 0x20) {
                *((s32 *) (((u8 *) arg0) + 0x1A0)) = 0;
            }
            *((s32 *) (((u8 *) arg0) + 0x19C)) = 0;
            var_a1 = 0;
        } else {
            var_s3 = arg0 + 0x1C;
        }
            var_a0 = var_s3;
            switch (*((s32 *) (((u8 *) arg0) + 0))) {
            case 5:
            case 1:
                var_v0 = 0x1F;
                do {
                var_v0 -= 1;
                *((f32 *) (((u8 *) var_a0) + 4)) = (f32) ((*((f32 *) (((u8 *) var_a0) + 4))) + 2.5f);
                var_a0 += 0xC;
            }
            while (var_v0 >= 0);
                var_f0 = (f32) var_a1;
                var_f1 = 1.0f;
                break;
            default:
                break;
                var_v0_2 = 0x1F;
                do {
                var_v0_2 -= 1;
                *((f32 *) (((u8 *) var_a0) + 4)) = (f32) ((*((f32 *) (((u8 *) var_a0) + 4))) + 5.0f);
                var_a0 += 0xC;
            }
            while (var_v0_2 >= 0);
                var_f0 = (f32) var_a1;
                var_f1 = 2.0f;
                break;
        }
            *((s32 *) (((u8 *) arg0) + 0x19C)) = (s32) (var_f0 + var_f1);
            *((s32 *) (((u8 *) arg0) + 8)) = (s32) ((*((s32 *) (((u8 *) arg0) + 8))) + 1);
            break;
        case 2:
            temp_f1_2 = *((f32 *) (((u8 *) arg0) + 0xC));
            if (temp_f1_2 < 1.0f) {
            *((f32 *) (((u8 *) arg0) + 0xC)) = (f32) (temp_f1_2 + 0.0625f);
        }
            temp_v0_6 = *((s32 *) (((u8 *) arg0) + 0x14));
            if ((*((s32 *) (((u8 *) arg0) + 4))) < 2) {
            temp_v0_7 = temp_v0_6 + 1;
            *((s32 *) (((u8 *) arg0) + 0x14)) = temp_v0_7;
            if (temp_v0_7 >= 0x60) {
                *((s32 *) (((u8 *) arg0) + 0x14)) = 0;
            }
            if (func_00142C70() != 0) {
                temp_v1_2 = *((s32 *) (((u8 *) arg0) + 4));
                switch (temp_v1_2) {
                    case 0:
                        temp_v0_8 = (*((s32 *(**)()) 0x1017A8))(0x80000);
                        *temp_v0_8 = 0;
                        (*((s32 (**)()) 0x100A18))(sp, temp_v0_8, 0x902, 0x200);
                        temp_v0_9 = arg0 + 0x1B0;
                        *((s32 *) (((u8 *) arg0) + 0x1C0)) = 1;
                        *((u8 **) (((u8 *) arg0) + 0x1BC)) = temp_v0_9;
                        (*((s32 (**)()) 0x100A20))(temp_v0_9, sp, 0x110, 0x40800000);
                        (*((s32 (**)()) 0x10077C))(arg0 + 0x1BC);
                        (*((s32 (**)()) 0x101798))(temp_v0_8);
                        *((s32 *) (((u8 *) arg0) + 4)) = (s32) ((*((s32 *) (((u8 *) arg0) + 4))) + 1);
                    case 1:
                        if (ArchiveReadAsync(2, 2, 0) != 0) {
                        sp30 = PackEntry(D_00161874, 0);
                        *((u8 **) (((u8 *) arg0) + 0x1A8)) = func_0010F748(&sp30);
                        temp_v0_10 = func_0010F748(&sp30);
                        *((s32 *) (((u8 *) temp_v0_10) + 0xC)) = 0;
                        *((f32 *) (((u8 *) temp_v0_10) + 8)) = (f32) (*((f32 *) (((u8 *) arg1) + 0x80)));
                        *((s32 *) (((u8 *) temp_v0_10) + 0)) = (s32) ((*((s32 *) (((u8 *) temp_v0_10) + 0))) & 0xFFFFFFF8);
                        *((f32 *) (((u8 *) temp_v0_10) + 0x10)) = (f32) (*((f32 *) (((u8 *) arg1) + 0x88)));
                        *((s32 *) (((u8 *) temp_v0_10) + 0x24)) = 0;
                        *((u8 **) (((u8 *) arg0) + 0x1A4)) = temp_v0_10;
                        func_0010F878(D_00161874, *((u8 **) (((u8 *) arg0) + 0x1A8)));
                        *((s32 *) (((u8 *) arg0) + 8)) = 0;
                        BattleFree(D_00161874);
                        *((s32 *) (((u8 *) arg0) + 4)) = (s32) ((*((s32 *) (((u8 *) arg0) + 4))) + 1);
                        SePlay(0x1C, 0);
                        *((s32 *) (((u8 *) arg1) + 0x54)) = 0;
                        *((s32 *) (((u8 *) arg1) + 0x50)) = (s32) ((*((s32 *) (((u8 *) arg1) + 0x50))) + 1);
                        (*((s32 (**)()) 0x1008AC))(arg0 + 0x1BC, temp_v1);
                    }
                        break;
                }
                goto block_56;
            }
        } else {
            if (temp_v0_6 > 0) {
                var_v0_3 = temp_v0_6;
                var_v0_3 += 2;
            } else {
                var_v0_3 = temp_v0_6 - 2;
            }
            *((s32 *) (((u8 *) arg0) + 0x14)) = var_v0_3;
            var_a0_2 = *((s32 *) (((u8 *) arg0) + 0x14));
            if (((u32) var_a0_2) >= 0x60U) {
                *((s32 *) (((u8 *) arg0) + 0x14)) = 0;
                var_a0_2 = 0;
            }
            temp_v1_3 = *((s32 *) (((u8 *) arg0) + 8));
            if (temp_v1_3 >= 9) {
                temp_f4 = (f32) (temp_v1_3 - 8);
                if (temp_f4 <= 16.0f) {
                    temp_f0_2 = temp_f4 * 0.0625f;
                    *((f32 *) (((u8 *) arg0) + 0x1AC)) = (f32) ((temp_f0_2 * temp_f0_2) * 0.5f);
                } else
                    if (temp_f4 <= 32.0f) {
                    temp_f0_3 = (32.0f - temp_f4) * 0.0625f;
                    *((f32 *) (((u8 *) arg0) + 0x1AC)) = (f32) (1.0f - ((temp_f0_3 * temp_f0_3) * 0.5f));
                }
                if (temp_f4 <= 24.0f) {
                    temp_f0_4 = temp_f4 * 0.041666668f;
                    *((f32 *) (((u8 *) (*((u8 **) (((u8 *) arg0) + 0x1A4)))) + 0x24)) = (f32) ((temp_f0_4 * temp_f0_4) * 0.5f);
                } else
                    if (temp_f4 <= 48.0f) {
                    temp_f0_5 = (48.0f - temp_f4) * 0.041666668f;
                    *((f32 *) (((u8 *) (*((u8 **) (((u8 *) arg0) + 0x1A4)))) + 0x24)) = (f32) (1.0f - ((temp_f0_5 * temp_f0_5) * 0.5f));
                }
            }
            if ((var_a0_2 == 0) && (temp_v1_3 >= 0x38)) {
                func_0015E388(*((s32 *) (((u8 *) arg1) + 0)), 3);
            }
            goto block_56;
        }
            break;
        case 3:
            temp_f1_3 = *((f32 *) (((u8 *) arg0) + 0xC));
            if (temp_f1_3 < 1.0f) {
            *((f32 *) (((u8 *) arg0) + 0xC)) = (f32) (temp_f1_3 + 0.0625f);
        }
            goto block_56;
        case 4:
            temp_v1_4 = *((s32 *) (((u8 *) arg0) + 8));
            if (temp_v1_4 < 0x19) {
            if (temp_v1_4 == 0x18) {
                *((f32 *) (((u8 *) arg0) + 0xC)) = 0.0f;
            } else {
                temp_f1_4 = ((f32) (*((s32 *) (((u8 *) arg0) + 8)))) * 0.041666668f;
                *((f32 *) (((u8 *) arg0) + 0x1AC)) = (f32) (((*((f32 (**)()) 0x100598))((s32) (((f32) temp_v1_4) * 1365.3334f)) * 0.5f) + 0.5f);
                *((f32 *) (((u8 *) (*((u8 **) (((u8 *) arg0) + 0x1A4)))) + 0x24)) = (f32) ((temp_f1_4 * temp_f1_4) + 1.0f);
            }
        }
            var_v0_4 = (*((s32 *) (((u8 *) arg0) + 8))) < 0x40;
            if ((*((s32 *) (((u8 *) arg0) + 8))) >= 0x11) {
            if ((*((s32 *) (((u8 *) arg0) + 8))) >= 0x28) {
                *((f32 *) (((u8 *) arg0) + 0xC)) = 0.0f;
            } else {
                *((f32 *) (((u8 *) arg0) + 0xC)) = (f32) (((*((s32 (**)()) 0x100598))((s32) (((f32) ((*((s32 *) (((u8 *) arg0) + 8))) - 0x10)) * 1365.3334f)) * 0.5f) + 0.5f);
            }
            var_v0_4 = (*((s32 *) (((u8 *) arg0) + 8))) < 0x40;
        }
            block_53:
        if (var_v0_4 == 0) {
            *((s32 *) (((u8 *) arg0) + 0)) = 0;
            if ((*((u8 **) (((u8 *) arg0) + 0x1A4))) != 0) {
                (*((s32 (**)()) 0x1008AC))(*((u8 **) (((u8 *) arg0) + 0x1A8)));
                BattleFree(*((u8 **) (((u8 *) arg0) + 0x1A4)));
                BattleFree(*((u8 **) (((u8 *) arg0) + 0x1A8)));
                *((u8 **) (((u8 *) arg0) + 0x1A4)) = 0;
            }
        } else {
            goto block_56;
        }
            break;
        case 5:
            temp_f0_6 = (*((f32 *) (((u8 *) arg0) + 0xC))) - 0.0625f;
            *((f32 *) (((u8 *) arg0) + 0xC)) = temp_f0_6;
            if (temp_f0_6 < 0.0f) {
            *((f32 *) (((u8 *) arg0) + 0xC)) = 0.0f;
        }
            var_v0_4 = (*((s32 *) (((u8 *) arg0) + 8))) < 0x80;
            goto block_53;
    }
}
