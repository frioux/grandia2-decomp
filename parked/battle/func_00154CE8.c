/* Parked: score 20836. m2c draft made to compile (levers only), not yet worked on by hand. */
#include "common.h"

extern u8 jtbl_0016BE40[];
extern s32 BattleFree();
extern s32 EffectLoad();
extern s32 KeyListFind();
extern s32 MessageShow();
extern s32 SoundSetVolume();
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
extern s32 func_001555C8();
extern s32 func_0015E058();
extern s32 D_00161B00[];
extern s32 D_00161B18;
extern s32 D_00164ACC;
extern s32 D_00164AD8;
extern s32 D_00164F50;
extern s32 D_00166168;
extern s64 D_0016BE58;
extern u8 *gItems;

void func_00154CE8(void *arg0) {
    f32 temp_a3;
    f32 temp_a3_2;
    f32 temp_f0;
    f32 temp_f0_2;
    f32 var_f1;
    f32 var_f1_2;
    f32 var_f1_3;
    f32 var_f1_4;
    f32 var_f1_5;
    s16 temp_a0_2;
    s32 temp_a0;
    s32 temp_a0_3;
    s32 temp_a0_4;
    s32 temp_a0_6;
    s32 temp_a0_8;
    s32 temp_a1;
    s32 temp_a1_3;
    s32 temp_a2_2;
    s32 temp_t0;
    s32 temp_t0_2;
    s32 temp_v0_3;
    s32 temp_v1_6;
    s32 var_a2;
    s32 var_a3;
    s32 var_v0;
    s64 temp_a2;
    s64 temp_a2_3;
    u32 var_a1;
    u8 *temp_a0_7;
    u8 *temp_v1_4;
    u8 *temp_a0_5;
    u8 *temp_a1_2;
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
    u8 *temp_v1;
    u8 *temp_v1_2;
    u8 *temp_v1_3;
    u8 *temp_v1_5;
    u8 *temp_v1_7;
    u8 *temp_v1_8;
    u8 *temp_v1_9;
    u8 *var_s0;
    var_s0 = *((void **) (((u8 *) arg0) + 0x118));
    var_a3 = *((s32 *) (((u8 *) arg0) + 0x58));
    var_a1 = *((u32 *) (((u8 *) arg0) + 0x50));
    temp_s2 = *((void **) (((u8 *) arg0) + 0x120));
    temp_s3 = (var_a3 * 0x254) + (&D_00161B18);
    switch (var_a1) {
        case 0:
            if (D_00164ACC > 0) {
            var_a2 = *((s32 *) (((u8 *) arg0) + 0x54));
            temp_t0 = var_a2;
            if (var_a2 == 0) {
                var_a1 = (u32) (&gItems);
                var_a3 = *((s32 *) (((u8 *) arg0) + 0x1E4));
                temp_a0 = *((u32 *) (&gItems));
                var_a2 = var_a3 < 0xA;
                temp_v1 = temp_a0 + (*((s32 *) (((u8 *) (((*((s32 *) (((u8 *) arg0) + 0x78))) * 0x50) + temp_a0)) + 0x48)));
                if (var_a2 == 0) {
                    *((f32 *) (((u8 *) arg0) + 0xC8)) = 0.0f;
                    *((f32 *) (((u8 *) arg0) + 0xD4)) = 1.0f;
                } else
                    if (var_a3 >= 5) {
                    *((f32 *) (((u8 *) arg0) + 0xCC)) = (f32) (1.0f / ((f32) (*((s16 *) (((u8 *) temp_v1) + 8)))));
                } else {
                    temp_a0_2 = *((s16 *) (((u8 *) temp_v1) + 8));
                    *((f32 *) (((u8 *) arg0) + 0xCC)) = (f32) (1.0f / ((((f32) ((*((s16 *) (((u8 *) temp_v1) + 6))) - temp_a0_2)) * (((f32) (5 - var_a3)) * 0.2f)) + ((f32) temp_a0_2)));
                }
                temp_v0 = *((void **) (((u8 *) temp_s2) + 0x40));
                temp_v1_2 = *((void **) (((u8 *) temp_s2) + 0x78));
                temp_a0_3 = *((s32 *) (((u8 *) temp_v0) + 4));
                *((void **) (((u8 *) arg0) + 0x30)) = temp_v1_2;
                *((f32 *) (((u8 *) arg0) + 0x38)) = 0.0f;
                *((void **) (((u8 *) arg0) + 0x28)) = temp_v0;
                *((void **) (((u8 *) arg0) + 0x34)) = temp_v1_2;
                *((f32 *) (((u8 *) arg0) + 0x40)) = 0.0f;
                if (temp_a0_3 >= 0) {
                    var_f1 = (f32) temp_a0_3;
                } else {
                    var_f1 = 2.0f * ((f32) ((temp_a0_3 & 1) | (((u32) temp_a0_3) >> 1)));
                }
                *((s32 *) (((u8 *) arg0) + 0x54)) = (s32) (temp_t0 + 1);
                goto block_23;
            }
            if (((*((f32 *) (((u8 *) arg0) + 0x38))) == (*((f32 *) (((u8 *) arg0) + 0x40)))) && ((*((void **) (((u8 *) arg0) + 0x28))) == (*((void **) (((u8 *) temp_s2) + 0x40))))) {
                temp_v0_2 = *((void **) (((u8 *) temp_s2) + 0x44));
                temp_v1_3 = *((void **) (((u8 *) temp_s2) + 0x7C));
                temp_a0_4 = *((s32 *) (((u8 *) temp_v0_2) + 4));
                *((void **) (((u8 *) arg0) + 0x30)) = temp_v1_3;
                *((f32 *) (((u8 *) arg0) + 0x38)) = 0.0f;
                *((void **) (((u8 *) arg0) + 0x28)) = temp_v0_2;
                *((void **) (((u8 *) arg0) + 0x34)) = temp_v1_3;
                *((f32 *) (((u8 *) arg0) + 0x40)) = 0.0f;
                if (temp_a0_4 >= 0) {
                    var_f1 = (f32) temp_a0_4;
                } else {
                    var_f1 = 2.0f * ((f32) ((temp_a0_4 & 1) | (((u32) temp_a0_4) >> 1)));
                }
                block_23:
                *((f32 *) (((u8 *) arg0) + 0x44)) = (f32) (var_f1 - 1.0f);
            }
            func_0010C1B0(arg0, (s32 *) var_a1, var_a2, var_a3);
            if ((*((f32 *) (((u8 *) arg0) + 0xC8))) <= 0.0f) {
                temp_a1 = *((s32 *) (((u8 *) arg0) + 0x78));
                *((f32 *) (((u8 *) arg0) + 0xCC)) = 0.0f;
                *((f32 *) (((u8 *) arg0) + 0xC8)) = 0.0f;
                temp_a0_5 = gItems + (*((s32 *) (((u8 *) ((temp_a1 * 0x50) + gItems)) + 0x48)));
                if ((((*((s8 *) (((u8 *) temp_a0_5) + 0x16))) & 0x80) && ((*((s8 *) (((u8 *) temp_a0_5) + 1))) == 1)) && (!((*((s32 *) (((u8 *) temp_s3) + 0x1C0))) & 0x80))) {
                    temp_v1_4 = temp_a1 + ((&D_00164F50) + 0x24);
                    *temp_v1_4 += 1;
                    *((f32 *) (((u8 *) arg0) + 0x38)) = 0.0f;
                    temp_a1_2 = *((void **) (((u8 *) temp_s2) + 0x38));
                    temp_v1_5 = *((void **) (((u8 *) temp_s2) + 0x70));
                    *((void **) (((u8 *) arg0) + 0x28)) = temp_a1_2;
                    *(((*((s32 *) (((u8 *) arg0) + 0))) * 4) + (&D_00164AD8)) = 0;
                    *((void **) (((u8 *) arg0) + 0x30)) = temp_v1_5;
                    temp_v0_3 = *((s32 *) (((u8 *) temp_a1_2) + 4));
                    *((void **) (((u8 *) arg0) + 0x34)) = temp_v1_5;
                    *((f32 *) (((u8 *) arg0) + 0x40)) = 0.0f;
                    if (temp_v0_3 >= 0) {
                        var_f1_2 = (f32) temp_v0_3;
                    } else {
                        var_f1_2 = 2.0f * ((f32) ((temp_v0_3 & 1) | (((u32) temp_v0_3) >> 1)));
                    }
                    *((s32 *) (((u8 *) arg0) + 0xC0)) = 1;
                    *((f32 *) (((u8 *) arg0) + 0x44)) = (f32) (var_f1_2 - 1.0f);
                    *((f32 *) (((u8 *) arg0) + 0xC8)) = (f32) ((((f32) (*((s16 *) (((u8 *) (((*((s32 *) (((u8 *) temp_s2) + 0))) * 0x50) + D_00161B00[0])) + (-0x34))))) * 0.0001f) - (*(((*((s32 *) (((u8 *) arg0) + 0))) * 4) + (&D_00166168))));
                    temp_a2 = *((s64 *) (((u8 *) arg0) + 0x80));
                    temp_a3 = *((f32 *) (((u8 *) arg0) + 0x88));
                    *((s64 *) (((u8 *) arg0) + 0x8C)) = temp_a2;
                    *((f32 *) (((u8 *) arg0) + 0x94)) = temp_a3;
                    func_0011A2C8(arg0, 0x80, temp_a2, temp_a3);
                    return;
                }
                func_0011A370(arg0, temp_a1);
                MessageShow(gItems + ((*((s32 *) (((u8 *) arg0) + 0x78))) * 0x50), 0x12, 0xB4);
                SoundSetVolume(0x7E, 0xE0, 0xF5);
                block_46:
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
            func_0011A2C8(arg0, 0x83, (s64) var_a3);
            return;
        }
            break;
        case 1:
            temp_v1_6 = *((s32 *) (((u8 *) arg0) + 0x54));
            switch (temp_v1_6) {
            case 0:
                *((s32 *) (((u8 *) arg0) + 0x4C)) = 0;
                temp_v0_4 = func_0010F410(0xC, var_a1, var_a3);
                var_s0 = temp_v0_4;
                *((s32 *) (((u8 *) var_s0) + 8)) = 1;
                *((void **) (((u8 *) arg0) + 0x118)) = temp_v0_4;
                *((s32 *) (((u8 *) arg0) + 0x54)) = (s32) ((*((s32 *) (((u8 *) arg0) + 0x54))) + 1);
            case 1:
                func_0010C1B0(arg0);
                func_001555C8(arg0);
                if (((*((f32 *) (((u8 *) arg0) + 0x38))) == (*((f32 *) (((u8 *) arg0) + 0x40)))) && ((*((void **) (((u8 *) arg0) + 0x28))) == (*((void **) (((u8 *) temp_s2) + 0x40))))) {
                temp_v0_5 = *((void **) (((u8 *) temp_s2) + 0x44));
                temp_v1_7 = *((void **) (((u8 *) temp_s2) + 0x7C));
                temp_a0_6 = *((s32 *) (((u8 *) temp_v0_5) + 4));
                *((void **) (((u8 *) arg0) + 0x30)) = temp_v1_7;
                *((f32 *) (((u8 *) arg0) + 0x38)) = 0.0f;
                *((void **) (((u8 *) arg0) + 0x28)) = temp_v0_5;
                *((void **) (((u8 *) arg0) + 0x34)) = temp_v1_7;
                *((f32 *) (((u8 *) arg0) + 0x40)) = 0.0f;
                if (temp_a0_6 >= 0) {
                    var_f1_3 = (f32) temp_a0_6;
                } else {
                    var_f1_3 = 2.0f * ((f32) ((temp_a0_6 & 1) | (((u32) temp_a0_6) >> 1)));
                }
                *((f32 *) (((u8 *) arg0) + 0x44)) = (f32) (var_f1_3 - 1.0f);
            }
                if ((*((s32 *) (((u8 *) var_s0) + 8))) == 0) {
                if ((*((void **) (((u8 *) arg0) + 0x28))) == (*((void **) (((u8 *) temp_s2) + 0x44)))) {
                    goto block_46;
                }
            }
                break;
        }
            break;
        case 2:
            if ((*((s32 *) (((u8 *) arg0) + 0x54))) == 0) {
            temp_s0 = *((void **) (((u8 *) arg0) + 0x30));
            *((void **) (((u8 *) arg0) + 0x30)) = (void *) (*((void **) (((u8 *) var_s0) + 4)));
            temp_f0 = func_0010C130(arg0, 3, 0, var_a3);
            *((void **) (((u8 *) arg0) + 0x30)) = temp_s0;
            EffectLoad(*((s8 *) (((u8 *) (gItems + (*((s32 *) (((u8 *) (((*((s32 *) (((u8 *) arg0) + 0x78))) * 0x50) + gItems)) + 0x48))))) + 0xA)), arg0, temp_f0);
            *((s32 *) (((u8 *) arg0) + 0x54)) = (s32) ((*((s32 *) (((u8 *) arg0) + 0x54))) + 1);
        }
            func_0010C1B0(arg0);
            break;
        case 3:
            temp_a2_2 = *((s32 *) (((u8 *) arg0) + 0x54));
            switch (temp_a2_2) {
            case 0:
                if (var_a3 != (*((s32 *) (((u8 *) arg0) + 0)))) {
                *((s32 *) (((u8 *) arg0) + 0xA8)) = __fixdfsi(__divdf3(__muldf3(__extendsfdf2((*((f32 (**)()) 0x10190C))(*((s32 *) ((var_a1 * 4) + jtbl_0016BE40)), var_a1, temp_a2_2, var_a3, (*((f32 *) (((u8 *) temp_s3) + 0x80))) - ((f32) (*((s64 *) (((u8 *) arg0) + 0x80)))), (*((f32 *) (((u8 *) temp_s3) + 0x88))) - (*((f32 *) (((u8 *) arg0) + 0x88))))), 0x81E0 << 0x2F), D_0016BE58));
            }
                temp_v0_6 = *((void **) (((u8 *) var_s0) + 0));
                temp_v1_8 = *((void **) (((u8 *) var_s0) + 4));
                temp_a1_3 = *((s32 *) (((u8 *) temp_v0_6) + 4));
                *((void **) (((u8 *) arg0) + 0x30)) = temp_v1_8;
                *((f32 *) (((u8 *) arg0) + 0x38)) = 0.0f;
                *((void **) (((u8 *) arg0) + 0x28)) = temp_v0_6;
                *((s32 *) (((u8 *) arg0) + 0x2C)) = 0;
                *((void **) (((u8 *) arg0) + 0x34)) = temp_v1_8;
                *((f32 *) (((u8 *) arg0) + 0x40)) = 0.0f;
                if (temp_a1_3 >= 0) {
                var_f1_4 = (f32) temp_a1_3;
            } else {
                var_f1_4 = 2.0f * ((f32) ((temp_a1_3 & 1) | (((u32) temp_a1_3) >> 1)));
            }
                *((s32 *) (((u8 *) arg0) + 0x54)) = (s32) ((*((s32 *) (((u8 *) arg0) + 0x54))) + 1);
                temp_f0_2 = var_f1_4 - 1.0f;
                *((void **) (((u8 *) arg0) + 0x34)) = 0;
                *((f32 *) (((u8 *) arg0) + 0x40)) = temp_f0_2;
                *((f32 *) (((u8 *) arg0) + 0x44)) = temp_f0_2;
            case 1:
                if (KeyListFind(arg0, 3, 0) != 0) {
                func_0015E058();
                *((s32 *) (((u8 *) arg0) + 0x54)) = (s32) ((*((s32 *) (((u8 *) arg0) + 0x54))) + 1);
            }
                break;
        }
            break;
        case 5:
            BattleFree(*((void **) (((u8 *) var_s0) + 0)), var_a1, var_a3);
            BattleFree(*((void **) (((u8 *) var_s0) + 4)));
            BattleFree(*((void **) (((u8 *) arg0) + 0x118)));
            temp_t0_2 = *((s32 *) (((u8 *) arg0) + 0));
            if ((*((temp_t0_2 * 4) + (&D_00164AD8))) > 0) {
            temp_s0_2 = gItems + (*((s32 *) (((u8 *) (((*((s32 *) (((u8 *) arg0) + 0x78))) * 0x50) + gItems)) + 0x48)));
            var_v0 = temp_t0_2 * 4;
            if ((*((s8 *) (((u8 *) temp_s0_2) + 0x1C))) < 0x64) {
                if ((((f32) (*((s8 *) (((u8 *) temp_s0_2) + 0x1C)))) * 0.01f) <= (((f32) (*((s32 (**)()) 0x101970))(&gItems, gItems)) * 0.000030517578f)) {
                    temp_a0_7 = (*((s32 *) (((u8 *) arg0) + 0x78))) + ((&D_00164F50) + 0x24);
                    *temp_a0_7 += 1;
                }
                var_v0 = (*((s32 *) (((u8 *) arg0) + 0))) * 4;
            }
            *(var_v0 + (&D_00164AD8)) = 0;
        }
            temp_v0_7 = *((void **) (((u8 *) temp_s2) + 0x38));
            temp_v1_9 = *((void **) (((u8 *) temp_s2) + 0x70));
            temp_a0_8 = *((s32 *) (((u8 *) temp_v0_7) + 4));
            *((void **) (((u8 *) arg0) + 0x30)) = temp_v1_9;
            *((f32 *) (((u8 *) arg0) + 0x38)) = 0.0f;
            *((void **) (((u8 *) arg0) + 0x28)) = temp_v0_7;
            *((void **) (((u8 *) arg0) + 0x34)) = temp_v1_9;
            *((f32 *) (((u8 *) arg0) + 0x40)) = 0.0f;
            if (temp_a0_8 >= 0) {
            var_f1_5 = (f32) temp_a0_8;
        } else {
            var_f1_5 = 2.0f * ((f32) ((temp_a0_8 & 1) | (((u32) temp_a0_8) >> 1)));
        }
            *((s32 *) (((u8 *) arg0) + 0xC0)) = 1;
            *((f32 *) (((u8 *) arg0) + 0x44)) = (f32) (var_f1_5 - 1.0f);
            *((f32 *) (((u8 *) arg0) + 0xC8)) = (f32) ((((f32) (*((s16 *) (((u8 *) (((*((s32 *) (((u8 *) temp_s2) + 0))) * 0x50) + D_00161B00[0])) + (-0x34))))) * 0.0001f) - (*(((*((s32 *) (((u8 *) arg0) + 0))) * 4) + (&D_00166168))));
            temp_a2_3 = *((s64 *) (((u8 *) arg0) + 0x80));
            temp_a3_2 = *((f32 *) (((u8 *) arg0) + 0x88));
            *((s64 *) (((u8 *) arg0) + 0x8C)) = temp_a2_3;
            *((f32 *) (((u8 *) arg0) + 0x94)) = temp_a3_2;
            func_0011A2C8(arg0, 0x80, temp_a2_3, temp_a3_2);
            func_0011A400(*((s32 *) (((u8 *) arg0) + 0)));
            SoundSetVolume(0x7E, 0xFF, 0xF5);
            break;
    }
}
