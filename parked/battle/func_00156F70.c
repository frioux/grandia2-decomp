/* Parked: score 12794. m2c draft made to compile (levers only), not yet worked on by hand. */
#include "common.h"

extern s32 __divdf3();
extern s32 __extendsfdf2();
extern s32 __fixdfsi();
extern s32 __muldf3();
extern s32 func_0010C1B0();
extern s32 func_0010C908();
extern s32 func_0011A2C8();
extern s32 func_0012A0C8();
extern s32 func_0012A5B0();
extern s32 func_00156CA8();
extern s32 func_00159610();
extern s32 D_00161B18;
extern s32 D_00164AC8;
extern s32 D_00165648;
extern f32 D_0016564C;
extern s64 D_0016BF10;

void func_00156F70(void *arg0) {
    s32 var_a1;
    f32 temp_f0;
    f32 temp_f12;
    f32 var_f0;
    f32 var_f1;
    f32 var_f1_2;
    f32 var_f1_3;
    f32 var_f2;
    s16 temp_v1_4;
    s16 temp_v1_5;
    s32 temp_a0;
    s32 temp_a0_2;
    s32 temp_a0_3;
    s32 temp_a1;
    s32 temp_s0;
    s32 temp_v0;
    s32 temp_v0_3;
    s32 temp_v0_5;
    s32 temp_v0_7;
    s32 temp_v0_8;
    s32 temp_v0_9;
    s32 temp_v1;
    s32 temp_v1_2;
    s32 temp_v1_3;
    s32 temp_v1_6;
    s32 var_a0;
    s32 var_a0_2;
    s32 var_v0;
    s32 var_v0_2;
    s8 temp_v0_10;
    u8 *temp_a0_4;
    u8 *temp_a0_5;
    u8 *temp_s2;
    u8 *temp_v0_2;
    u8 *temp_v0_4;
    u8 *temp_v0_6;
    u8 *var_s0;
    u8 *var_s0_2;
    temp_s2 = *((void **) (((u8 *) arg0) + 0x120));
    temp_a1 = *((s32 *) (((u8 *) arg0) + 0x58));
    temp_v1 = *((s32 *) (((u8 *) arg0) + 0x50));
    var_s0 = (temp_a1 * 0x254) + (&D_00161B18);
    switch (temp_v1) {
        case 0:
            var_a0 = *((s32 *) (((u8 *) arg0) + 0x54));
            switch (var_a0) {
            case 0:
                *((f32 *) (((u8 *) arg0) + 0xCC)) = (f32) ((((f32) (*((s32 *) (((u8 *) arg0) + 0x158)))) / D_0016564C) / ((((f32) D_00164AC8) * 60.0f) + 240.0f));
                if ((temp_a1 >= 4) || ((*((s32 *) (((u8 *) var_s0) + 0x48))) < 0x40)) {
                temp_v0 = func_00159610(arg0, 0, 0x1004);
                *((s32 *) (((u8 *) arg0) + 0x58)) = temp_v0;
                var_s0 = (temp_v0 * 0x254) + (&D_00161B18);
            }
                temp_f0 = (*((f32 *) (((u8 *) arg0) + 0x80))) - (*((f32 *) (((u8 *) arg0) + 0x94)));
                temp_f12 = (*((f32 *) (((u8 *) arg0) + 0x88))) - (*((f32 *) (((u8 *) arg0) + 0x94)));
                if ((*((f32 (**)()) 0x100A4C))((temp_f0 * temp_f0) + (temp_f12 * temp_f12)) < 10.0f) {
                *((s32 *) (((u8 *) arg0) + 0x74)) = 5;
                *((s32 *) (((u8 *) arg0) + 0x54)) = 0;
                *((s32 *) (((u8 *) arg0) + 0x50)) = (s32) ((*((s32 *) (((u8 *) arg0) + 0x50))) + 1);
            } else {
                temp_v0_2 = *((void **) (((u8 *) temp_s2) + 0x2C));
                temp_v1_2 = *((s32 *) (((u8 *) temp_s2) + 0x54));
                *((void **) (((u8 *) arg0) + 0x28)) = temp_v0_2;
                temp_a0 = *((s32 *) (((u8 *) temp_v0_2) + 4));
                *((s32 *) (((u8 *) arg0) + 0x30)) = temp_v1_2;
                *((s32 *) (((u8 *) arg0) + 0x2C)) = (s32) (*((s32 *) (((u8 *) temp_s2) + 0x40)));
                *((f32 *) (((u8 *) arg0) + 0x38)) = 0.0f;
                *((s32 *) (((u8 *) arg0) + 0x34)) = temp_v1_2;
                *((f32 *) (((u8 *) arg0) + 0x40)) = 0.0f;
                if (temp_a0 >= 0) {
                    var_f1 = (f32) temp_a0;
                } else {
                    var_f1 = 2.0f * ((f32) ((temp_a0 & 1) | (((u32) temp_a0) >> 1)));
                }
                *((s32 *) (((u8 *) arg0) + 0x54)) = (s32) ((*((s32 *) (((u8 *) arg0) + 0x54))) + 1);
                *((f32 *) (((u8 *) arg0) + 0x44)) = (f32) (var_f1 - 1.0f);
                case 1:
                    temp_v0_3 = (*((s32 *) (((u8 *) arg0) + 0x6C))) - 1;
                *((s32 *) (((u8 *) arg0) + 0x6C)) = temp_v0_3;
                if ((!((*((f32 *) (((u8 *) arg0) + 0xC8))) <= 0.0f)) && (temp_v0_3 > 0)) {
                    var_f0 = 0.01f;
                    if (D_00165648 == 0xC) {
                        var_f0 = *((f32 *) (((u8 *) arg0) + 0x24C));
                    }
                    if (func_0012A0C8(arg0, arg0 + 0x94, 3, (((f32) (*((s32 *) (((u8 *) arg0) + 0x15C)))) * 9.6f) * var_f0, 0x41200000) != 0) {
                        goto block_20;
                    }
                } else {
                    block_20:
                    *((s32 *) (((u8 *) arg0) + 0x74)) = 5;
                    var_a0 = 0;
                    *((s32 *) (((u8 *) arg0) + 0xA8)) = __fixdfsi();
                    *((s32 *) (((u8 *) arg0) + 0x54)) = 0;
                    *((s32 *) (((u8 *) arg0) + 0x50)) = (s32) ((*((s32 *) (((u8 *) arg0) + 0x50))) + 1);
                    block_22:
                    switch (var_a0) {
                        case 0:
                            temp_v0_4 = *((void **) (((u8 *) temp_s2) + 0x28));
                            temp_v1_3 = *((s32 *) (((u8 *) temp_s2) + 0x50));
                            *((void **) (((u8 *) arg0) + 0x28)) = temp_v0_4;
                            temp_a0_2 = *((s32 *) (((u8 *) temp_v0_4) + 4));
                            *((s32 *) (((u8 *) arg0) + 0x30)) = temp_v1_3;
                            *((s32 *) (((u8 *) arg0) + 0x2C)) = (s32) (*((s32 *) (((u8 *) temp_s2) + 0x3C)));
                            *((f32 *) (((u8 *) arg0) + 0x38)) = 0.0f;
                            *((s32 *) (((u8 *) arg0) + 0x34)) = temp_v1_3;
                            *((f32 *) (((u8 *) arg0) + 0x40)) = 0.0f;
                            if (temp_a0_2 >= 0) {
                            var_f1_2 = (f32) temp_a0_2;
                        } else {
                            var_f1_2 = 2.0f * ((f32) ((temp_a0_2 & 1) | (((u32) temp_a0_2) >> 1)));
                        }
                            *((f32 *) (((u8 *) arg0) + 0x44)) = (f32) (var_f1_2 - 1.0f);
                            temp_a0_3 = (*((s32 (**)()) 0x101970))(temp_a0_2);
                            temp_v0_5 = *((s32 *) (((u8 *) (*((void **) (((u8 *) arg0) + 0x28)))) + 4));
                            if (temp_v0_5 >= 0) {
                            var_f2 = (f32) temp_v0_5;
                        } else {
                            var_f2 = 2.0f * ((f32) ((temp_v0_5 & 1) | (((u32) temp_v0_5) >> 1)));
                        }
                            func_0010C908(arg0, (*((f32 (**)()) 0x10193C))(temp_a0_3, (var_f2 - 2.0f) * (((f32) temp_a0_3) * 0.000030517578f)));
                            *((s32 *) (((u8 *) arg0) + 0x4C)) = 0;
                            *((s32 *) (((u8 *) arg0) + 0x54)) = (s32) ((*((s32 *) (((u8 *) arg0) + 0x54))) + 1);
                            *((f32 *) (((u8 *) arg0) + 0xCC)) = (f32) ((((f32) (*((s32 *) (((u8 *) arg0) + 0x158)))) / D_0016564C) / ((((f32) D_00164AC8) * 60.0f) + 240.0f));
                        case 1:
                            if ((*((s32 *) (((u8 *) arg0) + 0x4C))) < 0x20) {
                            func_0012A5B0(arg0, 0, 3, 0);
                        }
                            if (!((*((s32 *) (((u8 *) arg0) + 0x64))) & 8)) {
                            temp_s0 = *((s32 *) (((u8 *) arg0) + 0xA8));
                            func_0010C1B0(arg0);
                            temp_v0_6 = *((void **) (((u8 *) arg0) + 0x28));
                            if ((*((s32 *) (((u8 *) arg0) + 0xA8))) != temp_s0) {
                                temp_a0_4 = *((void **) (((u8 *) temp_s2) + 0x2C));
                                if (temp_v0_6 != temp_a0_4) {
                                    *((void **) (((u8 *) arg0) + 0x28)) = temp_a0_4;
                                    temp_v0_7 = *((s32 *) (((u8 *) temp_s2) + 0x54));
                                    var_a0_2 = *((s32 *) (((u8 *) temp_a0_4) + 4));
                                    *((s32 *) (((u8 *) arg0) + 0x2C)) = (s32) (*((s32 *) (((u8 *) temp_s2) + 0x40)));
                                    *((s32 *) (((u8 *) arg0) + 0x30)) = temp_v0_7;
                                    *((f32 *) (((u8 *) arg0) + 0x38)) = 0.0f;
                                    *((s32 *) (((u8 *) arg0) + 0x34)) = temp_v0_7;
                                    *((f32 *) (((u8 *) arg0) + 0x40)) = 0.0f;
                                    if (var_a0_2 < 0) {
                                        goto block_45;
                                    }
                                    goto block_44;
                                    goto block_46;
                                }
                            } else {
                                temp_a0_5 = *((void **) (((u8 *) temp_s2) + 0x28));
                                if (temp_v0_6 != temp_a0_5) {
                                    *((void **) (((u8 *) arg0) + 0x28)) = temp_a0_5;
                                    temp_v0_8 = *((s32 *) (((u8 *) temp_s2) + 0x50));
                                    var_a0_2 = *((s32 *) (((u8 *) temp_a0_5) + 4));
                                    *((s32 *) (((u8 *) arg0) + 0x2C)) = (s32) (*((s32 *) (((u8 *) temp_s2) + 0x3C)));
                                    *((s32 *) (((u8 *) arg0) + 0x30)) = temp_v0_8;
                                    *((f32 *) (((u8 *) arg0) + 0x38)) = 0.0f;
                                    *((s32 *) (((u8 *) arg0) + 0x34)) = temp_v0_8;
                                    *((f32 *) (((u8 *) arg0) + 0x40)) = 0.0f;
                                    if (var_a0_2 >= 0) {
                                        block_44:
                                        var_f1_3 = (f32) var_a0_2;
                                    } else {
                                        block_45:
                                        var_f1_3 = 2.0f * ((f32) ((var_a0_2 & 1) | (((u32) var_a0_2) >> 1)));
                                    }
                                    block_46:
                                    *((f32 *) (((u8 *) arg0) + 0x44)) = (f32) (var_f1_3 - 1.0f);
                                }
                            }
                        } else {
                            func_0010C1B0(arg0);
                        }
                            if ((*((f32 *) (((u8 *) arg0) + 0xC8))) <= 0.5f) {
                            if ((*((s32 *) (((u8 *) arg0) + 0x74))) >= 5) {
                                func_00156CA8(arg0, 0);
                            }
                            if ((*((f32 *) (((u8 *) arg0) + 0xC8))) <= 0.0f) {
                                *((f32 *) (((u8 *) arg0) + 0x94)) = (s64) (*((f32 *) (((u8 *) arg0) + 0x80)));
                                *((f32 *) (((u8 *) arg0) + 0x94)) = (f32) (*((f32 *) (((u8 *) arg0) + 0x88)));
                                *((s32 *) (((u8 *) arg0) + 0xC0)) = 2;
                                *((s32 *) (((u8 *) arg0) + 0x6C)) = (s32) (*((s32 *) (((u8 *) arg0) + 0x200)));
                                *((s32 *) (((u8 *) arg0) + 0x60)) = (s32) ((*((s32 *) (((u8 *) arg0) + 0x60))) & 0xFFFFFFEF);
                                *((f32 *) (((u8 *) arg0) + 0xC8)) = 1.0f;
                                *((f32 *) (((u8 *) arg0) + 0xCC)) = 0.0f;
                                var_s0_2 = temp_s2 + (((*((s32 *) (((u8 *) arg0) + 0x74))) * 0x3C) + 0xDC);
                                temp_v1_4 = *((s16 *) (((u8 *) var_s0_2) + 0x12));
                                if ((temp_v1_4 <= 0) || (((*((s32 *) (((u8 *) arg0) + 0x13C))) >= temp_v1_4) && (!((*((s32 *) (((u8 *) arg0) + 0x1C0))) & 0x20)))) {
                                    temp_v1_5 = *((s16 *) (((u8 *) var_s0_2) + 0x14));
                                    if (temp_v1_5 > 0) {
                                        if (((*((s32 *) (((u8 *) arg0) + 0x144))) < temp_v1_5) || ((temp_v1_6 = *((s32 *) (((u8 *) arg0) + 0x1C0)), var_v0 = temp_v1_6 & 8, (temp_v1_6 & 0x40) != 0))) {
                                            goto block_57;
                                        }
                                    } else {
                                        goto block_59;
                                    }
                                } else {
                                    block_57:
                                    *((s32 *) (((u8 *) arg0) + 0x74)) = 0;
                                    var_s0_2 = temp_s2 + 0xDC;
                                    do {
                                        temp_v0_9 = func_00159610(arg0, 2, 1);
                                        *((s32 *) (((u8 *) arg0) + 0x58)) = temp_v0_9;
                                    }
                                    while (temp_v0_9 == (*((s32 *) (((u8 *) arg0) + 0))));
                                    block_59:
                                    var_v0 = (*((s32 *) (((u8 *) arg0) + 0x1C0))) & 8;
                                }
                                if (var_v0 == 0) {
                                    temp_v0_10 = (*((u8 *) (((u8 *) var_s0_2) + 0x1E))) - 1;
                                    switch (temp_v0_10) {
                                        case 7:
                                        case 9:
                                        case 11:
                                            var_v0_2 = *((s32 *) (((u8 *) arg0) + 0));
                                            block_69:
                                        *((s32 *) (((u8 *) arg0) + 0x58)) = var_v0_2;
                                            break;
                                        case 0:
                                        case 1:
                                        case 2:
                                        case 10:
                                            if ((*((s32 *) (((u8 *) arg0) + 0x58))) < 4) {
                                            var_a1 = 1;
                                            block_68:
                                            var_v0_2 = func_00159610(arg0, var_a1, *((s8 *) (((u8 *) var_s0_2) + 0x16)));
                                            goto block_69;
                                        }
                                            break;
                                        default:
                                            break;
                                            if ((*((s32 *) (((u8 *) arg0) + 0x58))) >= 4) {
                                            var_a1 = 0;
                                            goto block_68;
                                        }
                                            break;
                                    }
                                }
                                func_0011A2C8(arg0, 0xA4);
                            }
                        }
                            return;
                    }
                }
            }
                break;
        }
            break;
        case 1:
            var_a0 = *((s32 *) (((u8 *) arg0) + 0x54));
            goto block_22;
    }
}
