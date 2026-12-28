/* Parked: score 20459. m2c draft made to compile, not worked on by hand. Do not trust its logic, one call is replaced by a constant. */
#include "common.h"

extern u8 jtbl_0016BE60[];
extern s32 BattleFree();
extern f32 D_00166058();
extern s32 EffectLoad();
extern s32 KeyListFind();
extern s32 MessageShow();
extern s32 SoundSetVolume();
extern s32 VoicePlayStored();
extern s32 __divdf3();
extern s32 __extendsfdf2();
extern s32 __fixdfsi();
extern s32 __muldf3();
extern f32 func_0010C130();
extern s32 func_0010C1B0();
extern s32 *func_0010F410();
extern s32 func_0011A2C8();
extern s32 func_0011A370();
extern s32 func_0011A400();
extern s32 func_00156010();
extern s32 func_0015E058();
extern s32 func_0015E388();
extern s32 D_00161B18;
extern s32 D_00164ACC;
extern s32 D_00166148;
extern s64 D_0016BE80;
extern u8 *gPartyMoves;

void func_00155660(void *arg0) {
    f32 (*temp_a0_4)(s32 *, s32, f32);
    f32 temp_f0;
    f32 temp_f0_2;
    f32 var_f1;
    f32 var_f1_2;
    f32 var_f1_3;
    f32 var_f1_4;
    f32 var_f1_5;
    f32 var_f1_6;
    f32 var_f5;
    s16 temp_a0_2;
    s32 temp_a0;
    s32 temp_a0_3;
    s32 temp_a0_5;
    s32 temp_a0_6;
    s32 temp_a0_7;
    s32 temp_a1_2;
    s32 temp_a2;
    s32 temp_a2_2;
    s32 temp_v0_3;
    s32 temp_v1_2;
    s32 temp_v1_4;
    s32 temp_v1_6;
    s32 temp_v1_8;
    s32 var_v1;
    u32 temp_a1;
    u8 *temp_a3;
    u8 *temp_s0;
    u8 *temp_s0_2;
    u8 *temp_s2;
    u8 *temp_s3;
    u8 *temp_v0;
    u8 *temp_v0_2;
    u8 *temp_v0_4;
    u8 *temp_v0_5;
    u8 *temp_v0_6;
    u8 *temp_v0_7;
    u8 *temp_v0_8;
    u8 *temp_v1;
    u8 *temp_v1_10;
    u8 *temp_v1_3;
    u8 *temp_v1_5;
    u8 *temp_v1_7;
    u8 *temp_v1_9;
    u8 *var_s0;
    var_s0 = *((void **) (((u8 *) arg0) + 0x118));
    temp_a2 = *((s32 *) (((u8 *) arg0) + 0x58));
    temp_a1 = *((u32 *) (((u8 *) arg0) + 0x50));
    temp_s2 = *((void **) (((u8 *) arg0) + 0x120));
    temp_s3 = (temp_a2 * 0x254) + (&D_00161B18);
    switch (temp_a1) {
        case 0:
            if (D_00164ACC > 0) {
            if ((*((s32 *) (((u8 *) arg0) + 0x54))) == 0) {
                temp_a2_2 = *((s32 *) (((u8 *) arg0) + 0x78));
                temp_a3 = gPartyMoves + (temp_a2_2 * 0x6C);
                if (temp_a2_2 < 5) {
                    var_v1 = *((s32 *) (((u8 *) arg0) + 0x1C4));
                } else
                    if (temp_a2_2 < 0xA) {
                    var_v1 = *((s32 *) (((u8 *) arg0) + 0x1C8));
                } else
                    if (temp_a2_2 < 0x10) {
                    var_v1 = *((s32 *) (((u8 *) arg0) + 0x1D8));
                } else
                    if (temp_a2_2 < 0x15) {
                    var_v1 = *((s32 *) (((u8 *) arg0) + 0x1CC));
                } else
                    if (temp_a2_2 < 0x19) {
                    var_v1 = *((s32 *) (((u8 *) arg0) + 0x1DC));
                } else
                    if (temp_a2_2 < 0x1E) {
                    var_v1 = *((s32 *) (((u8 *) arg0) + 0x1D0));
                } else
                    if (temp_a2_2 >= 0x24) {
                    var_v1 = *((s32 *) (((u8 *) arg0) + 0x1D4));
                } else {
                    var_v1 = *((s32 *) (((u8 *) arg0) + 0x1E0));
                }
                var_f5 = ((f32) (5 - var_v1)) * 0.08f;
                temp_v1_2 = *((s32 *) (((u8 *) arg0) + 0x7C));
                if ((var_f5 < (-0.39f)) && (temp_v1_2 >= 5)) {
                    *((f32 *) (((u8 *) arg0) + 0xC8)) = 0.0f;
                    *((f32 *) (((u8 *) arg0) + 0xD4)) = 1.0f;
                } else {
                    if (var_f5 < 0.0f) {
                        var_f5 = 0.0f;
                    }
                    temp_a0_2 = *((s16 *) (((u8 *) temp_a3) + 0x20));
                    *((f32 *) (((u8 *) arg0) + 0xCC)) = (f32) (1.0f / ((((f32) ((*((s16 *) (((u8 *) temp_a3) + 0x1E))) - temp_a0_2)) * (var_f5 + (((f32) (5 - temp_v1_2)) * 0.15f))) + ((f32) temp_a0_2)));
                }
                temp_v0_2 = *((void **) (((u8 *) temp_s2) + 0x48));
                temp_v1_3 = *((void **) (((u8 *) temp_s2) + 0x80));
                temp_a0_3 = *((s32 *) (((u8 *) temp_v0_2) + 4));
                *((void **) (((u8 *) arg0) + 0x30)) = temp_v1_3;
                *((f32 *) (((u8 *) arg0) + 0x38)) = 0.0f;
                *((void **) (((u8 *) arg0) + 0x28)) = temp_v0_2;
                *((void **) (((u8 *) arg0) + 0x34)) = temp_v1_3;
                *((f32 *) (((u8 *) arg0) + 0x40)) = 0.0f;
                if (temp_a0_3 >= 0) {
                    var_f1_2 = (f32) temp_a0_3;
                } else {
                    var_f1_2 = 2.0f * ((f32) ((temp_a0_3 & 1) | (((u32) temp_a0_3) >> 1)));
                }
                *((f32 *) (((u8 *) arg0) + 0x44)) = (f32) (var_f1_2 - 1.0f);
                func_0015E388(*((s32 *) (((u8 *) arg0) + 0)), 1, temp_a2_2, temp_a3);
                *((s32 *) (((u8 *) arg0) + 0x54)) = (s32) ((*((s32 *) (((u8 *) arg0) + 0x54))) + 1);
            } else {
                if (((*((f32 *) (((u8 *) arg0) + 0x38))) == (*((f32 *) (((u8 *) arg0) + 0x40)))) && ((*((void **) (((u8 *) arg0) + 0x28))) == (*((void **) (((u8 *) temp_s2) + 0x48))))) {
                    temp_v0 = *((void **) (((u8 *) temp_s2) + 0x4C));
                    temp_v1 = *((void **) (((u8 *) temp_s2) + 0x84));
                    temp_a0 = *((s32 *) (((u8 *) temp_v0) + 4));
                    *((void **) (((u8 *) arg0) + 0x30)) = temp_v1;
                    *((f32 *) (((u8 *) arg0) + 0x38)) = 0.0f;
                    *((void **) (((u8 *) arg0) + 0x28)) = temp_v0;
                    *((void **) (((u8 *) arg0) + 0x34)) = temp_v1;
                    *((f32 *) (((u8 *) arg0) + 0x40)) = 0.0f;
                    if (temp_a0 >= 0) {
                        var_f1 = (f32) temp_a0;
                    } else {
                        var_f1 = 2.0f * ((f32) ((temp_a0 & 1) | (((u32) temp_a0) >> 1)));
                    }
                    *((f32 *) (((u8 *) arg0) + 0x44)) = (f32) (var_f1 - 1.0f);
                }
            }
            if ((*((f32 *) (((u8 *) arg0) + 0xC8))) <= 0.0f) {
                *((f32 *) (((u8 *) arg0) + 0xC8)) = 0.0f;
                *((f32 *) (((u8 *) arg0) + 0xCC)) = 0.0f;
                temp_s0 = gPartyMoves + ((*((s32 *) (((u8 *) arg0) + 0x78))) * 0x6C);
                if ((((*((s32 *) (((u8 *) arg0) + 0x13C))) < ((s32) (*((f32 (**)()) 0x10193C))(D_00166058, gPartyMoves, (((f32) (*((s16 *) (((u8 *) temp_s0) + 0x14)))) * (*((f32 *) (((*((s32 *) (((u8 *) arg0) + 0))) * 4) + ((s32) (&D_00166058)))))) + 0.001f))) || ((*((s32 *) (((u8 *) arg0) + 0x1C0))) & 0x20)) || ((((*((u8 *) (((u8 *) temp_s0) + 0x30))) & 0x80) && ((*((s8 *) (((u8 *) temp_s0) + 0x17))) == 1)) && (!((*((s32 *) (((u8 *) temp_s3) + 0x1C0))) & 0x80)))) {
                    *((s32 *) (((u8 *) arg0) + 0xC0)) = 1;
                    *((f32 *) (((u8 *) arg0) + 0xC8)) = (f32) ((((f32) (*((s16 *) (((u8 *) temp_s0) + 0x22)))) * 0.0001f) - (*(((*((s32 *) (((u8 *) arg0) + 0))) * 4) + (&D_00166148))));
                    *((s64 *) (((u8 *) arg0) + 0x8C)) = (s64) (*((s64 *) (((u8 *) arg0) + 0x80)));
                    *((f32 *) (((u8 *) arg0) + 0x94)) = (f32) (*((f32 *) (((u8 *) arg0) + 0x88)));
                    func_0011A2C8(arg0, 0x80);
                    return;
                }
                func_0011A370(arg0);
                MessageShow((gPartyMoves + ((*((s32 *) (((u8 *) arg0) + 0x78))) * 0x6C)) + 2, 0x12, 0xB4);
                SoundSetVolume(0x7E, 0xE0, 0xF5);
                func_0015E388(*((s32 *) (((u8 *) arg0) + 0)), 2);
                temp_a0_4 = *((s32 *) 0x10193C);
                temp_v0_3 = (*((s32 *) (((u8 *) arg0) + 0x13C))) - ((s32) 0);
                *((s32 *) (((u8 *) arg0) + 0x13C)) = temp_v0_3;
                if (temp_v0_3 < 0) {
                    *((s32 *) (((u8 *) arg0) + 0x13C)) = 0;
                } else {
                    temp_v1_4 = *((s32 *) (((u8 *) arg0) + 0x138));
                    if (temp_v1_4 < temp_v0_3) {
                        *((s32 *) (((u8 *) arg0) + 0x13C)) = temp_v1_4;
                    }
                }
                block_74:
                *((s32 *) (((u8 *) arg0) + 0x54)) = 0;
                *((u32 *) (((u8 *) arg0) + 0x50)) = (u32) ((*((u32 *) (((u8 *) arg0) + 0x50))) + 1);
            } else {
                default:
                    break;
                return;
            }
        } else {
            *((s64 *) (((u8 *) arg0) + 0x8C)) = (s64) (*((s64 *) (((u8 *) arg0) + 0x80)));
            *((f32 *) (((u8 *) arg0) + 0x94)) = (f32) (*((f32 *) (((u8 *) arg0) + 0x88)));
            func_0011A2C8(arg0, 0x83, temp_a2);
            return;
        }
            break;
        case 1:
            func_0010C1B0(arg0, temp_a1, temp_a2);
            if ((*((f32 *) (((u8 *) arg0) + 0x38))) == (*((f32 *) (((u8 *) arg0) + 0x40)))) {
            if ((*((void **) (((u8 *) arg0) + 0x28))) == (*((void **) (((u8 *) temp_s2) + 0x48)))) {
                temp_v0_4 = *((void **) (((u8 *) temp_s2) + 0x4C));
                temp_v1_5 = *((void **) (((u8 *) temp_s2) + 0x84));
                temp_a0_5 = *((s32 *) (((u8 *) temp_v0_4) + 4));
                *((void **) (((u8 *) arg0) + 0x30)) = temp_v1_5;
                *((f32 *) (((u8 *) arg0) + 0x38)) = 0.0f;
                *((void **) (((u8 *) arg0) + 0x28)) = temp_v0_4;
                *((void **) (((u8 *) arg0) + 0x34)) = temp_v1_5;
                *((f32 *) (((u8 *) arg0) + 0x40)) = 0.0f;
                if (temp_a0_5 >= 0) {
                    var_f1_3 = (f32) temp_a0_5;
                } else {
                    var_f1_3 = 2.0f * ((f32) ((temp_a0_5 & 1) | (((u32) temp_a0_5) >> 1)));
                }
                *((f32 *) (((u8 *) arg0) + 0x44)) = (f32) (var_f1_3 - 1.0f);
            }
        }
            break;
        case 2:
            temp_v1_6 = *((s32 *) (((u8 *) arg0) + 0x54));
            switch (temp_v1_6) {
            case 0:
                temp_v0_5 = func_0010F410(0xC, temp_a1, temp_a2);
                var_s0 = temp_v0_5;
                *((s32 *) (((u8 *) var_s0) + 8)) = 1;
                *((void **) (((u8 *) arg0) + 0x118)) = temp_v0_5;
                *((s32 *) (((u8 *) arg0) + 0x54)) = (s32) ((*((s32 *) (((u8 *) arg0) + 0x54))) + 1);
            case 1:
                func_0010C1B0(arg0);
                func_00156010(arg0);
                if (((*((f32 *) (((u8 *) arg0) + 0x38))) == (*((f32 *) (((u8 *) arg0) + 0x40)))) && ((*((void **) (((u8 *) arg0) + 0x28))) == (*((void **) (((u8 *) temp_s2) + 0x48))))) {
                temp_v0_6 = *((void **) (((u8 *) temp_s2) + 0x4C));
                temp_v1_7 = *((void **) (((u8 *) temp_s2) + 0x84));
                temp_a0_6 = *((s32 *) (((u8 *) temp_v0_6) + 4));
                *((void **) (((u8 *) arg0) + 0x30)) = temp_v1_7;
                *((f32 *) (((u8 *) arg0) + 0x38)) = 0.0f;
                *((void **) (((u8 *) arg0) + 0x28)) = temp_v0_6;
                *((void **) (((u8 *) arg0) + 0x34)) = temp_v1_7;
                *((f32 *) (((u8 *) arg0) + 0x40)) = 0.0f;
                if (temp_a0_6 >= 0) {
                    var_f1_4 = (f32) temp_a0_6;
                } else {
                    var_f1_4 = 2.0f * ((f32) ((temp_a0_6 & 1) | (((u32) temp_a0_6) >> 1)));
                }
                *((f32 *) (((u8 *) arg0) + 0x44)) = (f32) (var_f1_4 - 1.0f);
            }
                if ((*((s32 *) (((u8 *) var_s0) + 8))) == 0) {
                if ((*((void **) (((u8 *) arg0) + 0x28))) == (*((void **) (((u8 *) temp_s2) + 0x4C)))) {
                    goto block_74;
                }
            }
                break;
        }
            break;
        case 3:
            if ((*((s32 *) (((u8 *) arg0) + 0x54))) == 0) {
            temp_s0_2 = *((void **) (((u8 *) arg0) + 0x30));
            *((void **) (((u8 *) arg0) + 0x30)) = (void *) (*((void **) (((u8 *) var_s0) + 4)));
            temp_f0 = func_0010C130(arg0, 3, 0);
            *((void **) (((u8 *) arg0) + 0x30)) = temp_s0_2;
            EffectLoad(*((s8 *) (((u8 *) (((*((s32 *) (((u8 *) arg0) + 0x78))) * 0x6C) + gPartyMoves)) + 0x24)), arg0, gPartyMoves, temp_f0);
            *((s32 *) (((u8 *) arg0) + 0x54)) = (s32) ((*((s32 *) (((u8 *) arg0) + 0x54))) + 1);
        }
            func_0010C1B0(arg0);
            break;
        case 4:
            temp_v1_8 = *((s32 *) (((u8 *) arg0) + 0x54));
            switch (temp_v1_8) {
            case 0:
                if (temp_a2 != (*((s32 *) (((u8 *) arg0) + 0)))) {
                *((s32 *) (((u8 *) arg0) + 0xA8)) = __fixdfsi(__divdf3(__muldf3(__extendsfdf2((*((f32 (**)()) 0x10190C))(*((s32 *) ((temp_a1 * 4) + jtbl_0016BE60)), temp_a1, temp_a2, (*((f32 *) (((u8 *) temp_s3) + 0x80))) - ((f32) (*((s64 *) (((u8 *) arg0) + 0x80)))), (*((f32 *) (((u8 *) temp_s3) + 0x88))) - (*((f32 *) (((u8 *) arg0) + 0x88))))), 0x81E0 << 0x2F), D_0016BE80));
            }
                VoicePlayStored();
                temp_v0_7 = *((void **) (((u8 *) var_s0) + 0));
                temp_v1_9 = *((void **) (((u8 *) var_s0) + 4));
                temp_a1_2 = *((s32 *) (((u8 *) temp_v0_7) + 4));
                *((void **) (((u8 *) arg0) + 0x30)) = temp_v1_9;
                *((f32 *) (((u8 *) arg0) + 0x38)) = 0.0f;
                *((void **) (((u8 *) arg0) + 0x28)) = temp_v0_7;
                *((s32 *) (((u8 *) arg0) + 0x2C)) = 0;
                *((void **) (((u8 *) arg0) + 0x34)) = temp_v1_9;
                *((f32 *) (((u8 *) arg0) + 0x40)) = 0.0f;
                if (temp_a1_2 >= 0) {
                var_f1_5 = (f32) temp_a1_2;
            } else {
                var_f1_5 = 2.0f * ((f32) ((temp_a1_2 & 1) | (((u32) temp_a1_2) >> 1)));
            }
                temp_f0_2 = var_f1_5 - 1.0f;
                *((void **) (((u8 *) arg0) + 0x34)) = 0;
                *((s32 *) (((u8 *) arg0) + 0x54)) = (s32) ((*((s32 *) (((u8 *) arg0) + 0x54))) + 1);
                *((f32 *) (((u8 *) arg0) + 0x40)) = temp_f0_2;
                *((f32 *) (((u8 *) arg0) + 0x44)) = temp_f0_2;
            case 1:
                if (KeyListFind(arg0, 3, 0) != 0) {
                func_0015E058();
                block_91:
                *((s32 *) (((u8 *) arg0) + 0x54)) = (s32) ((*((s32 *) (((u8 *) arg0) + 0x54))) + 1);
            }
                break;
        }
            break;
        case 5:
            if ((*((s32 *) (((u8 *) arg0) + 0x54))) == 0) {
            func_0015E388(*((s32 *) (((u8 *) arg0) + 0)), 4, temp_a2);
            goto block_91;
        }
            break;
        case 6:
            BattleFree(*((void **) (((u8 *) var_s0) + 0)), temp_a1, temp_a2);
            BattleFree(*((void **) (((u8 *) var_s0) + 4)));
            BattleFree(*((void **) (((u8 *) arg0) + 0x118)));
            temp_v0_8 = *((void **) (((u8 *) temp_s2) + 0x38));
            temp_v1_10 = *((void **) (((u8 *) temp_s2) + 0x70));
            temp_a0_7 = *((s32 *) (((u8 *) temp_v0_8) + 4));
            *((void **) (((u8 *) arg0) + 0x30)) = temp_v1_10;
            *((f32 *) (((u8 *) arg0) + 0x38)) = 0.0f;
            *((void **) (((u8 *) arg0) + 0x28)) = temp_v0_8;
            *((void **) (((u8 *) arg0) + 0x34)) = temp_v1_10;
            *((f32 *) (((u8 *) arg0) + 0x40)) = 0.0f;
            if (temp_a0_7 >= 0) {
            var_f1_6 = (f32) temp_a0_7;
        } else {
            var_f1_6 = 2.0f * ((f32) ((temp_a0_7 & 1) | (((u32) temp_a0_7) >> 1)));
        }
            *((s32 *) (((u8 *) arg0) + 0xC0)) = 1;
            *((f32 *) (((u8 *) arg0) + 0x44)) = (f32) (var_f1_6 - 1.0f);
            *((f32 *) (((u8 *) arg0) + 0xC8)) = (f32) ((((f32) (*((s16 *) (((u8 *) (((*((s32 *) (((u8 *) arg0) + 0x78))) * 0x6C) + gPartyMoves)) + 0x22)))) * 0.0001f) - (*(((*((s32 *) (((u8 *) arg0) + 0))) * 4) + (&D_00166148))));
            *((s64 *) (((u8 *) arg0) + 0x8C)) = (s64) (*((s64 *) (((u8 *) arg0) + 0x80)));
            *((f32 *) (((u8 *) arg0) + 0x94)) = (f32) (*((f32 *) (((u8 *) arg0) + 0x88)));
            func_0011A2C8(arg0, 0x80);
            func_0011A400(*((s32 *) (((u8 *) arg0) + 0)));
            SoundSetVolume(0x7E, 0xFF, 0xF5);
            break;
    }
}
