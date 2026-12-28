/* Parked: score 10285. m2c's draft made to compile; not worked over yet. */
#include "common.h"
#include "slots.h"

extern void func_00134150(void *, s32);
extern void func_00134198(void *, f32);
extern s32 D_00161B18;
extern s32 D_00161C3C;
extern f32 D_001656D0;
extern s32 D_001656DC;
extern s32 D_00165DE8;
extern s32 D_16F670;
extern s32 D_16F940;

void func_001342B8(void) {
    void *sp0;
    void *sp4;
    s32 *var_s1;
    f32 temp_f0;
    f32 temp_f0_2;
    f32 temp_f0_3;
    f32 temp_f0_4;
    f32 temp_f1;
    f32 temp_f1_2;
    f32 temp_f1_3;
    f32 temp_f1_4;
    f32 temp_f21;
    f32 temp_f2;
    f32 temp_f2_2;
    f32 temp_f2_3;
    f32 temp_f2_4;
    f32 temp_f2_5;
    f32 temp_f3;
    f32 temp_f3_2;
    f32 temp_f3_3;
    f32 temp_f4;
    f32 var_f0;
    f32 var_f0_2;
    f32 var_f0_3;
    f32 var_f0_4;
    f32 var_f0_5;
    f32 var_f0_6;
    f32 var_f0_7;
    f32 var_f0_8;
    f32 var_f1;
    f32 var_f20;
    f32 var_f20_2;
    f32 var_f2;
    s32 *temp_s0_2;
    s32 *temp_v1_7;
    s32 temp_s0;
    s32 temp_s2_2;
    s32 temp_v0;
    s32 temp_v0_2;
    s32 temp_v0_3;
    s32 temp_v0_4;
    s32 temp_v0_5;
    s32 temp_v1_2;
    s32 temp_v1_3;
    s32 temp_v1_4;
    s32 temp_v1_6;
    s32 var_condition_bit;
    s32 var_s3;
    s32 var_v0;
    s32 var_v0_2;
    u32 temp_v1;
    void *temp_fp;
    void *temp_s2;
    void *temp_s4;
    void *temp_s5;
    void *temp_s6;
    void *temp_s7;
    void *temp_v1_5;

    var_s3 = 0;
    var_s1 = &D_16F670;
    do {
        if ((*(s32 *)((u8 *)((&D_00161B18 + (var_s3 * 0x254))) + 0x48)) >= 2) {
            temp_v1 = (*(u32 *)((u8 *)(var_s1) + 0));
            switch (temp_v1) {                      
            case 0:                                 
                if ((*(s32 *)((u8 *)(var_s1) + 8)) == 0) {
                    (*(s32 *)((u8 *)(var_s1) + 0xC)) = 0;
                    if (var_s3 < 3) {
                        if (var_s3 <= 0) {
                            if (var_s3 != 0) {
                                (*(s32 *)((u8 *)(var_s1) + 8)) = 1;
                            } else {
                                var_f0 = -160.0f;
                                goto block_14;
                            }
                        } else {
                            (*(f32 *)((u8 *)(var_s1) + 0x14)) = -80.0f;
                            (*(f32 *)((u8 *)(var_s1) + 0x10)) = (f32) (((f32) var_s3 * 160.0f) + 8.0f);
                            goto block_15;
                        }
                    } else {
                        var_v0 = 1;
                        if (var_s3 != 3) {

                        } else {
                            var_f0 = 640.0f;
block_14:
                            (*(f32 *)((u8 *)(var_s1) + 0x10)) = var_f0;
                            (*(f32 *)((u8 *)(var_s1) + 0x14)) = 32.0f;
block_15:
                            var_v0 = 1;
                        }
block_47:
                        (*(s32 *)((u8 *)(var_s1) + 8)) = var_v0;
                    default:                        
                    }
                }
                break;
            case 1:                                 
                if ((*(s32 *)((u8 *)(var_s1) + 8)) == 0) {
                    var_f0_2 = (f32) var_s3 * 160.0f;
                    (*(s32 *)((u8 *)(var_s1) + 8)) = 1;
                    (*(f32 *)((u8 *)(var_s1) + 0x14)) = -80.0f;
                    (*(s32 *)((u8 *)(var_s1) + 0xC)) = 0;
block_24:
                    (*(f32 *)((u8 *)(var_s1) + 0x10)) = (f32) (var_f0_2 + 8.0f);
                }
                break;
            case 16:                                
                temp_v1_2 = (*(s32 *)((u8 *)(var_s1) + 8));
                if (temp_v1_2 < 0x10) {
                    var_f1 = ((f32) var_s3 * 160.0f) + 8.0f;
                    if (temp_v1_2 == 0) {
                        (*(s32 *)((u8 *)(var_s1) + 0xC)) = 0x3F800000;
                    }
                    var_v0_2 = temp_v1_2 + 1;
                    var_f2 = (f32) var_v0_2;
block_29:
                    temp_f2 = var_f2 * 0.0625f;
                    (*(s32 *)((u8 *)(var_s1) + 8)) = var_v0_2;
                    (*(f32 *)((u8 *)(var_s1) + 0x10)) = (f32) ((*(f32 *)((u8 *)(var_s1) + 0x18)) + ((var_f1 - (*(f32 *)((u8 *)(var_s1) + 0x18))) * temp_f2));
                    (*(f32 *)((u8 *)(var_s1) + 0x14)) = (f32) ((*(f32 *)((u8 *)(var_s1) + 0x1C)) + ((32.0f - (*(f32 *)((u8 *)(var_s1) + 0x1C))) * temp_f2));
                } else if (temp_v1_2 == 0x10) {
                    var_f0_2 = (f32) var_s3 * 160.0f;
                    (*(s32 *)((u8 *)(var_s1) + 8)) = 0x11;
                    (*(f32 *)((u8 *)(var_s1) + 0x14)) = 32.0f;
                    goto block_24;
                }
                break;
            case 17:                                
                temp_v1_3 = (*(s32 *)((u8 *)(var_s1) + 8));
                if (temp_v1_3 < 0x10) {
                    var_v0_2 = temp_v1_3 + 1;
                    if (temp_v1_3 == 0) {
                        (*(s32 *)((u8 *)(var_s1) + 0xC)) = 0x3F800000;
                    }
                    var_f2 = (f32) var_v0_2;
                    var_f1 = 136.0f;
                    goto block_29;
                }
                if (temp_v1_3 == 0x10) {
                    var_v0 = 0x11;
                    (*(f32 *)((u8 *)(var_s1) + 0x10)) = 136.0f;
                    (*(f32 *)((u8 *)(var_s1) + 0x14)) = 32.0f;
                    goto block_47;
                }
                break;
            case 18:                                
                if (var_s3 >= 3) {
                    if (var_s3 != 3) {

                    } else {
                        var_f0_3 = (*(f32 *)((u8 *)(var_s1) + 0x10)) + (f32) (*(s32 *)((u8 *)(var_s1) + 8));
                        var_condition_bit = var_f0_3 > 640.0f;
                        goto block_43;
                    }
                } else {
                    temp_v1_4 = (*(s32 *)((u8 *)(var_s1) + 8));
                    if (var_s3 <= 0) {
                        if (var_s3 != 0) {

                        } else {
                            var_f0_3 = (*(f32 *)((u8 *)(var_s1) + 0x10)) - (f32) temp_v1_4;
                            var_condition_bit = var_f0_3 < -160.0f;
block_43:
                            (*(f32 *)((u8 *)(var_s1) + 0x10)) = var_f0_3;
                            goto block_44;
                        }
                    } else {
                        temp_f0 = (*(f32 *)((u8 *)(var_s1) + 0x14)) - (f32) temp_v1_4;
                        var_condition_bit = temp_f0 < -80.0f;
                        (*(f32 *)((u8 *)(var_s1) + 0x14)) = temp_f0;
block_44:
                        if (var_condition_bit) {
                            (*(u32 *)((u8 *)(var_s1) + 0)) = 0U;
                        }
                    }
                }
                var_v0 = (*(s32 *)((u8 *)(var_s1) + 8)) + 1;
                goto block_47;
            }
            temp_v1_5 = (var_s3 * 0x254) + &D_00161C3C;
            temp_v0 = (*(s32 *)((u8 *)(temp_v1_5) + 0xC));
            if (temp_v0 > 0) {
                temp_f3 = (*(f32 *)((u8 *)(var_s1) + 0x28));
                temp_f1 = (f32) (*(s32 *)((u8 *)(temp_v1_5) + 0x10)) / (f32) temp_v0;
                temp_f2_2 = temp_f3 - temp_f1;
                if (fabsf(temp_f2_2) < 0.01f) {
                    (*(f32 *)((u8 *)(var_s1) + 0x28)) = temp_f1;
                } else {
                    if (!(temp_f2_2 > 0.0f)) {
                        var_f0_4 = temp_f3 + 0.01f;
                    } else {
                        var_f0_4 = temp_f3 + -0.01f;
                    }
                    (*(f32 *)((u8 *)(var_s1) + 0x28)) = var_f0_4;
                }
            }
            temp_v0_2 = (*(s32 *)((u8 *)(temp_v1_5) + 0x14));
            if (temp_v0_2 > 0) {
                temp_f3_2 = (*(f32 *)((u8 *)(var_s1) + 0x2C));
                temp_f1_2 = (f32) (*(s32 *)((u8 *)(temp_v1_5) + 0x18)) / (f32) temp_v0_2;
                temp_f2_3 = temp_f3_2 - temp_f1_2;
                if (fabsf(temp_f2_3) < 0.01f) {
                    (*(f32 *)((u8 *)(var_s1) + 0x2C)) = temp_f1_2;
                } else {
                    if (!(temp_f2_3 > 0.0f)) {
                        var_f0_5 = temp_f3_2 + 0.01f;
                    } else {
                        var_f0_5 = temp_f3_2 + -0.01f;
                    }
                    (*(f32 *)((u8 *)(var_s1) + 0x2C)) = var_f0_5;
                }
            }
            temp_v0_3 = (*(s32 *)((u8 *)(temp_v1_5) + 0x1C));
            if (temp_v0_3 > 0) {
                temp_f3_3 = (*(f32 *)((u8 *)(var_s1) + 0x30));
                temp_f1_3 = (f32) (*(s32 *)((u8 *)(temp_v1_5) + 0x20)) / (f32) temp_v0_3;
                temp_f2_4 = temp_f3_3 - temp_f1_3;
                if (fabsf(temp_f2_4) < 0.01f) {
                    (*(f32 *)((u8 *)(var_s1) + 0x30)) = temp_f1_3;
                } else {
                    if (!(temp_f2_4 > 0.0f)) {
                        var_f0_6 = temp_f3_3 + 0.01f;
                    } else {
                        var_f0_6 = temp_f3_3 + -0.01f;
                    }
                    (*(f32 *)((u8 *)(var_s1) + 0x30)) = var_f0_6;
                }
            }
            temp_s2 = var_s1 + 0x34;
            temp_s4 = var_s1 + 0x44;
            temp_s5 = var_s1 + 0x54;
            temp_s6 = var_s1 + 0x64;
            temp_s7 = var_s1 + 0x74;
            temp_fp = var_s1 + 0x84;
            var_f20 = 0.0f;
            sp0 = var_s1 + 0x94;
            temp_s0 = (*(s32 *)((u8 *)((&D_00161B18 + (var_s3 * 0x254))) + 0x1C0));
            sp4 = var_s1 + 0xA4;
            func_00134150(temp_s2, temp_s0 & 0x80);
            func_00134150(temp_s4, temp_s0 & 1);
            func_00134150(temp_s5, temp_s0 & 0x10);
            func_00134150(temp_s6, temp_s0 & 2);
            func_00134150(temp_s7, temp_s0 & 4);
            func_00134150(temp_fp, temp_s0 & 8);
            func_00134150(sp0, temp_s0 & 0x20);
            func_00134150(sp4, temp_s0 & 0x40);
            if (((*(s32 *)((u8 *)(var_s1) + 0x34)) > 0) || ((*(s32 *)((u8 *)(var_s1) + 0x44)) > 0) || ((*(s32 *)((u8 *)(var_s1) + 0x54)) > 0)) {
                var_f20 = 0.0f + 1.0f;
            }
            if (((*(s32 *)((u8 *)(var_s1) + 0x64)) > 0) || ((*(s32 *)((u8 *)(var_s1) + 0x74)) > 0)) {
                var_f20 += 1.0f;
            }
            if ((*(s32 *)((u8 *)(var_s1) + 0x84)) > 0) {
                var_f20 += 1.0f;
            }
            if ((*(s32 *)((u8 *)(var_s1) + 0x94)) > 0) {
                var_f20 += 1.0f;
            }
            if ((*(s32 *)((u8 *)(var_s1) + 0xA4)) > 0) {
                var_f20 += 1.0f;
            }
            var_f20_2 = 0.0f;
            temp_f21 = 24.0f - ((1.0f - ((5.0f - var_f20) / 5.0f)) * 10.0f);
            func_00134198(temp_s2, 0.0f);
            func_00134198(temp_s4, 0.0f);
            func_00134198(temp_s5, 0.0f);
            if (((*(s32 *)((u8 *)(var_s1) + 0x34)) > 0) || ((*(s32 *)((u8 *)(var_s1) + 0x44)) > 0) || ((*(s32 *)((u8 *)(var_s1) + 0x54)) > 0)) {
                var_f20_2 = 0.0f + temp_f21;
            }
            func_00134198(temp_s6, var_f20_2);
            func_00134198(temp_s7, var_f20_2);
            if (((*(s32 *)((u8 *)(var_s1) + 0x64)) > 0) || ((*(s32 *)((u8 *)(var_s1) + 0x74)) > 0)) {
                var_f20_2 += temp_f21;
            }
            func_00134198(temp_fp, var_f20_2);
            if ((*(s32 *)((u8 *)(var_s1) + 0x84)) > 0) {
                var_f20_2 += temp_f21;
            }
            func_00134198(sp0, var_f20_2);
            if ((*(s32 *)((u8 *)(var_s1) + 0x94)) > 0) {
                var_f20_2 += temp_f21;
            }
            temp_s2_2 = var_s3 * 4;
            func_00134198(sp4, var_f20_2);
            temp_s0_2 = temp_s2_2 + &D_00165DE8;
            temp_v0_4 = *temp_s0_2;
            if (temp_v0_4 > 0) {
                if (!(temp_v0_4 & 1)) {
                    temp_v1_6 = *temp_s0_2;
                    temp_f4 = (f32) temp_v1_6;
                    (*(f32 *)((u8 *)(var_s1) + 0x20)) = (f32) ((((f32) (*(s32 (**)())syRandSlot)() * 0.000030517578f) - 0.5f) * temp_f4 * 0.625f);
                    if (temp_v1_6 & 2) {
                        var_f0_7 = (f32) -temp_v1_6 * 0.25f;
                    } else {
                        var_f0_7 = temp_f4 * 0.25f;
                    }
                    (*(f32 *)((u8 *)(var_s1) + 0x24)) = var_f0_7;
                }
                temp_v1_7 = temp_s2_2 + &D_00165DE8;
                temp_v0_5 = *temp_v1_7 - 1;
                *temp_v1_7 = temp_v0_5;
                if (temp_v0_5 <= 0) {
                    (*(f32 *)((u8 *)(var_s1) + 0x20)) = 0.0f;
                    (*(f32 *)((u8 *)(var_s1) + 0x24)) = 0.0f;
                }
            }
        }
        var_s3 += 1;
        var_s1 += 45;
    } while (var_s3 < 4);
    if (D_001656DC == 0) {
        switch ((*(s32 *)((u8 *)(&D_16F940) + -0x6C0))) { 
        case 0:                                     
            temp_f2_5 = D_001656D0 * 0.01f;
            (*(f32 *)((u8 *)(&D_16F940) + 8)) = temp_f2_5;
            if (temp_f2_5 > 0.9f) {
                var_f0_8 = 1.0f;
            } else {
                var_f0_8 = temp_f2_5 * 1.1111112f;
            }
            (*(f32 *)((u8 *)(&D_16F940) + 8)) = var_f0_8;
            temp_f1_4 = (*(f32 *)((u8 *)(&D_16F940) + 4)) + (((*(f32 *)((u8 *)(&D_16F940) + 8)) * 0.125f) + 0.03125f);
            (*(f32 *)((u8 *)(&D_16F940) + 4)) = temp_f1_4;
            if (temp_f1_4 > 8.0f) {
                do {
                    temp_f0_2 = (*(f32 *)((u8 *)(&D_16F940) + 4)) - 8.0f;
                    (*(f32 *)((u8 *)(&D_16F940) + 4)) = temp_f0_2;
                } while (temp_f0_2 > 8.0f);
            }
        case 2:                                     
            break;
        case 1:                                     
            if ((*(f32 *)((u8 *)(&D_16F940) + 8)) < 1.0f) {
                temp_f0_3 = (*(f32 *)((u8 *)(&D_16F940) + 8)) + 0.03125f;
                (*(f32 *)((u8 *)(&D_16F940) + 8)) = temp_f0_3;
                if (temp_f0_3 > 1.0f) {
                    (*(f32 *)((u8 *)(&D_16F940) + 8)) = 1.0f;
                    return;
                }
            }
            break;
        case 3:                                     
            temp_f0_4 = (*(f32 *)((u8 *)(&D_16F940) + 8)) - 0.015625f;
            (*(f32 *)((u8 *)(&D_16F940) + 8)) = temp_f0_4;
            if (temp_f0_4 <= 0.0f) {
                (*(f32 *)((u8 *)(&D_16F940) + 8)) = 0.0f;
                (*(s32 *)((u8 *)(&D_16F940) + -0x6C0)) = 0;
            }
            break;
        }
    }
}
