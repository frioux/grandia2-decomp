/* Parked: score 10640. m2c draft made to compile (levers only), not yet worked on by hand. */
#include "common.h"

extern s32 __divdf3();
extern s32 __extendsfdf2();
extern s32 __fixdfsi();
extern s32 __muldf3();
extern s32 func_0010C1B0();
extern s32 func_0011A2C8();
extern s32 func_0011A370();
extern s32 func_0012A0C8();
extern s32 func_0012A5B0();
extern s32 func_00159610();
extern s32 func_0015A8C0();
extern s32 D_00161B18;
extern s32 D_00164AC8;
extern s32 D_00164ACC;
extern s32 D_00165648;
extern f32 D_0016564C;
extern f32 D_001656D0;
extern s32 D_001656DC;
extern s64 D_0016BD98;

void func_0014E828(void *arg0) {
    f32 temp_f0;
    f32 temp_f12;
    f32 var_f0;
    f32 var_f0_2;
    f32 var_f1;
    f32 var_f5;
    u32 temp_a0;
    s32 temp_a0_2;
    s32 temp_a0_3;
    s32 temp_a1;
    s32 temp_v0;
    s32 temp_v0_3;
    s32 temp_v1;
    s32 temp_v1_2;
    s32 temp_v1_3;
    s32 var_a1;
    u8 *temp_s4;
    u8 *temp_v0_2;
    u8 *temp_v0_4;
    u8 *var_s3;
    temp_s4 = *((void **) (((u8 *) arg0) + 0x120));
    var_s3 = ((*((s32 *) (((u8 *) arg0) + 0x58))) * 0x254) + (&D_00161B18);
    if (D_00164ACC <= 0) {
        *((s64 *) (((u8 *) arg0) + 0x8C)) = (s64) (*((s64 *) (((u8 *) arg0) + 0x80)));
        *((f32 *) (((u8 *) arg0) + 0x94)) = (f32) (*((f32 *) (((u8 *) arg0) + 0x88)));
        func_0011A2C8(arg0, 0x83, 0x254);
        return;
    }
    if (((D_001656DC == 0) && ((*((s32 *) (((u8 *) temp_s4) + 0))) == 3)) && ((*((f32 *) (((u8 *) (&D_001656D0)) + 4))) > 0.0f)) {
        if (((*((s32 *) (((u8 *) (&D_001656D0)) + 8))) <= 0) && ((((f32) (*((s32 (**)()) 0x101970))(&D_00161B18, D_00164ACC, 0x254)) * 0.000030517578f) <= (*((f32 *) (((u8 *) (&D_001656D0)) + 4))))) {
            func_0011A370(arg0);
            *((s32 *) (((u8 *) arg0) + 0xD8)) = 0;
            *((s32 *) (((u8 *) (&D_001656D0)) + 8)) = 0x4B0;
            *((f32 *) (((u8 *) arg0) + 0xD0)) = 0.0f;
            *((f32 *) (((u8 *) arg0) + 0xC8)) = 0.0f;
            *((s32 *) (((u8 *) arg0) + 0x144)) = (s32) (*((s32 *) (((u8 *) arg0) + 0x140)));
            func_0011A2C8(arg0, 0xA6);
            return;
        }
        *((f32 *) (((u8 *) (&D_001656D0)) + 4)) = 0.0f;
        goto block_11;
    }
    block_11:
    temp_v1 = *((s32 *) (((u8 *) arg0) + 0x50));
    switch (temp_v1) {
        case 0:
            var_a1 = *((s32 *) (((u8 *) arg0) + 0x54));
            switch (var_a1) {
            case 0:
                *((f32 *) (((u8 *) arg0) + 0xCC)) = (f32) ((((f32) (*((s32 *) (((u8 *) arg0) + 0x158)))) / D_0016564C) / ((((f32) D_00164AC8) * 60.0f) + 240.0f));
                if (((*((s32 *) (((u8 *) arg0) + 0x58))) < 4) || ((*((s32 *) (((u8 *) var_s3) + 0x48))) < 0x40)) {
                temp_v0 = func_00159610(arg0, 0, 0x1004);
                *((s32 *) (((u8 *) arg0) + 0x58)) = temp_v0;
                var_s3 = (temp_v0 * 0x254) + (&D_00161B18);
            }
                temp_f0 = ((f32) (*((s64 *) (((u8 *) arg0) + 0x80)))) - ((f32) (*((s64 *) (((u8 *) arg0) + 0x8C))));
                temp_f12 = (*((f32 *) (((u8 *) arg0) + 0x88))) - (*((f32 *) (((u8 *) arg0) + 0x94)));
                if (!((*((f32 (**)()) 0x100A4C))() < 10.0f)) {
                temp_v0_2 = *((void **) (((u8 *) temp_s4) + 0x3C));
                temp_v1_2 = *((s32 *) (((u8 *) temp_s4) + 0x74));
                temp_a0 = *((s32 *) (((u8 *) temp_v0_2) + 4));
                *((s32 *) (((u8 *) arg0) + 0x30)) = temp_v1_2;
                *((f32 *) (((u8 *) arg0) + 0x38)) = 0.0f;
                *((void **) (((u8 *) arg0) + 0x28)) = temp_v0_2;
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
                    if (func_0012A0C8(arg0, arg0 + 0x8C, 3, (((f32) (*((s32 *) (((u8 *) arg0) + 0x15C)))) * 9.6f) * var_f0, 0x41200000) != 0) {
                        goto block_33;
                    }
                } else {
                    block_33:
                    if ((*((s32 *) (((u8 *) arg0) + 0x58))) != (*((s32 *) (((u8 *) arg0) + 0)))) {
                        *((s32 *) (((u8 *) arg0) + 0xA8)) = __fixdfsi(__divdf3(__muldf3(__extendsfdf2((*((f32 (**)()) 0x10190C))((*((f32 *) (((u8 *) var_s3) + 0x80))) - ((f32) (*((s64 *) (((u8 *) arg0) + 0x80)))), (*((f32 *) (((u8 *) var_s3) + 0x88))) - (*((f32 *) (((u8 *) arg0) + 0x88))))), 0x81E0 << 0x2F), D_0016BD98));
                    }
                    var_a1 = 0;
                    *((s32 *) (((u8 *) arg0) + 0x54)) = 0;
                    *((s32 *) (((u8 *) arg0) + 0x50)) = (s32) ((*((s32 *) (((u8 *) arg0) + 0x50))) + 1);
                    block_37:
                    switch (var_a1) {
                        case 0:
                            temp_v0_4 = *((void **) (((u8 *) temp_s4) + 0x38));
                            temp_v1_3 = *((s32 *) (((u8 *) temp_s4) + 0x70));
                            temp_a0_2 = *((s32 *) (((u8 *) temp_v0_4) + 4));
                            *((s32 *) (((u8 *) arg0) + 0x30)) = temp_v1_3;
                            *((f32 *) (((u8 *) arg0) + 0x38)) = 0.0f;
                            *((void **) (((u8 *) arg0) + 0x28)) = temp_v0_4;
                            *((s32 *) (((u8 *) arg0) + 0x34)) = temp_v1_3;
                            *((f32 *) (((u8 *) arg0) + 0x40)) = 0.0f;
                            if (temp_a0_2 >= 0) {
                            var_f5 = (f32) temp_a0_2;
                        } else {
                            var_f5 = 2.0f * ((f32) ((temp_a0_2 & 1) | (((u32) temp_a0_2) >> 1)));
                        }
                            *((s32 *) (((u8 *) arg0) + 0x54)) = (s32) (var_a1 + 1);
                            *((s32 *) (((u8 *) arg0) + 0x4C)) = 0;
                            *((f32 *) (((u8 *) arg0) + 0x44)) = (f32) (var_f5 - 1.0f);
                            *((f32 *) (((u8 *) arg0) + 0xCC)) = (f32) ((((f32) (*((s32 *) (((u8 *) arg0) + 0x158)))) / D_0016564C) / ((((f32) D_00164AC8) * 60.0f) + 240.0f));
                        case 1:
                            if ((*((s32 *) (((u8 *) arg0) + 0x4C))) < 0x20) {
                            func_0012A5B0(arg0, 0, 3, 0);
                        }
                            func_0010C1B0(arg0);
                            if ((*((f32 *) (((u8 *) arg0) + 0xC8))) <= 0.0f) {
                            *((s64 *) (((u8 *) arg0) + 0x8C)) = (s64) (*((s64 *) (((u8 *) arg0) + 0x80)));
                            *((f32 *) (((u8 *) arg0) + 0x94)) = (f32) (*((f32 *) (((u8 *) arg0) + 0x88)));
                            temp_a1 = *((s32 *) (((u8 *) arg0) + 0x200));
                            *((f32 *) (((u8 *) arg0) + 0xC8)) = 1.0f;
                            *((s32 *) (((u8 *) arg0) + 0x6C)) = temp_a1;
                            *((s32 *) (((u8 *) arg0) + 0xC0)) = 2;
                            *((f32 *) (((u8 *) arg0) + 0xCC)) = 0.0f;
                            *((s32 *) (((u8 *) arg0) + 0x60)) = (s32) ((*((s32 *) (((u8 *) arg0) + 0x60))) & 0xFFFFFFEF);
                            func_0015A8C0(arg0, temp_a1, 2);
                            if ((*((s32 *) (((u8 *) temp_s4) + 0))) == 3) {
                                temp_a0_3 = *((s32 *) (((u8 *) arg0) + 0x48));
                                if (temp_a0_3 != 0x84) {
                                    if (temp_a0_3 >= 0x84) {
                                        if (temp_a0_3 < 0x87) {
                                            var_f0_2 = (2.0f * (((f32) (*((s32 (**)()) 0x101970))((s32 *) temp_a0_3)) * 0.000030517578f)) + 1.0f;
                                            goto block_53;
                                        }
                                    }
                                } else {
                                    var_f0_2 = ((((f32) (*((s32 (**)()) 0x101970))((s32 *) temp_a0_3)) * 0.000030517578f) * 3.0f) + 2.0f;
                                    block_53:
                                    *((f32 *) (((u8 *) (&D_001656D0)) + 0)) += var_f0_2;
                                }
                            }
                        }
                            break;
                    }
                }
            } else {
                *((s32 *) (((u8 *) arg0) + 0x54)) = 0;
                *((s32 *) (((u8 *) arg0) + 0x50)) = (s32) ((*((s32 *) (((u8 *) arg0) + 0x50))) + 1);
            }
                break;
        }
            break;
        case 1:
            var_a1 = *((s32 *) (((u8 *) arg0) + 0x54));
            goto block_37;
    }
}
