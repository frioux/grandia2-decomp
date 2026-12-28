/* Parked: m2c draft made to compile. */
#include "common.h"
extern u8 jtbl_00168CC0[];

extern s32  SePlay();
extern s32  func_0011A2C8();
extern s32  func_00139648();
extern s32  func_00139C10();
extern s32  func_00139E18();
extern s32 func_0013F218();
extern s32 func_00143570();
extern s32 func_0014DBA0();
extern s32  func_0015A8C0();
extern s32 D_00161808;
extern s32 D_00161818;
extern s32 D_00161B00;
extern s32 D_00161B98;
extern u8 D_00164F73;
extern u8 D_0016548D;
extern f32 D_001656D0;
extern u8 *gItems;
extern u8 *gPartyMoves;
extern s32 gSpecialBattle;

void func_0013A110(s32 arg2, void *arg3) {
    s32 *var_v0_10;
    f32 var_f0;
    f32 var_f1;
    s16 temp_a3_4;
    s32 temp_a0;
    s32 temp_a0_10;
    s32 temp_a0_13;
    s32 temp_a0_5;
    s32 temp_a0_6;
    s32 temp_a0_7;
    s32 temp_a0_9;
    s32 temp_a1_2;
    s32 temp_a2;
    s32 temp_a2_2;
    s32 temp_a2_3;
    s32 temp_t0;
    s32 temp_v0;
    s32 temp_v0_11;
    s32 temp_v0_12;
    s32 temp_v0_13;
    s32 temp_v0_2;
    s32 temp_v0_3;
    s32 temp_v0_4;
    s32 temp_v0_7;
    s32 temp_v0_9;
    s32 temp_v1;
    s32 temp_v1_3;
    s32 temp_v1_4;
    s32 temp_v1_7;
    s32 var_a1;
    s32 var_a2;
    s32 var_v0;
    s32 var_v0_2;
    s32 var_v0_3;
    s32 var_v0_4;
    s32 var_v0_5;
    s32 var_v0_6;
    s32 var_v0_7;
    s32 var_v0_8;
    s32 var_v0_9;
    s8 temp_a1_5;
    s8 temp_v1_10;
    s8 var_s0;
    u32 temp_v1_2;
    u8 *temp_a0_11;
    u8 *temp_a0_12;
    u8 *temp_a0_14;
    u8 *temp_a0_15;
    u8 *temp_a0_16;
    u8 *temp_a0_2;
    u8 *temp_a0_3;
    u8 *temp_a0_4;
    u8 *temp_a0_8;
    u8 *temp_a1;
    u8 *temp_a1_3;
    u8 *temp_a1_4;
    u8 *temp_a2_4;
    u8 *temp_a2_5;
    u8 *temp_a3;
    u8 *temp_a3_2;
    u8 *temp_a3_3;
    u8 *temp_v0_10;
    u8 *temp_v0_5;
    u8 *temp_v0_6;
    u8 *temp_v0_8;
    u8 *temp_v1_11;
    u8 *temp_v1_12;
    u8 *temp_v1_13;
    u8 *temp_v1_5;
    u8 *temp_v1_6;
    u8 *temp_v1_8;
    u8 *temp_v1_9;
    u8 *var_a3;

    var_a2 = arg2;
    var_a3 = arg3;
    temp_v1 = (*(s32 *)((u8 *)(*(void **)0x1703A0) + 0));
    temp_v1_2 = temp_v1 - 0x10;
    if (temp_v1_2 < 0x36U) {
        temp_a0 = *(s32 *)((temp_v1_2 * 4) + jtbl_00168CC0);
        switch (temp_v1) {                          
        case 0x10:                                  
            if ((*(s32 *)((u8 *)(&D_00161808) + 0x10)) & 0xC0) {
                SePlay(1, 0);
                var_a3 = *(void **)0x1703A0;
                if ((*(s32 *)((u8 *)(&D_00161808) + 0x10)) & 0x40) {
                    temp_a2 = (*(s32 *)((u8 *)(var_a3) + 0xC));
                    if (temp_a2 < 4) {
                        var_v0 = (((*(s32 *)((u8 *)(var_a3) + 8)) <= 1) ? (temp_a2 - 1) : (temp_a2 + 1)) & 3;
                    } else {
                        var_v0 = (((*(s32 *)((u8 *)(var_a3) + 8)) <= 1) ? (temp_a2 - 1) : (temp_a2 + 1)) | 4;
                    }
                    (*(s32 *)((u8 *)(var_a3) + 0xC)) = var_v0;
                    temp_a0_2 = *(void **)0x1703A0;
                    temp_v0 = (*(s32 *)((u8 *)(temp_a0_2) + 0x24));
                    var_a1 = (*(s32 *)((u8 *)(temp_a0_2) + 8));
                    var_a2 = temp_v0 - 0x4000;
                    var_v0_2 = temp_v0 + 0x4000;
                } else {
                    temp_a2_2 = (*(s32 *)((u8 *)(var_a3) + 0xC));
                    if (temp_a2_2 < 4) {
                        var_v0_3 = (((*(s32 *)((u8 *)(var_a3) + 8)) <= 1) ? (temp_a2_2 + 1) : (temp_a2_2 - 1)) & 3;
                    } else {
                        var_v0_3 = (((*(s32 *)((u8 *)(var_a3) + 8)) <= 1) ? (temp_a2_2 + 1) : (temp_a2_2 - 1)) | 4;
                    }
                    (*(s32 *)((u8 *)(var_a3) + 0xC)) = var_v0_3;
                    temp_a0_3 = *(void **)0x1703A0;
                    temp_v0_2 = (*(s32 *)((u8 *)(temp_a0_3) + 0x24));
                    var_a1 = (*(s32 *)((u8 *)(temp_a0_3) + 8));
                    var_a2 = temp_v0_2 + 0x4000;
                    var_v0_2 = temp_v0_2 - 0x4000;
                }
                (*(s32 *)((u8 *)(*(void **)0x1703A0) + 0x24)) = (s32) ((var_a1 <= 1) ? var_a2 : var_v0_2);
                temp_a0_4 = *(void **)0x1703A0;
                temp_v1_3 = (*(s32 *)((u8 *)(temp_a0_4) + 0x24));
                if (temp_v1_3 < 0xFFFF0000) {
                    (*(s32 *)((u8 *)(temp_a0_4) + 0x24)) = (s32) (temp_v1_3 + 0x10000);
                } else if (temp_v1_3 > 0x10000) {
                    (*(s32 *)((u8 *)(temp_a0_4) + 0x24)) = (s32) (temp_v1_3 - 0x10000);
                }
            } else if ((*(s32 *)((u8 *)(&D_00161808) + 0x10)) & 0x30) {
                SePlay(1, 0);
                var_a3 = *(void **)0x1703A0;
                temp_t0 = (*(s32 *)((u8 *)(var_a3) + 8));
                if (!(temp_t0 & 1)) {
                    if ((*(s32 *)((u8 *)(&D_00161808) + 0x10)) & 0x20) {
                        temp_v0_3 = (*(s32 *)((u8 *)(var_a3) + 0xC));
                        (*(s32 *)((u8 *)(var_a3) + 8)) = (s32) (temp_t0 + 1);
                        (*(s32 *)((u8 *)(var_a3) + 0xC)) = (s32) ((temp_t0 == 0) ? (temp_v0_3 + 4) : (temp_v0_3 - 4));
                        (*(s32 *)((u8 *)(var_a3) + 0x1C)) = (s32) ((f32) (*(s32 *)((u8 *)(var_a3) + 0x1C)) + 8224.0f);
                    } else {
                        temp_a0_5 = (*(s32 *)((u8 *)(var_a3) + 0xC));
                        temp_v1_4 = temp_a0_5 + 2;
                        if (temp_a0_5 < 4) {
                            var_v0_4 = ((temp_t0 == 0) ? temp_v1_4 : (temp_a0_5 - 2)) & 3;
                        } else {
                            var_v0_4 = ((temp_t0 == 0) ? temp_v1_4 : (temp_a0_5 - 2)) | 4;
                        }
                        (*(s32 *)((u8 *)(var_a3) + 0xC)) = var_v0_4;
                        temp_v1_5 = *(void **)0x1703A0;
                        var_f1 = -24544.0f;
                        var_f0 = (f32) (*(s32 *)((u8 *)(temp_v1_5) + 0x1C));
                        var_v0_5 = (*(s32 *)((u8 *)(temp_v1_5) + 8)) - 1;
                        goto block_31;
                    }
                } else if (!((*(s32 *)((u8 *)(&D_00161808) + 0x10)) & 0x20)) {
                    temp_v0_4 = (*(s32 *)((u8 *)(var_a3) + 0xC));
                    (*(s32 *)((u8 *)(var_a3) + 8)) = (s32) (temp_t0 - 1);
                    (*(s32 *)((u8 *)(var_a3) + 0xC)) = (s32) (((temp_t0 ^ 1) == 0) ? (temp_v0_4 - 4) : (temp_v0_4 + 4));
                    (*(s32 *)((u8 *)(var_a3) + 0x1C)) = (s32) ((f32) (*(s32 *)((u8 *)(var_a3) + 0x1C)) + -8224.0f);
                } else {
                    temp_a2_3 = (*(s32 *)((u8 *)(var_a3) + 0xC));
                    temp_a0_6 = temp_a2_3 + 2;
                    if (temp_a2_3 < 4) {
                        var_v0_6 = (((temp_t0 ^ 1) == 0) ? temp_a0_6 : (temp_a2_3 - 2)) & 3;
                    } else {
                        var_v0_6 = (((temp_t0 ^ 1) == 0) ? temp_a0_6 : (temp_a2_3 - 2)) | 4;
                    }
                    (*(s32 *)((u8 *)(var_a3) + 0xC)) = var_v0_6;
                    temp_v1_6 = *(void **)0x1703A0;
                    var_f1 = 24544.0f;
                    var_f0 = (f32) (*(s32 *)((u8 *)(temp_v1_6) + 0x1C));
                    var_v0_5 = (*(s32 *)((u8 *)(temp_v1_6) + 8)) + 1;
block_31:
                    (*(s32 *)((u8 *)(*(void **)0x1703A0) + 8)) = var_v0_5;
                    (*(s32 *)((u8 *)(*(void **)0x1703A0) + 0x1C)) = (s32) (var_f0 + var_f1);
                }
                temp_a1 = *(void **)0x1703A0;
                var_a2 = 0x10000;
                temp_a0_7 = (*(s32 *)((u8 *)(temp_a1) + 0x1C));
                (*(s32 *)((u8 *)(temp_a1) + 8)) = (s32) ((*(s32 *)((u8 *)(temp_a1) + 8)) & 3);
                if (temp_a0_7 > 0x10000) {
                    var_v0_7 = temp_a0_7 - 0x10000;
                    goto block_36;
                }
                var_v0_7 = temp_a0_7 + 0x10000;
                if (temp_a0_7 < 0xFFFF0000) {
block_36:
                    (*(s32 *)((u8 *)(temp_a1) + 0x1C)) = var_v0_7;
                }
            }
            temp_a1_2 = (*(s32 *)((u8 *)(*(void **)0x1703A0) + 0xC)) & 7;
            (*(s32 *)((u8 *)(*(void **)0x1703A0) + 0xC)) = temp_a1_2;
            if (((*(s32 *)((u8 *)(&D_00161808) + 0x10)) & 4) && ((gSpecialBattle < 0x65) || (func_0014DBA0(temp_a1_2, temp_a1_2, var_a2, var_a3) != 0))) {
                if ((*(s32 *)((u8 *)(*(void **)0x1703A0) + 0xC)) != 7) {
                    goto block_46;
                }
                if ((*(s32 *)((u8 *)(*(void **)0x1703A0) + 0x38)) == 0) {
                    SePlay(8, 0);
                } else {
block_46:
                    SePlay(2, 0);
                }
                temp_a0_8 = *(void **)0x1703A0;
                temp_v1_7 = (*(s32 *)((u8 *)(temp_a0_8) + 8));
                switch (temp_v1_7) {                
                case 0:                             
                    (*(s32 *)((u8 *)(temp_a0_8) + 0x20)) = 0;
                    break;
                case 1:                             
                    var_v0_8 = 0x2020;
block_58:
                    (*(s32 *)((u8 *)(temp_a0_8) + 0x20)) = var_v0_8;
                    break;
                case 2:                             
                    var_v0_8 = 0x8000;
                    goto block_58;
                case 3:                             
                    var_v0_8 = -0x5FE0;
                    goto block_58;
                }
                var_v0_9 = (*(s32 *)((u8 *)(*(void **)0x1703A0) + 0xC));
                if ((*(s32 *)((u8 *)(*(void **)0x1703A0) + 8)) < 2) {

                } else {
                    var_v0_9 = (var_v0_9 - 2) & 3;
                }
                (*(s32 *)((u8 *)(*(void **)0x1703A0) + 0x28)) = (s32) (var_v0_9 << 0xE);
                temp_v0_5 = *(void **)0x1703A0;
                temp_a0_9 = (*(s32 *)((u8 *)(temp_v0_5) + 0xC));
                (*(s32 *)((u8 *)(temp_v0_5) + 0x24)) = 0;
                (*(s32 *)((u8 *)(temp_v0_5) + 0x1C)) = 0;
                switch (temp_a0_9) {                
                case 0:                             
                    func_00139648(4, 0);
                    func_00139E18(0x40);
                    var_v0_10 = &D_00161808 + 0x1808;
                    break;
                case 1:                             
                    func_00139648(4, 0);
                    func_00139E18(0x41);
                    var_v0_10 = &D_00161808 + 0x1808;
                    break;
                case 2:                             
                    func_00139E18(0x22);
                    var_v0_10 = &D_00161808 + 0x1808;
                    break;
                case 3:                             
                    func_00139E18(0x23);
                    var_v0_10 = &D_00161808 + 0x1808;
                    break;
                case 4:                             
                    func_0011A2C8((*(void **)((u8 *)(*(void **)0x1703A0) + 0x18)), 0x84);
                    temp_a0_10 = *(*(s32 **)((u8 *)((*(void **)((u8 *)(*(void **)0x1703A0) + 0x18))) + 0x120));
                    if (temp_a0_10 == 3) {
                        D_001656D0 += ((f32) (*(s32 (**)())0x101970)(temp_a0_10, 3) * 0.000030517578f * 3.0f) + 2.0f;
                    }
                    func_00139E18(0);
                    var_v0_10 = &D_00161808 + 0x1808;
                    break;
                case 5:                             
                    func_00139E18(0x45);
                    var_v0_10 = &D_00161808 + 0x1808;
                    break;
                case 6:                             
                    func_00139E18(0x26);
                    var_v0_10 = &D_00161808 + 0x1808;
                    break;
                case 7:                             
                    temp_v1_8 = *(void **)0x1703A0;
                    var_v0_10 = &D_00161808 + 0x1808;
                    if ((*(s32 *)((u8 *)(temp_v1_8) + 0x38)) != 0) {
                        func_0011A2C8((*(void **)((u8 *)(temp_v1_8) + 0x18)), 0x88);
                        func_00139E18(0);
                        goto block_76;
                    }
                    break;
                }
            } else {
            default: break;
block_76:
                var_v0_10 = &D_00161808;
            }
            if ((*(s32 *)((u8 *)(var_v0_10) + 0x10)) & 0x20000) {
                if (D_0016548D & 0x80) {
                    temp_v0_6 = (*(void **)((u8 *)(*(void **)0x1703A0) + 0x18));
                    (*(s32 *)((u8 *)(temp_v0_6) + 0xC0)) = 1;
                    (*(f32 *)((u8 *)(temp_v0_6) + 0xC8)) = 1.0f;
                    func_0011A2C8(temp_v0_6, 0x80);
                    func_00139E18(0);
                    return;
                }
            }
            break;
        case 0x22:                                  
        case 0x23:                                  
            temp_v0_7 = func_0013F218(temp_a0);
            switch (temp_v0_7) {                    
            case -1:                                
                func_00139E18(0x10);
                return;
            case 3:                                 
                func_0011A2C8((*(void **)((u8 *)(*(void **)0x1703A0) + 0x18)), 0x87);
                func_00139E18(0);
                return;
            default: break;
                temp_a3 = *(void **)0x1703A0;
                if (temp_v0_7 == 1) {
                    temp_a1_3 = (*(void **)((u8 *)(temp_a3) + 0x18));
                    temp_v0_8 = ((*(s32 *)((u8 *)(temp_a1_3) + 0x78)) * 0x6C) + gPartyMoves;
                    var_s0 = (*(s8 *)((u8 *)(temp_v0_8) + 0x17));
                    (*(s32 *)((u8 *)(temp_a3) + 0x80)) = (s32) (*(s16 *)((u8 *)(temp_v0_8) + 0x1C));
                    temp_v1_9 = ((*(s32 *)((u8 *)(temp_a1_3) + 0x78)) * 0x6C) + gPartyMoves;
                    if (((*(u8 *)((u8 *)(temp_v1_9) + 0x30)) & 0x80) && ((temp_v1_10 = (*(s8 *)((u8 *)(temp_v1_9) + 0x16)), ((temp_v1_10 < 5) != 0)) || (temp_v1_10 == 8))) {
                        func_00139648(var_s0, 1, gPartyMoves, temp_a3);
                    } else {
                        func_00139648(var_s0, 0, gPartyMoves, temp_a3);
                    }
                    func_00139E18(0x43);
                } else {
                    temp_a2_4 = (*(void **)((u8 *)(temp_a3) + 0x18));
                    temp_v1_11 = gItems + (*(s32 *)((u8 *)((((*(s32 *)((u8 *)(temp_a2_4) + 0x78)) * 0x50) + gItems)) + 0x48));
                    var_s0 = (*(s8 *)((u8 *)(temp_v1_11) + 1));
                    (*(s32 *)((u8 *)(temp_a3) + 0x80)) = (s32) (*(s16 *)((u8 *)(temp_v1_11) + 4));
                    temp_a1_4 = gItems + (*(s32 *)((u8 *)((((*(s32 *)((u8 *)(temp_a2_4) + 0x78)) * 0x50) + gItems)) + 0x48));
                    if (((*(s8 *)((u8 *)(temp_a1_4) + 0x16)) & 0x80) && ((temp_a1_5 = (*(s8 *)((u8 *)(temp_a1_4) + 0)), ((temp_a1_5 < 5) != 0)) || (temp_a1_5 == 8))) {
                        func_00139648(var_s0, 1, temp_a2_4, temp_a3);
                    } else {
                        func_00139648(var_s0, 0, temp_a2_4, temp_a3);
                    }
                    func_00139E18(0x42);
                }
                switch (var_s0) {                   
                case 2:                             
                case 5:                             
                case 7:                             
                case 10:                            
                case 12:                            
                case 13:                            
                    temp_a3_2 = *(void **)0x1703A0;
                    (*(s32 *)((u8 *)(temp_a3_2) + 0x78)) = 1;
                    (*(s32 *)((u8 *)(temp_a3_2) + 0x84)) = 0;
                    (*(s32 *)((u8 *)(temp_a3_2) + 0x88)) = 0;
                    (*(void **)((u8 *)(temp_a3_2) + 0x7C)) = (void *) (((*(s32 *)((u8 *)((*(void **)((u8 *)(temp_a3_2) + 0x18))) + 0x58)) * 0x254) + &D_00161B98);
                    if (var_s0 == 7) {
                        (*(s32 *)((u8 *)(temp_a3_2) + 0x8C)) = 1;
                    } else {
                        (*(s32 *)((u8 *)(temp_a3_2) + 0x8C)) = 0;
                    }
                    break;
                }
                break;
            }
            break;
        case 0x26:                                  
            temp_v0_9 = func_00143570(temp_a0);
            switch (temp_v0_9) {                    
            case -1:                                
                func_00139E18(0x10);
                return;
            case 1:                                 
                temp_v0_10 = *(void **)0x1703A0;
                if ((D_00164F73 & 0xF) || ((*(s32 *)((u8 *)((*(void **)((u8 *)(temp_v0_10) + 0x18))) + 0x1E8)) != 0)) {
                    func_0015A8C0((*(void **)((u8 *)(temp_v0_10) + 0x18)));
                    func_00139E18(0);
                    return;
                }
                func_00139E18(0x10);
                return;
            }
            break;
        case 0x40:                                  
        case 0x41:                                  
            func_00139C10(temp_a0);
            if (D_00161818 & 2) {
                SePlay(3, 0);
                func_00139E18(0x10);
                return;
            }
            if (D_00161818 & 4) {
                SePlay(2, 0);
                temp_a0_11 = *(void **)0x1703A0;
                temp_a0_12 = (*(void **)((u8 *)(temp_a0_11) + 0x18));
                if ((*(s32 *)((u8 *)(temp_a0_11) + 0)) == 0x40) {
                    func_0011A2C8(temp_a0_12, 0x85);
                } else {
                    func_0011A2C8(temp_a0_12, 0x86);
                }
                temp_a0_13 = *(*(s32 **)((u8 *)((*(void **)((u8 *)(*(void **)0x1703A0) + 0x18))) + 0x120));
                if (temp_a0_13 == 3) {
                    D_001656D0 += (2.0f * ((f32) (*(s32 (**)())0x101970)(temp_a0_13, 3) * 0.000030517578f)) + 1.0f;
                }
                func_00139E18(0);
                return;
            }
            break;
        case 0x43:                                  
            func_00139C10(temp_a0);
            if (D_00161818 & 2) {
                SePlay(3, 0);
                (*(s32 *)((u8 *)(*(void **)0x1703A0) + 0x3C)) = 2;
                func_00139E18(0x23);
                return;
            }
            if (D_00161818 & 4) {
                SePlay(2, 0);
                temp_a0_14 = (*(void **)((u8 *)(*(void **)0x1703A0) + 0x18));
                if ((*(s32 *)((u8 *)(temp_a0_14) + 0x78)) >= 0x3D) {
                    func_0011A2C8(temp_a0_14, 0xA1);
                } else {
                    func_0011A2C8(temp_a0_14, 0xA0);
                }
                func_00139E18(0);
                return;
            }
            break;
        case 0x42:                                  
            func_00139C10(temp_a0);
            if (D_00161818 & 2) {
                SePlay(3, 0);
                (*(s32 *)((u8 *)(*(void **)0x1703A0) + 0x3C)) = 2;
                func_00139E18(0x22);
                return;
            }
            if (D_00161818 & 4) {
                SePlay(2, 0);
                func_0011A2C8((*(void **)((u8 *)(*(void **)0x1703A0) + 0x18)), 0xA3);
                func_00139E18(0);
                return;
            }
            break;
        case 0x45:                                  
            temp_a0_15 = *(void **)0x1703A0;
            temp_v0_11 = (*(s32 *)((u8 *)(temp_a0_15) + 4)) + 1;
            (*(s32 *)((u8 *)(temp_a0_15) + 4)) = temp_v0_11;
            if (temp_v0_11 >= 0x30) {
                (*(s32 *)((u8 *)(temp_a0_15) + 4)) = 0;
            }
            if ((*(s32 *)((u8 *)(&D_00161808) + 0x10)) & 0x40) {
                SePlay(1, 0);
                temp_v1_12 = *(void **)0x1703A0;
                temp_v0_12 = (*(s32 *)((u8 *)(temp_v1_12) + 0xB8)) - 1;
                (*(s32 *)((u8 *)(temp_v1_12) + 0xB8)) = temp_v0_12;
                if (temp_v0_12 < 0) {
                    (*(s32 *)((u8 *)(temp_v1_12) + 0xB8)) = 4;
                }
                goto block_154;
            }
            if ((*(s32 *)((u8 *)(&D_00161808) + 0x10)) & 0x80) {
                SePlay(1, 0);
                temp_a0_16 = *(void **)0x1703A0;
                temp_v0_13 = (*(s32 *)((u8 *)(temp_a0_16) + 0xB8)) + 1;
                (*(s32 *)((u8 *)(temp_a0_16) + 0xB8)) = temp_v0_13;
                if (temp_v0_13 >= 5) {
                    (*(s32 *)((u8 *)(temp_a0_16) + 0xB8)) = 0;
                }
block_154:
                (*(s32 *)((u8 *)(*(void **)0x1703A0) + 0x3C)) = 0;
            }
            if ((*(s32 *)((u8 *)(&D_00161808) + 0x10)) & 2) {
                SePlay(3, 0);
                func_00139E18(0x10);
                return;
            }
            if ((*(s32 *)((u8 *)(&D_00161808) + 0x10)) & 4) {
                SePlay(2, 0);
                temp_a3_3 = *(void **)0x1703A0;
                temp_a2_5 = (*(void **)((u8 *)(temp_a3_3) + 0x18));
                temp_v1_13 = temp_a3_3 + ((*(s32 *)((u8 *)(temp_a3_3) + 0xB8)) * 8);
                (*(s32 *)((u8 *)(temp_a2_5) + 0xC0)) = 1;
                (*(f32 *)((u8 *)(temp_a2_5) + 0x8C)) = (f32) (*(f32 *)((u8 *)(temp_v1_13) + 0x90));
                (*(f32 *)((u8 *)(temp_a2_5) + 0x94)) = (f32) (*(f32 *)((u8 *)(temp_v1_13) + 0x94));
                temp_a3_4 = (*(s16 *)((u8 *)(((*(*(s32 **)((u8 *)(temp_a2_5) + 0x120)) * 0x50) + D_00161B00)) + -0x2E));
                (*(s32 *)((u8 *)(temp_a2_5) + 0x60)) = (s32) ((*(s32 *)((u8 *)(temp_a2_5) + 0x60)) | 0x10);
                (*(f32 *)((u8 *)(temp_a2_5) + 0xC8)) = (f32) ((f32) temp_a3_4 * 0.0001f);
                func_0011A2C8(temp_a2_5, 0x80, temp_a2_5, temp_a3_4);
                func_00139E18(0);
                return;
            }
            break;
        }
    }
}
