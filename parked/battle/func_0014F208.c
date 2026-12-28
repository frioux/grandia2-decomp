/* Parked: score 22202. m2c draft made to compile (levers only), not yet worked on by hand. */
#include "common.h"

extern s32 CameraStart();
extern s32 KeyListFind();
extern s32 MusicPlayStream();
extern s32 *UnitPartPosition();
extern s32 VoicePlayStored();
extern s32 __divdf3();
extern s32 __extendsfdf2();
extern s32 __fixdfsi();
extern s32 __muldf3();
extern f32 func_0010C130();
extern s32 func_0010D8F0();
extern s32 *func_0010DB10();
extern s32 **func_0010F410();
extern s32 func_0011BA80();
extern s32 func_0012F5B8();
extern s32 func_00147D30();
extern s32 func_0014FCA0();
extern s32 func_0014FE08();
extern s32 D_00161818;
extern s32 D_00161B18;
extern s32 D_00165678;
extern s32 D_001656E8;
extern s32 D_001661AC[];
extern s64 D_0016BDA0;
extern s64 D_0016BDA8;
extern s32 func_0014FAB8;
extern s32 func_0014FB58;
extern s32 func_0014FC00;
extern s32 func_00150140;

void func_0014F208(void *arg0) {
    u8 sp[32];
    f32 sp0;
    f32 sp4;
    f32 sp8;
    s32 spC;
    s32 sp10;
    s32 sp14;
    s32 *var_s2;
    s32 var_a0;
    f32 temp_f0;
    f32 temp_f0_2;
    f32 temp_f0_3;
    f32 temp_f12;
    f32 temp_f12_2;
    f32 temp_f1;
    f32 temp_f21;
    f32 temp_f3;
    f32 var_f0;
    f32 var_f1;
    f32 var_f1_2;
    f32 var_f1_3;
    s32 temp_a0;
    s32 temp_a0_2;
    s32 temp_a0_3;
    s32 temp_s0;
    s32 temp_v0;
    s32 temp_v1;
    s32 temp_v1_2;
    s32 temp_v1_3;
    s32 temp_v1_4;
    s32 temp_v1_5;
    s32 temp_v1_6;
    s32 temp_v1_7;
    s32 var_condition_bit;
    s32 var_s5;
    void **temp_v0_3;
    void **var_s4;
    void **var_v0;
    u8 *temp_s0_2;
    u8 *temp_s0_3;
    u8 *temp_s6;
    u8 *temp_v0_2;
    u8 *temp_v0_4;
    u8 *temp_v0_5;
    u8 *temp_v0_6;
    u8 *temp_v0_7;
    temp_a0 = *((s32 *) (((u8 *) arg0) + 0x50));
    temp_s6 = *((void **) (((u8 *) arg0) + 0x120));
    var_s4 = *((void ***) (((u8 *) arg0) + 0x118));
    switch (temp_a0) {
        case 0:
            temp_v0 = *((s32 *) (((u8 *) arg0) + 0x54));
            switch (temp_v0) {
            case 0:
                if (D_00165678 == 0) {
                MusicPlayStream(0x296);
            } else {
                MusicPlayStream(0x297);
            }
                temp_v0_2 = *((void **) (((u8 *) temp_s6) + 0x38));
                temp_v1 = *((s32 *) (((u8 *) temp_s6) + 0x70));
                temp_a0_2 = *((s32 *) (((u8 *) temp_v0_2) + 4));
                *((s32 *) (((u8 *) arg0) + 0x30)) = temp_v1;
                *((f32 *) (((u8 *) arg0) + 0x38)) = 0.0f;
                *((void **) (((u8 *) arg0) + 0x28)) = temp_v0_2;
                *((s32 *) (((u8 *) arg0) + 0x34)) = temp_v1;
                *((f32 *) (((u8 *) arg0) + 0x40)) = 0.0f;
                if (temp_a0_2 >= 0) {
                var_f1 = (f32) temp_a0_2;
            } else {
                var_f1 = 2.0f * ((f32) ((temp_a0_2 & 1) | (((u32) temp_a0_2) >> 1)));
            }
                *((f32 *) (((u8 *) arg0) + 0xC)) = 1.0f;
                *((f32 *) (((u8 *) arg0) + 0x44)) = (f32) (var_f1 - 1.0f);
                *((s32 *) (((u8 *) arg0) + 0xA8)) = (s32) ((D_001661AC[0] + 0x6000) & 0xFFFF);
                func_0012F5B8(*((s32 *) (((u8 *) arg0) + 0)));
                temp_v0_3 = func_0010F410(0x14);
                temp_v1_2 = *((s32 *) (((u8 *) temp_s6) + 0));
                *((void ***) (((u8 *) arg0) + 0x118)) = temp_v0_3;
                var_s4 = temp_v0_3;
                switch (temp_v1_2) {
                case 1:
                    var_a0 = 0x44;
                    block_27:
                var_v0 = func_0010F410(var_a0);
                    *var_v0 = 0;
                    block_28:
                *((void ***) (((u8 *) var_s4) + 0xC)) = var_v0;
                    break;
                case 3:
                    var_v0 = func_0010F410(8);
                    goto block_28;
                case 5:
                    var_a0 = 0x4C;
                    goto block_27;
            }
                *((s32 *) (((u8 *) temp_v0_3) + 0x10)) = 1;
                *((s32 *) (((u8 *) arg0) + 0x54)) = (s32) ((*((s32 *) (((u8 *) arg0) + 0x54))) + 1);
            case 1:
                func_0014FCA0(arg0);
                if ((*((s32 *) (((u8 *) var_s4) + 0x10))) == 0) {
                block_60:
                *((s32 *) (((u8 *) arg0) + 0x54)) = 0;
                *((s32 *) (((u8 *) arg0) + 0x50)) = (s32) ((*((s32 *) (((u8 *) arg0) + 0x50))) + 1);
            }
                break;
        }
            break;
        case 1:
            temp_v1_3 = *((s32 *) (((u8 *) arg0) + 0x54));
            if (temp_v1_3 != temp_a0) {
            switch (temp_v1_3) {
                case 0:
                    temp_v0_4 = *((void **) (((u8 *) var_s4) + 0));
                    temp_v1_4 = *((s32 *) (((u8 *) var_s4) + 4));
                    temp_a0_3 = *((s32 *) (((u8 *) temp_v0_4) + 4));
                    *((s32 *) (((u8 *) arg0) + 0x30)) = temp_v1_4;
                    *((f32 *) (((u8 *) arg0) + 0x38)) = 0.0f;
                    *((void **) (((u8 *) arg0) + 0x28)) = temp_v0_4;
                    *((s32 *) (((u8 *) arg0) + 0x2C)) = 0;
                    *((s32 *) (((u8 *) arg0) + 0x34)) = temp_v1_4;
                    *((f32 *) (((u8 *) arg0) + 0x40)) = 0.0f;
                    if (temp_a0_3 >= 0) {
                    var_f1_2 = (f32) temp_a0_3;
                } else {
                    var_f1_2 = 2.0f * ((f32) ((temp_a0_3 & 1) | (((u32) temp_a0_3) >> 1)));
                }
                    *((s32 *) (((u8 *) arg0) + 0x34)) = 0;
                    temp_f0 = var_f1_2 - 1.0f;
                    *((f32 *) (((u8 *) arg0) + 0x40)) = temp_f0;
                    *((f32 *) (((u8 *) arg0) + 0x44)) = temp_f0;
                    *((s32 *) (((u8 *) var_s4) + 8)) = (s32) func_0010C130(arg0, 1, 0);
                    temp_v1_5 = *((s32 *) (((u8 *) temp_s6) + 0));
                    switch (temp_v1_5) {
                    case 3:
                        *((s32 **) (((u8 *) arg0) + 0x104)) = &func_0014FB58;
                        break;
                    case 1:
                    case 5:
                        *(*((s32 **) (((u8 *) var_s4) + 0xC))) = 1;
                        break;
                }
                    CameraStart(0, 0, arg0, &func_00150140);
                    *((s32 *) (((u8 *) var_s4) + 0x10)) = 1;
                    *((s32 *) (((u8 *) arg0) + 0x4C)) = 0;
                    *((s32 *) 0x170904) = 1;
                    *((s32 *) (((u8 *) arg0) + 0x54)) = (s32) ((*((s32 *) (((u8 *) arg0) + 0x54))) + 1);
                    goto block_54;
                case 2:
                    if ((((*((s32 *) (((u8 *) arg0) + 0x4C))) >= 9) && (D_00161818 & 4)) || (((f32) (*((s32 *) (((u8 *) var_s4) + 8)))) <= (*((f32 *) (((u8 *) arg0) + 0x38))))) {
                    func_00147D30(*((s32 *) (((u8 *) arg0) + 0)));
                    goto block_60;
                }
                    break;
            }
        } else {
            block_54:
            func_0014FE08(arg0);
            if ((*((s32 *) (((u8 *) var_s4) + 0x10))) == 0) {
                VoicePlayStored();
                *((s32 *) (((u8 *) arg0) + 0x54)) = (s32) ((*((s32 *) (((u8 *) arg0) + 0x54))) + 1);
            }
        }
            break;
        case 2:
            var_s2 = &D_00161B18;
            temp_v0_5 = UnitPartPosition(*((s32 *) (((u8 *) arg0) + 0)), 1);
            var_s5 = 0;
            temp_f0_2 = (*((f32 *) (((u8 *) (&D_001656E8)) + 0x20))) - (*((f32 *) (((u8 *) temp_v0_5) + 0)));
            temp_f12 = (*((f32 *) (((u8 *) (&D_001656E8)) + 0x28))) - (*((f32 *) (((u8 *) temp_v0_5) + 8)));
            temp_f21 = (*((f32 (**)()) 0x100A4C))((temp_f0_2 * temp_f0_2) + (temp_f12 * temp_f12)) - 200.0f;
            temp_s0 = __fixdfsi(__divdf3(__muldf3(__extendsfdf2((*((f32 (**)()) 0x10190C))((*((f32 *) (((u8 *) (&D_001656E8)) + 0x20))) - (*((f32 *) (((u8 *) temp_v0_5) + 0))), (*((f32 *) (((u8 *) (&D_001656E8)) + 0x28))) - (*((f32 *) (((u8 *) temp_v0_5) + 8))))), 0x81E0 << 0x2F), D_0016BDA0)) - 0x2000;
            do {
            if (((*((s32 *) (((u8 *) var_s2) + 0x48))) >= 0x40) && (var_s5 != (*((s32 *) (((u8 *) arg0) + 0))))) {
                temp_f0_3 = (*((f32 *) (((u8 *) var_s2) + 0x80))) - (*((f32 *) (((u8 *) temp_v0_5) + 0)));
                temp_f12_2 = (*((f32 *) (((u8 *) var_s2) + 0x88))) - (*((f32 *) (((u8 *) temp_v0_5) + 8)));
                if (!(temp_f21 < (*((f32 (**)()) 0x100A4C))((temp_f0_3 * temp_f0_3) + (temp_f12_2 * temp_f12_2)))) {
                    goto block_69;
                }
                if (((__fixdfsi(__divdf3(__muldf3(__extendsfdf2((*((s32 (**)()) 0x10190C))((*((f32 *) (((u8 *) var_s2) + 0x80))) - (*((f32 *) (((u8 *) temp_v0_5) + 0))), (*((f32 *) (((u8 *) var_s2) + 0x88))) - (*((f32 *) (((u8 *) temp_v0_5) + 8))))), 0x81E0 << 0x2F), D_0016BDA8)) - temp_s0) & 0xFFFF) < 0x4000) {
                    var_f1_3 = 0.0f;
                    var_f0 = (*((f32 *) (((u8 *) var_s2) + 0xC))) - 0.0625f;
                    var_condition_bit = var_f0 < 0.0f;
                } else {
                    block_69:
                    var_f1_3 = 1.0f;
                    var_f0 = (*((f32 *) (((u8 *) var_s2) + 0xC))) + 0.0625f;
                    var_condition_bit = var_f0 > 1.0f;
                }
                *((f32 *) (((u8 *) var_s2) + 0xC)) = var_f0;
                if (var_condition_bit) {
                    *((f32 *) (((u8 *) var_s2) + 0xC)) = var_f1_3;
                }
            }
            var_s5 += 1;
            var_s2 += 0x254;
        }
        while (var_s5 < 4);
            break;
    }
    temp_v1_6 = *((s32 *) (((u8 *) temp_s6) + 0));
    switch (temp_v1_6) {
        case 1:
            temp_s0_2 = *((void **) (((u8 *) var_s4) + 0xC));
            if ((*((s32 *) (((u8 *) temp_s0_2) + 0))) == 1) {
            if (KeyListFind(arg0, 3, 0) != 0) {
                sp10 = *((s32 *) (((u8 *) temp_s6) + 0x28));
                temp_v0_6 = func_0010DB10(*((s32 *) (((u8 *) arg0) + 0x20)), &sp10);
                *((s64 *) (((u8 *) temp_s0_2) + 0x10)) = (s64) (*((s64 *) (((u8 *) temp_v0_6) + 0)));
                *((s64 *) (((u8 *) temp_s0_2) + 0x18)) = (s64) (*((s64 *) (((u8 *) temp_v0_6) + 8)));
                *((s64 *) (((u8 *) temp_s0_2) + 0x20)) = (s64) (*((s64 *) (((u8 *) temp_v0_6) + 0x10)));
                *((s64 *) (((u8 *) temp_s0_2) + 0x28)) = (s64) (*((s64 *) (((u8 *) temp_v0_6) + 0x18)));
                *((s64 *) (((u8 *) temp_s0_2) + 0x30)) = (s64) (*((s64 *) (((u8 *) temp_v0_6) + 0x20)));
                *((s64 *) (((u8 *) temp_s0_2) + 0x38)) = (s64) (*((s64 *) (((u8 *) temp_v0_6) + 0x28)));
                *((s32 *) (((u8 *) temp_s0_2) + 0x40)) = (s32) (*((s32 *) (((u8 *) temp_v0_6) + 0x30)));
                *((s32 *) (((u8 *) temp_s0_2) + 0x2C)) = 0;
                *((s64 *) (((u8 *) temp_s0_2) + 0x28)) = 0;
                *((s32 *) (((u8 *) temp_s0_2) + 0x24)) = 0;
                *((s64 *) (((u8 *) temp_s0_2) + 0x10)) = (s32) (((s32) (*((s64 *) (((u8 *) temp_s0_2) + 0x10)))) & 0xFFFFFFF8);
                *((s64 *) (((u8 *) temp_s0_2) + 0x30)) = 1.0f;
                *((s64 *) (((u8 *) temp_s0_2) + 0x20)) = 0.0f;
                *((f32 *) (((u8 *) temp_s0_2) + 0x1C)) = 0.0f;
                *((s64 *) (((u8 *) temp_s0_2) + 0x18)) = 0.0f;
                *((s64 *) (((u8 *) temp_s0_2) + 0x38)) = 1.0f;
                *((f32 *) (((u8 *) temp_s0_2) + 0x34)) = 1.0f;
                *((s32 *) (((u8 *) temp_s0_2) + 0x40)) = 0;
                sp0 = 0.0f;
                spC = *((s32 *) (((u8 *) temp_s6) + 0x28));
                sp8 = 0.0f;
                sp4 = 0.0f;
                func_0010D8F0(arg0, sp, 1);
                *((f32 *) (((u8 *) temp_s0_2) + 4)) = 0.0f;
                *((f32 *) (((u8 *) temp_s0_2) + 8)) = sp4;
                *((f32 *) (((u8 *) temp_s0_2) + 0xC)) = 0.0f;
                func_0011BA80(arg0, *((s32 *) (((u8 *) temp_s6) + 0x28)), 0);
                *((s32 *) (((u8 *) temp_s0_2) + 0)) = 2;
                *((s32 **) (((u8 *) arg0) + 0x104)) = &func_0014FAB8;
            }
        }
            return;
        case 5:
            temp_s0_3 = *((void **) (((u8 *) var_s4) + 0xC));
            temp_v1_7 = *((s32 *) (((u8 *) temp_s0_3) + 0));
            switch (temp_v1_7) {
            case 2:
                *((f32 *) (((u8 *) temp_s0_3) + 4)) = (f32) ((*((f32 *) (((u8 *) temp_s0_3) + 4))) + ((*((f32 (**)()) 0x100A44))((*((s32 *) (((u8 *) arg0) + 0xA8))) - 0x4000) * 0.5f));
                temp_f3 = (f32) (*((s64 *) (((u8 *) temp_s0_3) + 0x10)));
                temp_f1 = (*((f32 *) (((u8 *) temp_s0_3) + 0xC))) + ((*((f32 (**)()) 0x100598))((*((s32 *) (((u8 *) arg0) + 0xA8))) - 0x4000) * 0.5f);
                *((s64 *) (((u8 *) temp_s0_3) + 0x10)) = (f32) (temp_f3 - 0.5f);
                *((f32 *) (((u8 *) temp_s0_3) + 0xC)) = temp_f1;
                *((f32 *) (((u8 *) temp_s0_3) + 8)) = (f32) ((*((f32 *) (((u8 *) temp_s0_3) + 8))) + temp_f3);
                *((s32 *) (((u8 *) temp_s0_3) + 0x48)) = (s32) ((*((s32 *) (((u8 *) temp_s0_3) + 0x48))) - 0x900);
                if (KeyListFind(arg0, 3, 0) != 0) {
                *((s32 **) (((u8 *) arg0) + 0x104)) = 0;
                *((s32 *) (((u8 *) temp_s0_3) + 0)) = 0;
            }
                break;
            case 1:
                if (KeyListFind(arg0, 3, 0) != 0) {
                sp14 = *((s32 *) (((u8 *) temp_s6) + 0x28));
                temp_v0_7 = func_0010DB10(*((s32 *) (((u8 *) arg0) + 0x20)), &sp14);
                *((s64 *) (((u8 *) temp_s0_3) + 0x14)) = (s64) (*((s64 *) (((u8 *) temp_v0_7) + 0)));
                *((f32 *) (((u8 *) temp_s0_3) + 0x1C)) = (s64) (*((s64 *) (((u8 *) temp_v0_7) + 8)));
                *((s32 *) (((u8 *) temp_s0_3) + 0x24)) = (s64) (*((s64 *) (((u8 *) temp_v0_7) + 0x10)));
                *((s32 *) (((u8 *) temp_s0_3) + 0x2C)) = (s64) (*((s64 *) (((u8 *) temp_v0_7) + 0x18)));
                *((f32 *) (((u8 *) temp_s0_3) + 0x34)) = (s64) (*((s64 *) (((u8 *) temp_v0_7) + 0x20)));
                *((s64 *) (((u8 *) temp_s0_3) + 0x3C)) = (s64) (*((s64 *) (((u8 *) temp_v0_7) + 0x28)));
                *((s32 *) (((u8 *) temp_s0_3) + 0x44)) = (s32) (*((s32 *) (((u8 *) temp_v0_7) + 0x30)));
                *((s64 *) (((u8 *) temp_s0_3) + 0x30)) = 0;
                *((s32 *) (((u8 *) temp_s0_3) + 0x2C)) = 0;
                *((s64 *) (((u8 *) temp_s0_3) + 0x28)) = 0;
                *((s64 *) (((u8 *) temp_s0_3) + 0x14)) = (s32) (((s32) (*((s64 *) (((u8 *) temp_s0_3) + 0x14)))) & 0xFFFFFFF8);
                *((f32 *) (((u8 *) temp_s0_3) + 0x34)) = 1.0f;
                *((s32 *) (((u8 *) temp_s0_3) + 0x24)) = 0;
                *((s64 *) (((u8 *) temp_s0_3) + 0x20)) = 0.0f;
                *((f32 *) (((u8 *) temp_s0_3) + 0x1C)) = 0.0f;
                *((s64 *) (((u8 *) temp_s0_3) + 0x3C)) = 1.0f;
                *((s64 *) (((u8 *) temp_s0_3) + 0x38)) = 1.0f;
                *((s32 *) (((u8 *) temp_s0_3) + 0x44)) = 0;
                sp0 = 0.0f;
                spC = *((s32 *) (((u8 *) temp_s6) + 0x28));
                sp8 = 0.0f;
                sp4 = 0.0f;
                func_0010D8F0(arg0, sp, 1);
                *((f32 *) (((u8 *) temp_s0_3) + 4)) = sp0;
                *((s32 **) (((u8 *) arg0) + 0x104)) = &func_0014FC00;
                *((s32 *) (((u8 *) temp_s0_3) + 0)) = 2;
                *((s32 *) (((u8 *) temp_s0_3) + 0x48)) = 0;
                *((f32 *) (((u8 *) temp_s0_3) + 8)) = (f32) (sp4 + 50.0f);
                *((s64 *) (((u8 *) temp_s0_3) + 0x10)) = 18.5f;
                *((f32 *) (((u8 *) temp_s0_3) + 0xC)) = 0.0f;
            }
                break;
        }
            break;
    }
}
