/* Parked: score 11515. m2c draft made to compile (levers only), not yet worked on by hand. */
#include "common.h"

extern s32 CameraStart();
extern s32 KeyListFind();
extern s32 MusicPlayStream();
extern s32 PanelSetValue();
extern s32 SePlay();
extern s32 ShakeOffset();
extern s32 SoundSetVolume();
extern s32 UnitPartPosition();
extern s32 VoicePlayStored();
extern s32 VoicePlayStream();
extern f32 func_0010C130();
extern s32 func_0010C908();
extern s32 func_00117848();
extern s32 func_0011A370();
extern s32 func_0011A400();
extern s32 func_0011BA80();
extern s32 func_0011C588();
extern s32 func_0011F6F0();
extern s32 func_0012A5B0();
extern s32 func_001332E0();
extern s32 func_0014A520();
extern s32 D_00161800;
extern s32 *D_00161804;
extern s32 D_00161818;
extern s32 D_00161884;
extern s32 D_00161888;
extern s32 D_0016188C;
extern s32 D_00161B18;
extern s32 D_00164AC8;
extern s32 D_00165648;
extern s32 *D_001656F4;
extern s32 D_00165C48;
extern s32 D_0016B920;
extern s32 D_0016B958;
extern s32 func_00151E40;
extern u8 *gItems;

