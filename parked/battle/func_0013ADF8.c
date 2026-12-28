/* Parked: score 11210. m2c draft made to compile (levers only), not yet worked on by hand. */
#include "common.h"

extern s32 CameraStart();
extern s32 func_00126508();
extern s32 func_0013A110();
extern s32 D_00161808;
extern s32 D_00161B18;
extern s32 D_00164F50;
extern s32 D_00165640;
extern s32 D_00165648;
extern s32 func_0013D708;
extern s32 gSpecialBattle;
extern void *D_001703A0[];
extern f32 (*D_00100A44[])();
extern void *D_001703A8[];
extern void *D_001703B0[];

void func_0013ADF8(void) {
    s32 *var_a0;
    s32 var_a0_2;
    f32 temp_f0;
    f32 temp_f0_2;
    f32 temp_f0_3;
    f32 temp_f0_4;
    f32 temp_f1;
    f32 temp_f1_2;
    f32 temp_f1_3;
    f32 temp_f1_4;
    s32 temp_a0_3;
    s32 temp_v0;
    s32 temp_v0_2;
    s32 temp_v1;
    s32 temp_v1_3;
    s32 temp_v1_5;
    s32 temp_v1_6;
    s32 temp_v1_7;
    s32 var_a1;
    s32 var_v0;
    s32 var_v0_2;
    s32 var_v0_3;
    s32 var_v0_4;
    s32 var_v0_5;
    s32 var_v1;
    s32 var_v1_2;
    u32 temp_a1;
    u32 temp_a1_2;
    u8 temp_a0;
    u8 *temp_a0_2;
    u8 *temp_a0_4;
    u8 *temp_a0_5;
    u8 *temp_a0_6;
    u8 *temp_v0_3;
    u8 *temp_v1_2;
    u8 *temp_v1_4;
    u8 *var_a0_3;
    if (D_001703A0[0] == 0) {
        if ((D_00165640 == 0x80) && (gSpecialBattle < 0x65)) {
            if ((D_00165648 >= 4) || ((*((s32 *) (((u8 *) ((s32 *) (((u8 *) (&D_00161B18)) + (D_00165648 * 0x254)))) + 0x48))) != 0x81)) {
                if ((*((s32 *) (((u8 *) (&D_00161808)) + 0x10))) & 0x200) {
                    temp_a0 = (u8) (*((s8 *) (((u8 *) (&D_00164F50)) + 0x23)));
                    if ((*((s8 *) (((u8 *) (&D_00164F50)) + 0x23))) == 0x11) {
                        *((s8 *) (((u8 *) (&D_00164F50)) + 0x23)) = (s8) (temp_a0 & 0xEF);
                        func_00126508(temp_a0, 0x11);
                    } else {
                        *((s8 *) (((u8 *) (&D_00164F50)) + 0x23)) = 0x11;
                    }
                }
                if (((u8) (*((s8 *) (((u8 *) (&D_00164F50)) + 0x23)))) & 0x10) {
                    var_a0 = &D_00161B18;
                    if ((*((s32 *) (((u8 *) (&D_00161808)) + 0x10))) & 2) {
                        *((s8 *) (((u8 *) (&D_00164F50)) + 0x23)) = (s8) (((u8) (*((s8 *) (((u8 *) (&D_00164F50)) + 0x23)))) & 0xEF);
                    }
                    var_a1 = 0;
                    if (((*((s32 *) (((u8 *) (&D_00161B18)) + 0x48))) < 0x40) || ((var_v1 = 1, (*((s32 *) (((u8 *) (&D_00161B18)) + 0x1E8))) != 0))) {
                        var_a1 = 1;
                        loop_15:
                        var_v1 = var_a1 < 4;
                        var_a0 += 0x95;
                        if (var_v1 != 0) {
                            var_a1 += 1;
                            if (((*((s32 *) (((u8 *) var_a0) + 0x48))) >= 0x40) && ((*((s32 *) (((u8 *) var_a0) + 0x1E8))) == 0)) {
                                goto block_18;
                            }
                            goto loop_15;
                        }
                        func_00126508((u8) var_a0, var_a1, &D_00164F50);
                        return;
                    }
                    block_18:
                    if ((var_v1 == 0) || (((u8) (*((s8 *) (((u8 *) (&D_00164F50)) + 0x23)))) & 0xF)) {
                        func_00126508((u8) var_a0, var_a1, &D_00164F50);
                    }
                }
            }
        }
    } else {
        func_0013A110();
        temp_a0_2 = D_001703A0[0];
        if (temp_a0_2 != 0) {
            if ((*((s32 *) (((u8 *) (&D_00161808)) + 8))) & 0x400) {
                if ((*((s32 *) (((u8 *) temp_a0_2) + 0x3C))) <= 0x1FFFF) {
                    CameraStart(6, 0x40, 0, 0);
                    var_v0 = (*((s32 *) (((u8 *) D_001703A0[0]) + 0x3C))) + 0x20000;
                    goto block_28;
                }
            } else
                if ((*((s32 *) (((u8 *) (&D_00161808)) + 0x14))) & 0x400) {
                var_v0 = (*((s32 *) (((u8 *) temp_a0_2) + 0x3C))) & 0xFFF;
                block_28:
                *((s32 *) (((u8 *) D_001703A0[0]) + 0x3C)) = var_v0;
            }
            temp_v1 = *((s32 *) (((u8 *) D_001703A0[0]) + 0x3C));
            switch (temp_v1) {
                case 8:
                    var_a0_2 = 8;
                    block_43:
                CameraStart(var_a0_2, 0x40, *((s32 *) (((u8 *) D_001703A0[0]) + 0x18)), 0);
                    block_45:
                default:
                    break;
                    *((s32 *) (((u8 *) D_001703A0[0]) + 0x3C)) = (s32) ((*((s32 *) (((u8 *) D_001703A0[0]) + 0x3C))) + 0x10000);
                    break;
                case 2:
                    var_a0_2 = 2;
                    goto block_43;
                case 3:
                    var_a0_2 = 3;
                    goto block_43;
                case 0:
                    CameraStart(0, 0x40, *((s32 *) (((u8 *) D_001703A0[0]) + 0x18)), &func_0013D708);
                    goto block_45;
            }
            if ((*((s32 *) (((u8 *) D_001703A0[0]) + 0))) == 0x10) {
                temp_a0_3 = *((s32 *) (((u8 *) D_001703A0[0]) + 4));
                if (temp_a0_3 >= 0x10) {
                    temp_f1 = (*((f32 *) (((u8 *) D_001703A0[0]) + 0x2C))) + 0.25f;
                    *((f32 *) (((u8 *) D_001703A0[0]) + 0x34)) = 180.0f;
                    *((f32 *) (((u8 *) D_001703A0[0]) + 0x2C)) = temp_f1;
                    if (temp_f1 > 16.0f) {
                        *((f32 *) (((u8 *) D_001703A0[0]) + 0x2C)) = 0.0f;
                    }
                } else {
                    temp_v1_2 = D_001703A0[0];
                    temp_f1_2 = (1.0f - D_00100A44[0](temp_a0_3 << 0xA, D_001703A0[0])) * (-240.0f);
                    *((s32 *) (((u8 *) temp_v1_2) + 4)) = (s32) ((*((s32 *) (((u8 *) temp_v1_2) + 4))) + 1);
                    *((f32 *) (((u8 *) temp_v1_2) + 0x34)) = (f32) (temp_f1_2 + 180.0f);
                }
                temp_a0_4 = D_001703A0[0];
                temp_v1_3 = *((s32 *) (((u8 *) temp_a0_4) + 0x24));
                temp_a1 = temp_v1_3 + 0x200;
                if (temp_v1_3 != 0) {
                    if (temp_a1 < 0x401U) {
                        var_v0_2 = *((s32 *) (((u8 *) temp_a0_4) + 0xC));
                        if ((*((s32 *) (((u8 *) temp_a0_4) + 8))) < 2) {
                        } else {
                            var_v0_2 = (var_v0_2 - 2) & 3;
                        }
                        *((s32 *) (((u8 *) temp_a0_4) + 0x28)) = (s32) (var_v0_2 << 0xE);
                        temp_v1_4 = D_001703A0[0];
                        *((s32 *) (((u8 *) temp_v1_4) + 0x24)) = 0;
                        if ((*((s32 *) (((u8 *) temp_v1_4) + 0x1C))) == 0) {
                            *((f32 *) (((u8 *) temp_v1_4) + 0x2C)) = -1.0f;
                            goto block_85;
                        }
                        goto block_86;
                    }
                    if (temp_v1_3 > 0) {
                        if (temp_v1_3 < 0x1801) {
                            if (temp_v1_3 < 0x1001) {
                                temp_v0 = *((s32 *) (((u8 *) temp_a0_4) + 0x28));
                                if (temp_v1_3 >= 0x601) {
                                    *((s32 *) (((u8 *) temp_a0_4) + 0x24)) = (s32) (temp_v1_3 - 0x400);
                                    var_v0_3 = temp_v0 + 0x400;
                                } else {
                                    *((s32 *) (((u8 *) temp_a0_4) + 0x24)) = (s32) (temp_v1_3 - 0x200);
                                    var_v0_3 = temp_v0 + 0x200;
                                }
                            } else {
                                *((s32 *) (((u8 *) temp_a0_4) + 0x24)) = (s32) (temp_v1_3 - 0x600);
                                var_v0_3 = (*((s32 *) (((u8 *) temp_a0_4) + 0x28))) + 0x600;
                            }
                        } else {
                            *((s32 *) (((u8 *) temp_a0_4) + 0x24)) = (s32) (temp_v1_3 - 0x800);
                            var_v0_3 = (*((s32 *) (((u8 *) temp_a0_4) + 0x28))) + 0x800;
                        }
                    } else
                        if (temp_v1_3 >= (-0x1800)) {
                        if (temp_v1_3 >= (-0x1000)) {
                            if (temp_v1_3 < (-0x600)) {
                                *((s32 *) (((u8 *) temp_a0_4) + 0x24)) = (s32) (temp_v1_3 + 0x400);
                                var_v0_3 = (*((s32 *) (((u8 *) temp_a0_4) + 0x28))) - 0x400;
                            } else {
                                *((s32 *) (((u8 *) temp_a0_4) + 0x24)) = (s32) temp_a1;
                                var_v0_3 = (*((s32 *) (((u8 *) temp_a0_4) + 0x28))) - 0x200;
                            }
                        } else {
                            *((s32 *) (((u8 *) temp_a0_4) + 0x24)) = (s32) (temp_v1_3 + 0x600);
                            var_v0_3 = (*((s32 *) (((u8 *) temp_a0_4) + 0x28))) - 0x600;
                        }
                    } else {
                        *((s32 *) (((u8 *) temp_a0_4) + 0x24)) = (s32) (temp_v1_3 + 0x800);
                        var_v0_3 = (*((s32 *) (((u8 *) temp_a0_4) + 0x28))) - 0x800;
                    }
                    *((s32 *) (((u8 *) temp_a0_4) + 0x28)) = var_v0_3;
                    goto block_85;
                }
                block_85:
                if ((*((s32 *) (((u8 *) D_001703A0[0]) + 0x1C))) != 0) {
                    block_86:
                    temp_a0_5 = D_001703A0[0];
                    temp_v1_5 = *((s32 *) (((u8 *) temp_a0_5) + 0x1C));
                    temp_a1_2 = temp_v1_5 + 0x200;
                    if (temp_a1_2 < 0x401U) {
                        temp_v1_6 = *((s32 *) (((u8 *) temp_a0_5) + 8));
                        switch (temp_v1_6) {
                            case 0:
                                *((s32 *) (((u8 *) temp_a0_5) + 0x20)) = 0;
                                break;
                            case 1:
                                var_v0_4 = 0x2020;
                                block_98:
                            *((s32 *) (((u8 *) temp_a0_5) + 0x20)) = var_v0_4;
                                break;
                            case 2:
                                var_v0_4 = 0x8000;
                                goto block_98;
                            case 3:
                                var_v0_4 = -0x5FE0;
                                goto block_98;
                        }
                        *((s32 *) (((u8 *) D_001703A0[0]) + 0x1C)) = 0;
                        if ((*((s32 *) (((u8 *) D_001703A0[0]) + 0x24))) == 0) {
                            *((f32 *) (((u8 *) D_001703A0[0]) + 0x2C)) = -1.0f;
                        }
                    } else {
                        if (temp_v1_5 > 0) {
                            if (temp_v1_5 < 0x1801) {
                                if (temp_v1_5 < 0x1001) {
                                    temp_v0_2 = *((s32 *) (((u8 *) temp_a0_5) + 0x20));
                                    if (temp_v1_5 >= 0x601) {
                                        *((s32 *) (((u8 *) temp_a0_5) + 0x1C)) = (s32) (temp_v1_5 - 0x400);
                                        var_v0_5 = temp_v0_2 + 0x400;
                                    } else {
                                        *((s32 *) (((u8 *) temp_a0_5) + 0x1C)) = (s32) (temp_v1_5 - 0x200);
                                        var_v0_5 = temp_v0_2 + 0x200;
                                    }
                                } else {
                                    *((s32 *) (((u8 *) temp_a0_5) + 0x1C)) = (s32) (temp_v1_5 - 0x600);
                                    var_v0_5 = (*((s32 *) (((u8 *) temp_a0_5) + 0x20))) + 0x600;
                                }
                            } else {
                                *((s32 *) (((u8 *) temp_a0_5) + 0x1C)) = (s32) (temp_v1_5 - 0x800);
                                var_v0_5 = (*((s32 *) (((u8 *) temp_a0_5) + 0x20))) + 0x800;
                            }
                        } else
                            if (temp_v1_5 >= (-0x1800)) {
                            if (temp_v1_5 >= (-0x1000)) {
                                if (temp_v1_5 < (-0x600)) {
                                    *((s32 *) (((u8 *) temp_a0_5) + 0x1C)) = (s32) (temp_v1_5 + 0x400);
                                    var_v0_5 = (*((s32 *) (((u8 *) temp_a0_5) + 0x20))) - 0x400;
                                } else {
                                    *((s32 *) (((u8 *) temp_a0_5) + 0x1C)) = (s32) temp_a1_2;
                                    var_v0_5 = (*((s32 *) (((u8 *) temp_a0_5) + 0x20))) - 0x200;
                                }
                            } else {
                                *((s32 *) (((u8 *) temp_a0_5) + 0x1C)) = (s32) (temp_v1_5 + 0x600);
                                var_v0_5 = (*((s32 *) (((u8 *) temp_a0_5) + 0x20))) - 0x600;
                            }
                        } else {
                            *((s32 *) (((u8 *) temp_a0_5) + 0x1C)) = (s32) (temp_v1_5 + 0x800);
                            var_v0_5 = (*((s32 *) (((u8 *) temp_a0_5) + 0x20))) - 0x800;
                        }
                        *((s32 *) (((u8 *) temp_a0_5) + 0x20)) = var_v0_5;
                    }
                }
            }
            if ((*((s32 *) (((u8 *) D_001703A0[0]) + 0))) & 0x40) {
                if ((*((s32 *) (((*((s32 *) (((u8 *) (*((void **) (((u8 *) D_001703A0[0]) + 0x18)))) + 0x58))) * 0x254) + ((u8 *) (&D_00161B18))))) < 4) {
                    var_a0_3 = D_001703A8[0];
                    var_v1_2 = (*((s32 *) (((u8 *) var_a0_3) + 0x18))) + 0x200;
                } else {
                    var_a0_3 = D_001703B0[0];
                    var_v1_2 = (*((s32 *) (((u8 *) var_a0_3) + 0x18))) - 0x200;
                }
                *((s32 *) (((u8 *) var_a0_3) + 0x18)) = var_v1_2;
            }
            temp_a0_6 = D_001703A0[0];
            temp_v1_7 = *((s32 *) (((u8 *) temp_a0_6) + 0x78));
            switch (temp_v1_7) {
                case 1:
                    temp_f1_3 = *((f32 *) (((u8 *) temp_a0_6) + 0x84));
                    temp_f1_4 = temp_f1_3 + ((1.3f - temp_f1_3) * 0.1f);
                    *((f32 *) (((u8 *) temp_a0_6) + 0x84)) = temp_f1_4;
                    if (temp_f1_4 > 1.2f) {
                    *((s32 *) (((u8 *) temp_a0_6) + 0x78)) = 2;
                }
                    temp_v0_3 = D_001703A0[0];
                    temp_f0 = (*((f32 *) (((u8 *) temp_v0_3) + 0x88))) + 0.0625f;
                    *((f32 *) (((u8 *) temp_v0_3) + 0x88)) = temp_f0;
                    if (temp_f0 > 1.0f) {
                    *((f32 *) (((u8 *) temp_v0_3) + 0x88)) = 1.0f;
                }
                    break;
                case 2:
                    temp_f0_2 = *((f32 *) (((u8 *) temp_a0_6) + 0x84));
                    temp_f0_3 = temp_f0_2 - ((1.3f - temp_f0_2) * 0.1f);
                    *((f32 *) (((u8 *) temp_a0_6) + 0x84)) = temp_f0_3;
                    if (temp_f0_3 < 1.0f) {
                    *((f32 *) (((u8 *) temp_a0_6) + 0x84)) = 1.0f;
                    *((s32 *) (((u8 *) temp_a0_6) + 0x78)) = 3;
                }
                    break;
                case 4:
                    temp_f0_4 = (*((f32 *) (((u8 *) temp_a0_6) + 0x88))) - 0.125f;
                    *((f32 *) (((u8 *) temp_a0_6) + 0x88)) = temp_f0_4;
                    *((f32 *) (((u8 *) temp_a0_6) + 0x84)) = (f32) ((*((f32 *) (((u8 *) temp_a0_6) + 0x84))) + 0.1f);
                    if (temp_f0_4 < 0.0f) {
                    *((f32 *) (((u8 *) temp_a0_6) + 0x88)) = 0.0f;
                    *((s32 *) (((u8 *) temp_a0_6) + 0x78)) = 0;
                }
                    break;
            }
        }
    }
}
