/* Parked: score 28447. m2c draft made to compile (levers only), not yet worked on by hand. */
#include "common.h"

extern s32 KeyListFind();
extern s32 SePlay();
extern s32 __divdf3();
extern s32 __extendsfdf2();
extern s32 __fixdfsi();
extern s32 __muldf3();
extern s32 func_0010C1B0();
extern s32 func_0010C748();
extern s32 func_0010C988();
extern s32 func_0011A2C8();
extern s32 func_0011CE28();
extern s32 func_001206A8();
extern s32 func_00129058();
extern s32 func_0012A490();
extern s32 func_0012A5B0();
extern s32 func_0012E220();
extern s32 D_00161B00;
extern s32 D_00161B18;
extern s32 D_00164ACC;
extern s32 D_00165648;
extern s32 D_00165F08;
extern s64 D_0016BE28;
extern s64 D_0016BE30;
extern s32 gSpecialBattle;

void func_001543B8(void *arg0) {
    u8 sp[16];
    f32 temp_f0;
    f32 temp_f0_2;
    f32 temp_f0_3;
    f32 temp_f0_4;
    f32 temp_f0_5;
    f32 temp_f0_6;
    f32 temp_f12;
    f32 temp_f12_2;
    f32 temp_f1;
    f32 temp_f20;
    f32 temp_f21;
    f32 temp_f21_2;
    f32 temp_f2;
    f32 var_f0;
    f32 var_f1;
    f32 var_f1_2;
    f32 var_f1_3;
    f32 var_f3;
    s32 temp_a0_2;
    s32 temp_a0_3;
    s32 temp_a1;
    s32 temp_a2;
    s32 temp_a3;
    s32 temp_a3_2;
    s32 temp_v0;
    s32 temp_v0_4;
    s32 temp_v0_5;
    s32 temp_v1_2;
    s32 temp_v1_3;
    s32 temp_v1_4;
    s32 temp_v1_5;
    s32 temp_v1_6;
    s32 var_a0;
    s32 var_s3;
    s32 var_v0;
    u8 *temp_a0;
    u8 *temp_a0_4;
    u8 *temp_a0_5;
    u8 *temp_s1;
    u8 *temp_s2;
    u8 *temp_v0_2;
    u8 *temp_v0_3;
    u8 *temp_v1;
    var_a0 = 0x254;
    temp_a2 = *((s32 *) (((u8 *) arg0) + 0x50));
    temp_s1 = *((void **) (((u8 *) arg0) + 0x120));
    temp_s2 = ((*((s32 *) (((u8 *) arg0) + 0x58))) * 0x254) + (&D_00161B18);
    switch (temp_a2) {
        case 0:
            temp_a1 = *((s32 *) (((u8 *) arg0) + 0x54));
            switch (temp_a1) {
            case 0:
                temp_a0 = *((void **) (((u8 *) arg0) + 0x28));
                temp_v1 = *((void **) (((u8 *) temp_s1) + 0x40));
                *((f32 *) (((u8 *) arg0) + 0xCC)) = 0.016666668f;
                if (temp_a0 != temp_v1) {
                var_v0 = temp_a1 + 1;
                if (temp_a0 != (*((void **) (((u8 *) temp_s1) + 0x44)))) {
                    temp_v0 = *((s32 *) (((u8 *) temp_s1) + 0x78));
                    temp_a0_2 = *((s32 *) (((u8 *) temp_v1) + 4));
                    *((s32 *) (((u8 *) arg0) + 0x30)) = temp_v0;
                    *((f32 *) (((u8 *) arg0) + 0x38)) = 0.0f;
                    *((void **) (((u8 *) arg0) + 0x28)) = temp_v1;
                    *((s32 *) (((u8 *) arg0) + 0x34)) = temp_v0;
                    *((f32 *) (((u8 *) arg0) + 0x40)) = 0.0f;
                    if (temp_a0_2 >= 0) {
                        var_f1 = (f32) temp_a0_2;
                    } else {
                        var_f1 = 2.0f * ((f32) ((temp_a0_2 & 1) | (((u32) temp_a0_2) >> 1)));
                    }
                    *((s32 *) (((u8 *) arg0) + 0x34)) = 0;
                    temp_f0 = var_f1 - 1.0f;
                    *((f32 *) (((u8 *) arg0) + 0x40)) = temp_f0;
                    *((f32 *) (((u8 *) arg0) + 0x44)) = temp_f0;
                    goto block_17;
                }
            } else {
                block_17:
                var_v0 = temp_a1 + 1;
            }
                *((s32 *) (((u8 *) arg0) + 0x54)) = var_v0;
            case 1:
                if (D_00164ACC <= 0) {
                *((f32 *) (((u8 *) arg0) + 0x8C)) = (s64) (*((s64 *) (((u8 *) arg0) + 0x80)));
                *((f32 *) (((u8 *) arg0) + 0x94)) = (f32) (*((f32 *) (((u8 *) arg0) + 0x88)));
                func_0011A2C8(arg0, 0x83, temp_a1, 1);
            } else {
                func_0010C1B0(arg0, temp_a1, temp_a1, 1);
                if (((*((f32 *) (((u8 *) arg0) + 0x38))) == (*((f32 *) (((u8 *) arg0) + 0x40)))) && ((*((void **) (((u8 *) arg0) + 0x28))) == (*((void **) (((u8 *) temp_s1) + 0x40))))) {
                    temp_v0_2 = *((void **) (((u8 *) temp_s1) + 0x44));
                    temp_v1_2 = *((s32 *) (((u8 *) temp_s1) + 0x7C));
                    temp_a0_3 = *((s32 *) (((u8 *) temp_v0_2) + 4));
                    *((s32 *) (((u8 *) arg0) + 0x30)) = temp_v1_2;
                    *((f32 *) (((u8 *) arg0) + 0x38)) = 0.0f;
                    *((void **) (((u8 *) arg0) + 0x28)) = temp_v0_2;
                    *((s32 *) (((u8 *) arg0) + 0x34)) = temp_v1_2;
                    *((f32 *) (((u8 *) arg0) + 0x40)) = 0.0f;
                    if (temp_a0_3 >= 0) {
                        var_f1_2 = (f32) temp_a0_3;
                    } else {
                        var_f1_2 = 2.0f * ((f32) ((temp_a0_3 & 1) | (((u32) temp_a0_3) >> 1)));
                    }
                    *((f32 *) (((u8 *) arg0) + 0x44)) = (f32) (var_f1_2 - 1.0f);
                }
                if ((*((f32 *) (((u8 *) arg0) + 0xC8))) <= 0.0f) {
                    if ((*((s32 *) (((u8 *) arg0) + 0x58))) >= 4) {
                        goto block_35;
                    }
                    if ((*((s32 *) (((u8 *) arg0) + 0x1C0))) & 8) {
                        block_35:
                        *((s32 *) (((u8 *) arg0) + 0x54)) = 0;
                        *((f32 *) (((u8 *) arg0) + 0xC8)) = 0.0f;
                        *((s32 *) (((u8 *) arg0) + 0x50)) = (s32) ((*((s32 *) (((u8 *) arg0) + 0x50))) + 1);
                        *((f32 *) (((u8 *) arg0) + 0xCC)) = 0.0f;
                    } else {
                        *((s32 *) (((u8 *) arg0) + 0xC0)) = 1;
                        *((f32 *) (((u8 *) arg0) + 0xC8)) = (f32) (((f32) (*((s16 *) (((u8 *) (((*((s32 *) (((u8 *) temp_s1) + 0))) * 0x50) + D_00161B00)) + (-0x36))))) * 0.0001f);
                        func_0011A2C8(arg0, 0x80, D_00161B00, 0x50);
                        *((f32 *) (((u8 *) arg0) + 0x8C)) = (s64) (*((s64 *) (((u8 *) arg0) + 0x80)));
                        *((f32 *) (((u8 *) arg0) + 0x94)) = (f32) (*((f32 *) (((u8 *) arg0) + 0x88)));
                    }
                }
            }
                return;
        }
            break;
        case 1:
            temp_a3 = *((s32 *) (((u8 *) arg0) + 0x54));
            if (temp_a3 != temp_a2) {
            switch (temp_a3) {
                case 0:
                    *((s32 *) (((u8 *) arg0) + 0x4C)) = 0x100;
                    if ((*((s32 *) (((u8 *) arg0) + 0x64))) & 0x200) {
                    temp_f0_2 = (*((f32 *) (((u8 *) temp_s2) + 0x80))) - ((f32) (*((s64 *) (((u8 *) arg0) + 0x80))));
                    temp_f12 = (*((f32 *) (((u8 *) temp_s2) + 0x88))) - (*((f32 *) (((u8 *) arg0) + 0x88)));
                    if ((((*((f32 *) (((u8 *) arg0) + 0x70))) + (*((f32 *) (((u8 *) temp_s2) + 0x70)))) + ((f32) (*((s16 *) (((u8 *) (((*((s32 *) (((u8 *) temp_s1) + 0))) * 0x50) + D_00161B00)) + (-0xC)))))) < (*((f32 (**)()) 0x100A4C))(8.35e-43f, temp_a3, temp_a2, temp_a3, (temp_f0_2 * temp_f0_2) + (temp_f12 * temp_f12))) {
                        func_001206A8(arg0, 0, 0x3F800000, 0x3F800000, 0x3F800000);
                        SePlay(0x1B, arg0 + 0x80);
                        *((f32 *) (((u8 *) arg0) + 0xC)) = 0.0f;
                        *((s32 *) (((u8 *) arg0) + 0x4C)) = 0;
                    }
                }
                    temp_v0_3 = *((void **) (((u8 *) temp_s1) + 0x3C));
                    temp_v1_3 = *((s32 *) (((u8 *) temp_s1) + 0x74));
                    var_a0 = *((s32 *) (((u8 *) temp_v0_3) + 4));
                    *((s32 *) (((u8 *) arg0) + 0x30)) = temp_v1_3;
                    *((f32 *) (((u8 *) arg0) + 0x38)) = 0.0f;
                    *((void **) (((u8 *) arg0) + 0x28)) = temp_v0_3;
                    *((s32 *) (((u8 *) arg0) + 0x34)) = temp_v1_3;
                    *((f32 *) (((u8 *) arg0) + 0x40)) = 0.0f;
                    if (var_a0 >= 0) {
                    var_f1_3 = (f32) var_a0;
                } else {
                    var_f1_3 = 2.0f * ((f32) ((var_a0 & 1) | (((u32) var_a0) >> 1)));
                }
                    *((s32 *) (((u8 *) arg0) + 0x54)) = (s32) ((*((s32 *) (((u8 *) arg0) + 0x54))) + 1);
                    *((f32 *) (((u8 *) arg0) + 0x44)) = (f32) (var_f1_3 - 1.0f);
                    goto block_53;
                case 2:
                    temp_a0_4 = *((void **) (((u8 *) temp_s1) + 0x6C));
                    temp_v1_4 = *((s32 *) (((u8 *) temp_s1) + 0xA4));
                    *((s32 *) (((u8 *) arg0) + 0x60)) = (s32) ((*((s32 *) (((u8 *) arg0) + 0x60))) | 1);
                    temp_v0_4 = *((s32 *) (((u8 *) temp_a0_4) + 4));
                    *((s32 *) (((u8 *) arg0) + 0x30)) = temp_v1_4;
                    *((f32 *) (((u8 *) arg0) + 0x38)) = 0.0f;
                    *((void **) (((u8 *) arg0) + 0x28)) = temp_a0_4;
                    *((s32 *) (((u8 *) arg0) + 0x34)) = temp_v1_4;
                    *((f32 *) (((u8 *) arg0) + 0x40)) = 0.0f;
                    if (temp_v0_4 >= 0) {
                    var_f3 = (f32) temp_v0_4;
                } else {
                    var_f3 = 2.0f * ((f32) ((temp_v0_4 & 1) | (((u32) temp_v0_4) >> 1)));
                }
                    temp_f0_3 = var_f3 - 1.0f;
                    *((s32 *) (((u8 *) arg0) + 0x34)) = 0;
                    *((f32 *) (((u8 *) arg0) + 0x40)) = temp_f0_3;
                    *((f32 *) (((u8 *) arg0) + 0x44)) = temp_f0_3;
                    var_f0 = 0.01f;
                    if (D_00165648 == 0xC) {
                    var_f0 = *((f32 *) (((u8 *) arg0) + 0x24C));
                }
                    temp_f2 = (((f32) (*((s32 *) (((u8 *) arg0) + 0x15C)))) * 9.6f) * var_f0;
                    *((f32 *) (((u8 *) arg0) + 0x108)) = temp_f2;
                    if (temp_f2 > 12.0f) {
                    *((f32 *) (((u8 *) arg0) + 0x108)) = 12.0f;
                }
                    *((s32 *) (((u8 *) arg0) + 0x54)) = (s32) (temp_a3 + 1);
                    *((f32 *) (((u8 *) arg0) + 0x10C)) = (f32) ((*((f32 *) (((u8 *) arg0) + 0x108))) * 0.03125f);
                case 3:
                    temp_f1 = *((f32 *) (((u8 *) arg0) + 0xC));
                    if (temp_f1 < 1.0f) {
                    temp_f0_4 = temp_f1 + 0.0625f;
                    *((f32 *) (((u8 *) arg0) + 0xC)) = temp_f0_4;
                    if (temp_f0_4 > 1.0f) {
                        *((f32 *) (((u8 *) arg0) + 0xC)) = 1.0f;
                    }
                }
                    func_0010C1B0(arg0, temp_a3, temp_a2, temp_a3);
                    func_0012A5B0(arg0, *((s32 *) (((u8 *) arg0) + 0xA8)), 3, *((f32 *) (((u8 *) arg0) + 0x108)));
                    temp_f0_5 = (*((f32 *) (((u8 *) arg0) + 0x108))) - (*((f32 *) (((u8 *) arg0) + 0x10C)));
                    *((f32 *) (((u8 *) arg0) + 0x108)) = temp_f0_5;
                    if (temp_f0_5 < 0.0f) {
                    *((f32 *) (((u8 *) arg0) + 0x108)) = 0.0f;
                }
                    if (KeyListFind(arg0, 1, 0) != 0) {
                    if (func_0010C748(arg0) != 0) {
                        func_0011CE28(arg0, temp_s2, __fixdfsi(__divdf3(__muldf3(__extendsfdf2((*((f32 (**)()) 0x10190C))(((f32) (*((s64 *) (((u8 *) arg0) + 0x80)))) - (*((f32 *) (((u8 *) temp_s2) + 0x80))), (*((f32 *) (((u8 *) arg0) + 0x88))) - (*((f32 *) (((u8 *) temp_s2) + 0x88))))), 0x81E0 << 0x2F), D_0016BE30)));
                        temp_a3_2 = (*((s32 *) (((u8 *) arg0) + 0x144))) + ((*((u8 *) (((u8 *) (((*((s32 *) (((u8 *) temp_s1) + 0))) * 0x50) + D_00161B00)) + (-0x25)))) + (*(((*((s32 *) (((u8 *) arg0) + 0))) * 4) + (&D_00165F08))));
                        *((s32 *) (((u8 *) arg0) + 0x144)) = temp_a3_2;
                        if (temp_a3_2 < 0) {
                            *((s32 *) (((u8 *) arg0) + 0x144)) = 0;
                        } else {
                            temp_v1_5 = *((s32 *) (((u8 *) arg0) + 0x140));
                            if (temp_v1_5 < temp_a3_2) {
                                *((s32 *) (((u8 *) arg0) + 0x144)) = temp_v1_5;
                            }
                        }
                    }
                    *((s32 *) (((u8 *) arg0) + 0x60)) = (s32) ((*((s32 *) (((u8 *) arg0) + 0x60))) & 0xFFFFFFFE);
                    *((s32 *) (((u8 *) arg0) + 0x54)) = 0;
                    *((s32 *) (((u8 *) arg0) + 0x50)) = (s32) ((*((s32 *) (((u8 *) arg0) + 0x50))) + 1);
                    *((s32 *) (((u8 *) arg0) + 0xC0)) = 1;
                    *((s32 *) (((u8 *) arg0) + 0x54)) = 1;
                    *((f32 *) (((u8 *) arg0) + 0xC8)) = (f32) (((f32) (*((s16 *) (((u8 *) (((*((s32 *) (((u8 *) temp_s1) + 0))) * 0x50) + D_00161B00)) + (-0x36))))) * 0.0001f);
                }
                    break;
            }
        } else {
            block_53:
            temp_v1_6 = *((s32 *) (((u8 *) arg0) + 0x4C));
            if (temp_v1_6 < 0x10) {
                if (temp_v1_6 >= 0xE) {
                    var_s3 = 9;
                    temp_f0_6 = (*((f32 *) (((u8 *) temp_s2) + 0x80))) - ((f32) (*((s64 *) (((u8 *) arg0) + 0x80))));
                    *((s32 *) (((u8 *) arg0) + 0xA8)) = __fixdfsi();
                    temp_f12_2 = (*((f32 *) (((u8 *) temp_s2) + 0x88))) - (*((f32 *) (((u8 *) arg0) + 0x88)));
                    temp_a0_5 = ((*((s32 *) (((u8 *) temp_s1) + 0))) * 0x50) + D_00161B00;
                    temp_f21 = (*((f32 (**)()) 0x100A4C))((temp_f0_6 * temp_f0_6) + (temp_f12_2 * temp_f12_2)) - (((*((f32 *) (((u8 *) arg0) + 0x70))) + (*((f32 *) (((u8 *) temp_s2) + 0x70)))) + ((f32) (*((s16 *) (((u8 *) temp_a0_5) + (-0xC))))));
                    (*((s32 (**)()) 0x10087C))(temp_a0_5, D_00161B00);
                    temp_f21_2 = temp_f21 * 0.1f;
                    do {
                        var_s3 -= 1;
                        temp_f20 = (*((f32 (**)()) 0x100A44))(*((s32 *) (((u8 *) arg0) + 0xA8))) * temp_f21_2;
                        func_00129058(arg0, temp_f20, (*((f32 (**)()) 0x100598))(*((s32 *) (((u8 *) arg0) + 0xA8))) * temp_f21_2);
                    }
                    while (var_s3 >= 0);
                    (*((s32 (**)()) 0x10080C))();
                    func_001206A8(arg0, 0, 0x3F800000, 0x3F800000, 0x3F800000);
                    *((s32 *) (((u8 *) arg0) + 0x54)) = (s32) ((*((s32 *) (((u8 *) arg0) + 0x54))) + 1);
                }
            } else {
                if (func_0012A490(arg0, (f32) (*((s32 *) (((u8 *) arg0) + 0x54)))) != 0) {
                    *((s32 *) (((u8 *) arg0) + 0x54)) = (s32) ((*((s32 *) (((u8 *) arg0) + 0x54))) + 1);
                }
                temp_v0_5 = (*((s32 *) (((u8 *) arg0) + 0x6C))) - 1;
                *((s32 *) (((u8 *) arg0) + 0x6C)) = temp_v0_5;
                if (temp_v0_5 <= 0) {
                    func_0012E220(arg0, D_00161B00, ((f32) (*((s16 *) (((u8 *) (((*((s32 *) (((u8 *) temp_s1) + 0))) * 0x50) + D_00161B00)) + (-0x36))))) * 0.0001f);
                }
            }
        }
            break;
        case 2:
            if (((*((s32 *) (((u8 *) arg0) + 0x54))) == 0) || ((*((f32 *) (((u8 *) arg0) + 0x38))) == (*((f32 *) (((u8 *) arg0) + 0x40))))) {
            if (gSpecialBattle < 0x65) {
                func_0010C988(sp, 1, temp_a2, 1);
                *((f32 *) (((u8 *) arg0) + 0x8C)) = *((s32 *) (sp + 0x0));
                *((f32 *) (((u8 *) arg0) + 0x94)) = *((s32 *) (sp + 0x4));
            }
            func_0011A2C8(arg0, 0x80);
        }
            break;
    }
}