void func_00151608(void *arg0) {
    u8 sp[16];
    s32 *var_v1;
    f32 temp_f0;
    f32 temp_f1;
    f32 temp_f20;
    f32 var_f0;
    f32 var_f1;
    u32 temp_a0;
    s32 temp_a0_2;
    s32 temp_a0_3;
    s32 temp_v1;
    s32 temp_v1_3;
    s32 var_a0;
    s32 var_a0_2;
    s32 var_a2;
    s32 var_a3;
    s32 var_v0;
    s32 var_v0_2;
    s32 var_v0_3;
    u32 temp_a1;
    u32 temp_v1_2;
    u8 *temp_s2;
    u8 *temp_v0_2;
    u8 *temp_v0_3;
    u8 *var_a1;
    u8 *var_v1_2;
    temp_v1 = *((s32 *) (((u8 *) arg0) + 0x50));
    temp_s2 = *((void **) (((u8 *) arg0) + 0x120));
    switch (temp_v1) {
        case 0:
            temp_v1_2 = *((u32 *) (((u8 *) arg0) + 0x54));
            switch (temp_v1_2) {
            case 3:
                if ((*((s32 *) (((u8 *) arg0) + 0x4C))) >= 0x11) {
                var_a3 = 0;
                if (((*((s32 *) (((u8 *) (&D_00161B18)) + 0x48))) != 2) || ((*((s32 *) (((u8 *) (&D_00161B18)) + 0x50))) != 1)) {
                    loop_59:
                    var_a3 += 1;
                    if (var_a3 < 4) {
                        if (((*((s32 *) (((u8 *) ((&D_00161B18) + (var_a3 * 0x254))) + 0x48))) == 2) && ((*((s32 *) (((u8 *) ((&D_00161B18) + (var_a3 * 0x254))) + 0x50))) == 1)) {
                        } else {
                            goto loop_59;
                        }
                    }
                }
                if ((D_00164AC8 <= 0) && (var_a3 >= 4)) {
                    *((u32 *) (((u8 *) arg0) + 0x54)) = 0U;
                    *((s32 *) (((u8 *) arg0) + 0x50)) = 3;
                } else {
                    if (D_00165648 == (*((s32 *) (((u8 *) arg0) + 0)))) {
                        SoundSetVolume(0x7E, 0xFF, 0xE6, var_a3);
                        func_0011A400(*((s32 *) (((u8 *) arg0) + 0)));
                        CameraStart(1, 0x80, 0, 0);
                    }
                    *((s32 *) (((u8 *) arg0) + 0x50)) = 2;
                    *((u32 *) (((u8 *) arg0) + 0x54)) = 1U;
                }
            }
                block_69:
            block_70:
            default:
                break;
                if (KeyListFind(arg0, 2, 0) != 0) {
                *((s32 *) (((u8 *) arg0) + 0x3C)) = 0;
            }
                break;
            case 0:
                func_0011A370(arg0, 2);
                if (D_00165648 == (*((s32 *) (((u8 *) arg0) + 0)))) {
                if (D_00164AC8 <= 0) {
                    SoundSetVolume(0x7E, 0, 0xE6);
                } else {
                    SoundSetVolume(0x7E, 0xE0, 0xE6);
                }
                D_0016188C = 0;
                D_00161888 = 3;
                CameraStart(2, 0x40, arg0, 0);
                var_v1 = &D_00161B18;
                var_a1 = arg0 + 0x80;
                var_a0 = 3;
                do {
                    var_a0 -= 1;
                    if (((*((s32 *) (((u8 *) var_v1) + 0x134))) <= 0) && ((*((s32 *) (((u8 *) var_v1) + 0x48))) >= 2)) {
                        *((s32 *) (((u8 *) var_v1) + 0x60)) = (s32) ((*((s32 *) (((u8 *) var_v1) + 0x60))) | 8);
                    }
                    var_v1 += 0x254;
                }
                while (var_a0 >= 0);
                D_00165C48 = -1;
            } else {
                var_a1 = arg0 + 0x80;
            }
                SePlay((*((((*((s32 *) (((u8 *) temp_s2) + 0))) - 1) * 4) + (&D_0016B958))) + 0xA, var_a1, &D_0016B958);
                *((s32 *) (((u8 *) arg0) + 0x4C)) = 0;
                *((u32 *) (((u8 *) arg0) + 0x54)) = (u32) ((*((u32 *) (((u8 *) arg0) + 0x54))) + 1);
            case 1:
                temp_f20 = (*((f32 (**)()) 0x100A44))(*((s32 *) (((u8 *) arg0) + 0xA8))) * 5.0f;
                ShakeOffset(arg0, temp_f20, 0, (*((f32 (**)()) 0x100598))(*((s32 *) (((u8 *) arg0) + 0xA8))) * 5.0f);
                if ((*((s32 *) (((u8 *) arg0) + 0x4C))) >= 7) {
                var_a2 = *((s32 *) (((u8 *) arg0) + 0));
                *((f32 *) (((u8 *) arg0) + 0x98)) = 0.0f;
                *((u32 *) (((u8 *) arg0) + 0x54)) = (u32) ((*((u32 *) (((u8 *) arg0) + 0x54))) + 1);
                *((s32 *) (((u8 *) arg0) + 0x4C)) = 0;
                *((f32 *) (((u8 *) arg0) + 0xA0)) = 0.0f;
                *((f32 *) (((u8 *) arg0) + 0x9C)) = 0.0f;
                if (var_a2 < 4) {
                    do {
                        temp_v0_2 = (&D_00161B18) + (var_a2 * 0x254);
                        if (((*((s32 *) (((u8 *) temp_v0_2) + 0x48))) == 2) && ((*((s32 *) (((u8 *) temp_v0_2) + 0x50))) == 0)) {
                            D_00165648 = var_a2;
                        }
                        var_a2 += 1;
                    }
                    while (var_a2 < 4);
                }
            }
                goto block_70;
            case 2:
                temp_f1 = *((f32 *) (((u8 *) arg0) + 0x68));
                if (temp_f1 > 0.0f) {
                var_f0 = 3.0f;
                if ((*((s32 *) (((u8 *) arg0) + 0x60))) & 2) {
                    var_f0 = 0.25f;
                }
                *((f32 *) (((u8 *) arg0) + 0x68)) = (f32) (temp_f1 - var_f0);
                func_0012A5B0(arg0, (*((s32 *) (((u8 *) arg0) + 0xA8))) + 0x8000, 3, *((f32 *) (((u8 *) arg0) + 0x68)));
            }
                var_a0_2 = 0;
                var_v1_2 = (&D_00161B18) + 0x3C;
                loop_43:
            if ((((*((s32 *) (((u8 *) var_v1_2) + 0xC))) != 2) || ((*((s32 *) (((u8 *) var_v1_2) + 0x14))) != 0)) || ((var_v0 = var_a0_2 < 4, !((*((f32 *) (((u8 *) var_v1_2) + 0))) > 0.0f)))) {
                var_a0_2 += 1;
                var_v0 = var_a0_2 < 4;
                var_v1_2 += 0x254;
                if (var_v0 != 0) {
                    goto loop_43;
                }
            }
                if (var_v0 == 0) {
                if (D_00165648 == (*((s32 *) (((u8 *) arg0) + 0)))) {
                    D_00161888 = 0;
                    D_0016188C = 0;
                }
                *((s32 *) (((u8 *) arg0) + 0x4C)) = 0;
                if ((*((u8 *) (((u8 *) (gItems + (*((s32 *) (((u8 *) (((*((s32 *) (((u8 *) arg0) + 0x170))) * 0x50) + gItems)) + 0x44))))) + 0x1A))) != 0x78) {
                    *((u32 *) (((u8 *) arg0) + 0x54)) = (u32) ((*((u32 *) (((u8 *) arg0) + 0x54))) + 1);
                    goto block_69;
                }
                *((s32 *) (((u8 *) arg0) + 0x170)) = 0;
                func_0014A520(arg0, arg0 + 0x124, *((s32 *) (((u8 *) (*((void **) (((u8 *) arg0) + 0x120)))) + 0x10)));
                func_0011F6F0(2, *((s32 *) (((u8 *) arg0) + 0)), UnitPartPosition(*((s32 *) (((u8 *) arg0) + 0)), 1), 0);
                *((u32 *) (((u8 *) arg0) + 0x54)) = 0U;
                *((s32 *) (((u8 *) arg0) + 0x50)) = (s32) ((*((s32 *) (((u8 *) arg0) + 0x50))) + 1);
            } else {
                goto block_70;
            }
                break;
        }
        default:
            break;
            break;
        case 1:
            if ((*((u32 *) (((u8 *) arg0) + 0x54))) == 0) {
            if ((*((s32 *) (((u8 *) arg0) + 0x4C))) >= 0x11) {
                if (D_00165648 == (*((s32 *) (((u8 *) arg0) + 0)))) {
                    SoundSetVolume(0x7E, 0xFF, 0xE6);
                    func_0011A400(*((s32 *) (((u8 *) arg0) + 0)));
                    CameraStart(1, 0x80, 0, 0);
                }
                func_0011C588(arg0, 0x10080);
            }
        }
            break;
        case 2:
            if ((*((u32 *) (((u8 *) arg0) + 0x54))) == 0) {
            temp_v0_3 = *((void **) (((u8 *) temp_s2) + 0x5C));
            temp_v1_3 = *((s32 *) (((u8 *) temp_s2) + 0x94));
            temp_a0 = *((s32 *) (((u8 *) temp_v0_3) + 4));
            *((s32 *) (((u8 *) arg0) + 0x30)) = temp_v1_3;
            *((f32 *) (((u8 *) arg0) + 0x38)) = 0.0f;
            *((void **) (((u8 *) arg0) + 0x28)) = temp_v0_3;
            *((s32 *) (((u8 *) arg0) + 0x34)) = temp_v1_3;
            *((f32 *) (((u8 *) arg0) + 0x40)) = 0.0f;
            if (temp_a0 >= 0) {
                var_f1 = (f32) temp_a0;
            } else {
                var_f1 = 2.0f * ((f32) ((temp_a0 & 1) | (((u32) temp_a0) >> 1)));
            }
            *((s32 *) (((u8 *) arg0) + 0x34)) = 0;
            temp_f0 = var_f1 - 1.0f;
            *((f32 *) (((u8 *) arg0) + 0x40)) = temp_f0;
            *((f32 *) (((u8 *) arg0) + 0x44)) = temp_f0;
            func_0010C908(arg0, func_0010C130(arg0, 2, 0));
            *((s32 *) (((u8 *) arg0) + 0x3C)) = 0;
            func_0011BA80(arg0, *((((*((s32 *) (((u8 *) temp_s2) + 0))) - 1) * 8) + (&D_0016B920)), 0);
            func_0011BA80(arg0, *((s32 *) (((u8 *) ((&D_0016B920) + (((*((s32 *) (((u8 *) temp_s2) + 0))) - 1) * 8))) + 4)), 1);
            block_97:
            *((u32 *) (((u8 *) arg0) + 0x54)) = (u32) ((*((u32 *) (((u8 *) arg0) + 0x54))) + 1);
        }
            break;
        case 3:
            if ((*D_001656F4) == (*((s32 *) (((u8 *) arg0) + 0)))) {
            temp_a1 = *((u32 *) (((u8 *) arg0) + 0x54));
            switch (temp_a1) {
                case 0:
                    MusicPlayStream(0x298, temp_a1);
                    CameraStart(0, 0, arg0, &func_00151E40);
                    VoicePlayStream((*((s32 *) (((u8 *) temp_s2) + 0))) + 0x690);
                    PanelSetValue(4, 0x12, 1);
                    func_001332E0(0);
                    *((s32 *) (((u8 *) arg0) + 0x4C)) = 0;
                    *((u32 *) (((u8 *) arg0) + 0x54)) = (u32) ((*((u32 *) (((u8 *) arg0) + 0x54))) + 1);
                case 1:
                    (*((s32 (**)()) 0x10222C))(0x7D, sp);
                    if (((u32) ((*((s32 *) (sp + 0x0))) - 1)) < 2U) {
                    goto block_97;
                }
                    break;
                case 2:
                    *((s32 *) (((u8 *) arg0) + 0x4C)) = 0;
                    *((u32 *) (((u8 *) arg0) + 0x54)) = (u32) (temp_a1 + 1);
                case 3:
                    temp_a0_2 = *((s32 *) (((u8 *) arg0) + 0x4C));
                    var_v0_2 = temp_a0_2 < 0x5B;
                    if (temp_a0_2 == 0x3C) {
                    VoicePlayStored(temp_a0_2, temp_a1);
                    var_v0_2 = (*((s32 *) (((u8 *) arg0) + 0x4C))) < 0x5B;
                }
                    if (var_v0_2 == 0) {
                    if ((D_00161818 & 6) || ((*((s32 *) (((u8 *) arg0) + 0x4C))) >= 0x3E9)) {
                        goto block_97;
                    }
                }
                    break;
                case 4:
                    SoundSetVolume(0x7E, 0, 0xF0);
                    func_00117848(1, 0, 0xFF000000, 0xB4);
                    *((s32 *) (((u8 *) arg0) + 0x4C)) = 0;
                    *((u32 *) (((u8 *) arg0) + 0x54)) = (u32) ((*((u32 *) (((u8 *) arg0) + 0x54))) + 1);
                case 5:
                    temp_a0_3 = *((s32 *) (((u8 *) arg0) + 0x4C));
                    var_v0_3 = temp_a0_3 < 0xBF;
                    if (temp_a0_3 == 0x96) {
                    SoundSetVolume(0x7D, 0, 0xC8);
                    var_v0_3 = (*((s32 *) (((u8 *) arg0) + 0x4C))) < 0xBF;
                }
                    if (var_v0_3 == 0) {
                    (*((s32 (**)()) 0x102240))(0x7E);
                    (*((s32 (**)()) 0x102240))(0x7D);
                    if (D_00161800 == 1) {
                        *((s32 *) (((u8 *) D_00161804) + 0x1E0)) = 1;
                    }
                    D_00161884 = 1;
                }
                    break;
            }
        }
            break;
    }
}
