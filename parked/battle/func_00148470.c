/* Parked: score 9325. m2c draft made to compile (levers only), not yet worked on by hand. */
#include "common.h"

extern s32 D_00161880;
extern s32 D_00161884;
extern s32 D_00161B18;
extern s32 D_00164F50;
extern s32 D_00165690;
extern u8 D_0016ABA0;
extern u8 D_0016ABC8;
extern u8 D_0016ABF0;
extern u32 D_00161818;
extern char D_00165680[];
extern u8 *D_001661A8;
extern s32 MessageClose();
extern s32 MessageShow();
extern s32 MusicPlayStream();
extern s32 SePlay();
extern s32 SoundSetVolume();
extern s32 func_00117848();
extern s32 func_001331D8();
extern s32 func_00147FB0();
extern s32 func_00148148();
extern s32 func_00148158();
extern s32 func_00148210();
extern s32 func_00148288();

void func_00148470(void) {
    f32 temp_f0;
    f32 temp_f0_2;
    f32 temp_f1;
    f32 temp_f1_2;
    f32 temp_f1_3;
    f32 temp_f20;
    f32 temp_f20_2;
    f32 temp_f2;
    s32 *var_a0;
    s32 *var_v1;
    s32 temp_a0;
    s32 temp_a0_2;
    s32 temp_v0;
    s32 temp_v0_10;
    s32 temp_v0_12;
    s32 temp_v0_13;
    s32 temp_v0_14;
    s32 temp_v0_15;
    s32 temp_v0_16;
    s32 temp_v0_2;
    s32 temp_v0_3;
    s32 temp_v0_4;
    s32 temp_v0_5;
    s32 temp_v0_6;
    s32 temp_v0_7;
    s32 temp_v0_9;
    s32 temp_v1;
    s32 temp_v1_2;
    s32 temp_v1_3;
    s32 temp_v1_4;
    s32 var_a0_2;
    s32 var_a0_3;
    s32 var_a2;
    s32 var_a2_2;
    s32 var_a2_3;
    s32 var_a3;
    s32 var_a3_2;
    s32 var_v0;
    s32 var_v0_2;
    s8 *var_a1;
    u32 temp_t0;
    u8 *temp_s0;
    u8 *temp_v0_11;
    u8 *temp_v0_8;
    temp_s0 = *((void **) 0x1708FC);
    if (temp_s0 != 0) {
        temp_t0 = *((u32 *) (((u8 *) temp_s0) + 0));
        switch (temp_t0) {
            case 0:
                func_00147FB0();
                *((s32 *) (((u8 *) temp_s0) + 8)) = 1;
                *((s32 *) (((u8 *) temp_s0) + 4)) = 0x40;
                *((u32 *) (((u8 *) temp_s0) + 0)) = (u32) ((*((u32 *) (((u8 *) temp_s0) + 0))) + 1);
            case 1:
                func_00148148();
                temp_v0 = (*((s32 *) (((u8 *) temp_s0) + 4))) - 1;
                *((s32 *) (((u8 *) temp_s0) + 4)) = temp_v0;
                if (temp_v0 <= 0) {
                var_a0 = temp_s0 + 0x40;
                if ((*((s32 *) (((u8 *) temp_s0) + 8))) == 0) {
                    func_001331D8(0);
                    var_v0 = 0x40;
                    block_98:
                    *((s32 *) (((u8 *) temp_s0) + 4)) = var_v0;
                    block_99:
                    var_a0 = temp_s0 + 0x40;
                    *((u32 *) (((u8 *) temp_s0) + 0)) = (u32) ((*((u32 *) (((u8 *) temp_s0) + 0))) + 1);
                }
            } else {
                default:
                    break;
                block_106:
                var_a0 = temp_s0 + 0x40;
            }
                block_107:
            var_v1 = var_a0;
                var_a0_2 = 3;
                do {
                temp_v0_2 = *var_v1;
                if (temp_v0_2 > 0) {
                    *var_v1 = temp_v0_2 - 1;
                }
                var_a0_2 -= 1;
                var_v1 += 4;
            }
            while (var_a0_2 >= 0);
                break;
            case 2:
                temp_a0 = *((s32 *) (((u8 *) temp_s0) + 4));
                if (temp_a0 >= 0) {
                if (temp_a0 >= 0x20) {
                    temp_f1 = 1.0f - (*((f32 (**)()) 0x100598))((temp_a0 - 0x20) << 9);
                    *((f32 *) (((u8 *) temp_s0) + 0x88)) = (f32) ((temp_f1 * 1280.0f) + 192.0f);
                    *((f32 *) (((u8 *) temp_s0) + 0x5C)) = (f32) ((temp_f1 * 640.0f) + 52.0f);
                }
                temp_f1_2 = 1.0f - (*((s32 (**)()) 0x100598))((*((s32 *) (((u8 *) temp_s0) + 4))) << 8);
                temp_f1_3 = temp_f1_2 * 2048.0f;
                temp_f0 = (temp_f1_2 * 1920.0f) + 388.0f;
                temp_v0_3 = (*((s32 *) (((u8 *) temp_s0) + 4))) - 1;
                temp_f2 = (temp_f1_2 * 1280.0f) + 48.0f;
                *((s32 *) (((u8 *) temp_s0) + 4)) = temp_v0_3;
                *((f32 *) (((u8 *) temp_s0) + 0x1C)) = temp_f0;
                *((f32 *) (((u8 *) temp_s0) + 0x10)) = temp_f2;
                *((f32 *) (((u8 *) temp_s0) + 0x14)) = (f32) (temp_f1_3 + 48.0f);
                if (temp_v0_3 < 0) {
                    var_a0_3 = 9;
                    if (D_00165690 > 0) {
                        block_12:
                        SePlay(var_a0_3, 0);
                    }
                }
                goto block_106;
            }
                if (D_00161818 & 4) {
                SePlay(2, 0);
                var_v0 = 0x20;
                goto block_98;
            }
                goto block_106;
                goto block_107;
            case 3:
                temp_a0_2 = *((s32 *) (((u8 *) temp_s0) + 4));
                if (temp_a0_2 >= 0) {
                temp_f0_2 = 48.0f - ((1.0f - (*((f32 (**)()) 0x100A44))(temp_a0_2 << 9)) * 1024.0f);
                *((f32 *) (((u8 *) temp_s0) + 0x84)) = temp_f0_2;
                *((f32 *) (((u8 *) temp_s0) + 0x14)) = temp_f0_2;
                var_a0 = temp_s0 + 0x40;
                temp_f20 = (1.0f - (*((s32 (**)()) 0x100598))((*((s32 *) (((u8 *) temp_s0) + 4))) << 9)) * 2048.0f;
                *((s32 *) (((u8 *) temp_s0) + 4)) = (s32) ((*((s32 *) (((u8 *) temp_s0) + 4))) - 1);
                temp_f20_2 = temp_f20 + 48.0f;
                *((f32 *) (((u8 *) temp_s0) + 0xB0)) = temp_f20_2;
                *((f32 *) (((u8 *) temp_s0) + 0x18)) = temp_f20_2;
            } else {
                temp_v1 = (*((s32 *) (((u8 *) (&D_00164F50)) + 4))) + func_00148210(temp_s0 + 0x24, *((s32 *) (((u8 *) D_00165680) + 4)));
                *((s32 *) (((u8 *) (&D_00164F50)) + 4)) = temp_v1;
                if (temp_v1 < 0) {
                    *((s32 *) (((u8 *) (&D_00164F50)) + 4)) = 0;
                } else
                    if (temp_v1 > 0x98967F) {
                    *((s32 *) (((u8 *) (&D_00164F50)) + 4)) = 0x98967F;
                }
                temp_v1_2 = (*((s32 *) (((u8 *) (&D_00164F50)) + 8))) + func_00148210(temp_s0 + 0x28, *((s32 *) (((u8 *) D_00165680) + 8)));
                *((s32 *) (((u8 *) (&D_00164F50)) + 8)) = temp_v1_2;
                if (temp_v1_2 < 0) {
                    *((s32 *) (((u8 *) (&D_00164F50)) + 8)) = 0;
                } else
                    if (temp_v1_2 > 0x1869F) {
                    *((s32 *) (((u8 *) (&D_00164F50)) + 8)) = 0x1869F;
                }
                temp_v1_3 = (*((s32 *) (((u8 *) (&D_00164F50)) + 0xC))) + func_00148210(temp_s0 + 0x2C, *((s32 *) (((u8 *) D_00165680) + 0xC)));
                *((s32 *) (((u8 *) (&D_00164F50)) + 0xC)) = temp_v1_3;
                if (temp_v1_3 < 0) {
                    *((s32 *) (((u8 *) (&D_00164F50)) + 0xC)) = 0;
                } else
                    if (temp_v1_3 > 0x1869F) {
                    *((s32 *) (((u8 *) (&D_00164F50)) + 0xC)) = 0x1869F;
                }
                func_00148288(func_00148210(temp_s0 + 0x20, *((s32 *) (((u8 *) D_00165680) + 0))));
                if (!(D_00161880 & 3)) {
                    if ((*((s32 *) (((u8 *) temp_s0) + 0x24))) > 0) {
                        goto block_36;
                    }
                    if ((((*((s32 *) (((u8 *) temp_s0) + 0x28))) > 0) || ((*((s32 *) (((u8 *) temp_s0) + 0x2C))) > 0)) || ((*((s32 *) (((u8 *) temp_s0) + 0x20))) > 0)) {
                        block_36:
                        SePlay(0xC, 0);
                    }
                }
                if (D_00161818 & 4) {
                    temp_v0_4 = (*((s32 *) (((u8 *) (&D_00164F50)) + 4))) + (*((s32 *) (((u8 *) temp_s0) + 0x24)));
                    *((s32 *) (((u8 *) (&D_00164F50)) + 4)) = temp_v0_4;
                    if (temp_v0_4 < 0) {
                        *((s32 *) (((u8 *) (&D_00164F50)) + 4)) = 0;
                    } else
                        if (temp_v0_4 > 0x98967F) {
                        *((s32 *) (((u8 *) (&D_00164F50)) + 4)) = 0x98967F;
                    }
                    *((s32 *) (((u8 *) temp_s0) + 0x24)) = 0;
                    temp_v0_5 = (*((s32 *) (((u8 *) (&D_00164F50)) + 8))) + (*((s32 *) (((u8 *) temp_s0) + 0x28)));
                    *((s32 *) (((u8 *) (&D_00164F50)) + 8)) = temp_v0_5;
                    if (temp_v0_5 < 0) {
                        *((s32 *) (((u8 *) (&D_00164F50)) + 8)) = 0;
                    } else
                        if (temp_v0_5 > 0x1869F) {
                        *((s32 *) (((u8 *) (&D_00164F50)) + 8)) = 0x1869F;
                    }
                    *((s32 *) (((u8 *) temp_s0) + 0x28)) = 0;
                    temp_v0_6 = (*((s32 *) (((u8 *) (&D_00164F50)) + 0xC))) + (*((s32 *) (((u8 *) temp_s0) + 0x2C)));
                    *((s32 *) (((u8 *) (&D_00164F50)) + 0xC)) = temp_v0_6;
                    if (temp_v0_6 < 0) {
                        *((s32 *) (((u8 *) (&D_00164F50)) + 0xC)) = 0;
                    } else
                        if (temp_v0_6 > 0x1869F) {
                        *((s32 *) (((u8 *) (&D_00164F50)) + 0xC)) = 0x1869F;
                    }
                    *((s32 *) (((u8 *) temp_s0) + 0x2C)) = 0;
                    func_00148288(*((s32 *) (((u8 *) temp_s0) + 0x20)));
                    *((s32 *) (((u8 *) temp_s0) + 0x20)) = 0;
                    SePlay(2, 0);
                    func_00117848(1, 0, -0x01000000, 0x40);
                    SoundSetVolume(0x7E, 0, 0xDC);
                    var_v0 = 0x48;
                    goto block_98;
                }
                goto block_106;
            }
                goto block_107;
            case 4:
                temp_v0_7 = (*((s32 *) (((u8 *) temp_s0) + 4))) - 1;
                *((s32 *) (((u8 *) temp_s0) + 4)) = temp_v0_7;
                if (temp_v0_7 <= 0) {
                if (D_001661A8 != 0) {
                    *((s32 *) (((u8 *) ((&D_00161B18) + ((*((s32 *) (((u8 *) temp_s0) + 0xC))) * 0x254))) + 0x104)) = 0;
                }
                var_a2 = 0;
                var_a0 = temp_s0 + 0x40;
                var_a1 = D_00165680 + 0x14;
                loop_56:
                if ((*((s32 *) (((u8 *) var_a1) + (-4)))) > 0) {
                    temp_v1_4 = *((s32 *) (((u8 *) var_a1) + 0));
                    if (((u32) (temp_v1_4 - 0x33)) >= 9U) {
                        var_v0_2 = var_a2 < 8;
                        if (((u32) (temp_v1_4 - 0x2BD)) >= 0xAU) {
                            goto block_59;
                        }
                    } else {
                        var_v0_2 = var_a2 < 8;
                    }
                } else {
                    block_59:
                    var_a2 += 1;
                    var_v0_2 = var_a2 < 8;
                    var_a1 += 8;
                    if (var_v0_2 == 0) {
                    } else {
                        goto loop_56;
                    }
                }
                if (var_v0_2 != 0) {
                    *((u32 *) (((u8 *) temp_s0) + 0)) = 0x10U;
                } else {
                    *((u32 *) (((u8 *) temp_s0) + 0)) = 0x20U;
                }
            } else {
                goto block_106;
            }
                goto block_107;
            case 16:
                MusicPlayStream(0x299);
                if ((*((s32 *) (((u8 *) D_00165680) + 0x10))) > 0) {
                var_a2_2 = 1;
                if (((u32) ((*((s32 *) (((u8 *) D_00165680) + 0x14))) - 0x2BD)) >= 8U) {
                    goto block_68;
                }
                goto block_72;
            }
                block_68:
            var_a3 = 1;
                loop_69:
            var_a2_2 = var_a3 < 8;
                if (var_a2_2 != 0) {
                temp_v0_8 = D_00165680 + (var_a3 * 8);
                var_a3 += 1;
                if (((*((s32 *) (((u8 *) temp_v0_8) + 0x10))) > 0) && (((u32) ((*((s32 *) (((u8 *) temp_v0_8) + 0x14))) - 0x2BD)) < 8U)) {
                    block_72:
                    if (var_a2_2 == 0) {
                        goto block_73;
                    }
                    MessageShow(&D_0016ABA0, 0x28, 0);
                    *((s32 *) (((u8 *) temp_s0) + 4)) = 8;
                    *((u32 *) (((u8 *) temp_s0) + 0)) = (u32) ((*((u32 *) (((u8 *) temp_s0) + 0))) + 1);
                    case 17:
                        temp_v0_9 = *((s32 *) (((u8 *) temp_s0) + 4));
                    temp_v0_10 = temp_v0_9 - 1;
                    if (temp_v0_9 <= 0) {
                        if (D_00161818 & 4) {
                            SePlay(0x0, 0);
                            goto block_99;
                        }
                        goto block_106;
                    }
                    *((s32 *) (((u8 *) temp_s0) + 4)) = temp_v0_10;
                    if (temp_v0_10 == 0) {
                        var_a0_3 = 0x1E;
                        goto block_12;
                    }
                    goto block_106;
                    goto block_107;
                }
                goto loop_69;
            }
                block_73:
            *((u32 *) (((u8 *) temp_s0) + 0)) = (u32) ((*((u32 *) (((u8 *) temp_s0) + 0))) + 2);
                return;
            case 18:
                if (((*((s32 *) (((u8 *) D_00165680) + 0x10))) <= 0) || ((var_a2_3 = 1, (((u32) ((*((s32 *) (((u8 *) D_00165680) + 0x14))) - 0x33)) < 7U) == 0))) {
                var_a3_2 = 1;
                loop_83:
                var_a2_3 = var_a3_2 < 8;
                if (var_a2_3 != 0) {
                    temp_v0_11 = D_00165680 + (var_a3_2 * 8);
                    var_a3_2 += 1;
                    if (((*((s32 *) (((u8 *) temp_v0_11) + 0x10))) > 0) && (((u32) ((*((s32 *) (((u8 *) temp_v0_11) + 0x14))) - 0x33)) < 7U)) {
                        goto block_86;
                    }
                    goto loop_83;
                }
                goto block_87;
            }
                block_86:
            if (var_a2_3 == 0) {
                block_87:
                *((u32 *) (((u8 *) temp_s0) + 0)) = (u32) (temp_t0 + 2);
                return;
            }
                MessageShow(&D_0016ABC8, 0x28, 0);
                *((s32 *) (((u8 *) temp_s0) + 4)) = 8;
                *((u32 *) (((u8 *) temp_s0) + 0)) = (u32) ((*((u32 *) (((u8 *) temp_s0) + 0))) + 1);
            case 19:
                temp_v0_12 = *((s32 *) (((u8 *) temp_s0) + 4));
                temp_v0_13 = temp_v0_12 - 1;
                if (temp_v0_12 <= 0) {
                if (D_00161818 & 4) {
                    SePlay(2, 0);
                    goto block_99;
                }
                goto block_106;
            }
                *((s32 *) (((u8 *) temp_s0) + 4)) = temp_v0_13;
                if (temp_v0_13 == 0) {
                var_a0_3 = 0x1E;
                goto block_12;
            }
                goto block_106;
                goto block_107;
            case 20:
                MessageShow(&D_0016ABF0, 0x28, 0);
                *((s32 *) (((u8 *) temp_s0) + 4)) = 8;
                *((u32 *) (((u8 *) temp_s0) + 0)) = (u32) ((*((u32 *) (((u8 *) temp_s0) + 0))) + 1);
            case 21:
                temp_v0_14 = *((s32 *) (((u8 *) temp_s0) + 4));
                if (temp_v0_14 <= 0) {
                if (D_00161818 & 4) {
                    SePlay(2, 0);
                    MessageClose();
                    SoundSetVolume(0x7E, 0, 0xC8);
                    var_v0 = 0x10;
                    goto block_98;
                }
                goto block_106;
            }
                var_a0 = temp_s0 + 0x40;
                *((s32 *) (((u8 *) temp_s0) + 4)) = (s32) (temp_v0_14 - 1);
                goto block_107;
            case 22:
                temp_v0_15 = (*((s32 *) (((u8 *) temp_s0) + 4))) - 1;
                *((s32 *) (((u8 *) temp_s0) + 4)) = temp_v0_15;
                if (temp_v0_15 <= 0) {
                var_a0 = temp_s0 + 0x40;
                *((u32 *) (((u8 *) temp_s0) + 0)) = 0x20U;
            } else {
                goto block_106;
            }
                goto block_107;
            case 32:
                *((s32 *) (((u8 *) temp_s0) + 4)) = 5;
                *((u32 *) (((u8 *) temp_s0) + 0)) = (u32) (temp_t0 + 1);
            case 33:
                temp_v0_16 = (*((s32 *) (((u8 *) temp_s0) + 4))) - 1;
                *((s32 *) (((u8 *) temp_s0) + 4)) = temp_v0_16;
                if (temp_v0_16 <= 0) {
                (*((s32 (**)()) 0x102240))(0x7E);
                func_00148158();
                D_00161884 = 1;
                return;
            }
                goto block_106;
        }
    }
}
