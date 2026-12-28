/* score 27360 - compiling draft, structure and types not yet matched */
#include "common.h"

extern u8 *D_002390EC;
extern s32 D_0023AD50;
extern s32 D_0023AD54;
extern s32 D_0023AD58;
extern s32 D_0023ADD0;
extern s32 *D_0023AE64;
extern s64 D_00244F38;
extern s64 D_00244F40;
extern s64 D_00244F48;
extern s64 D_00244F50;
extern s64 D_00244F58;
extern s64 D_00244F60;
extern s32 D_249078;
extern s32 D_2490A0;
extern s32 D_2490C8;
extern s32 D_2490F0;
extern s32 D_249118;
extern s32 D_249140;
extern s32 D_249168;
extern s32 D_249190;
extern s32 D_2491B8;
extern s32 D_2491E0;
extern s32 D_249208;
extern s32 D_249230;
extern s32 D_249258;
extern s32 D_249278;
extern s8 D_002397FE;
extern s32 D_0023AE68;
extern s32 func_001F33D8();
extern s16 func_001F7CB0();
extern u8 * func_001FCDD8();
extern s16 func_001FCDE8();
extern f32 CamScrArgFloat();
extern void CamScrSetMove();
extern void CamScrSetPos();
extern void CamScrSetTurn();
extern void CamScrSetClip();
extern void CamScrMoveInterpStart();
extern void CamScrTurnInterpStart();
extern void CamScrZoomInterpStart();
extern void CamScrPosInterpStart();
extern void CamScrPersInterpStart();
extern void CamScrLengthInterpStart();
extern f32 CamScrInterpStep();
extern void CamSetFov();
extern void CamScrPathStart();
extern void CamScrReset();
extern void CamLockSet();

u32 CamScrExec(u32 arg0, u8 *arg1, s32 *arg2) {
    f32 temp_f20;
    f32 temp_f20_2;
    f32 var_f0;
    f32 var_f0_2;
    f32 var_f0_3;
    f32 var_f20;
    f32 var_f20_2;
    f32 var_f20_3;
    s16 temp_s0;
    s16 temp_v0_4;
    s16 temp_v0_5;
    s32 *temp_s0_2;
    s32 *var_v0;
    s32 temp_a0;
    s32 temp_v0;
    s32 temp_v1;
    s32 temp_v1_2;
    s32 temp_v1_3;
    s32 temp_v1_4;
    s32 var_a0;
    s32 var_a0_2;
    double var_v0_3;
    double var_v0_4;
    double var_v0_5;
    s64 temp_s0_3;
    s64 temp_s0_4;
    s64 temp_s0_5;
    u16 temp_v0_2;
    u16 var_v0_2;
    u32 var_s6;
    u8 *temp_v0_3;
    u8 *temp_a0_2;
    u8 *temp_a0_3;
    u8 *temp_a0_4;
    u8 *temp_a0_5;

    var_s6 = 2;
    switch (arg0) {                                 
    case 1:                                         
        D_0023AE64 = arg2;
        CamScrReset((u16 *) arg1);
    default:                                        
block_6:
        if (D_0023AE68 & 1) {
            D_0023AE64 = &D_0023AD54;
            D_0023AD50 = 0;
        }
        if (D_0023AD50 == 0) {
loop_13:
            temp_v1 = (*(s32 *)((u8 *)(D_0023AE64) + 0));
            switch (temp_v1) {                      
            case 0x1FFFE:                           
                D_0023AD50 = 0;
                var_s6 = 0;
                D_0023AE68 &= ~0xFF;
                break;
            case 0x1FFFF:                           
                temp_s0 = func_001FCDE8();
                temp_v1_2 = (*(s32 *)((u8 *)(func_001FCDD8()) + 4));
                if (temp_v1_2 & 1) {
                    if (temp_v1_2 & 8) {
                        D_002397FE = 1;
                    }
                } else if (temp_s0 != 1) {
                    D_002397FE = 1;
                }
                CamLockSet(0, 0);
                var_s6 = 0;
                CamLockSet(1, 0);
                D_0023AD50 = 0;
                D_0023AE68 &= ~0xFF;
                (*(u16 *)((u8 *)(arg1) + 0)) = (u16) ((*(u16 *)((u8 *)(arg1) + 0)) | 8);
                break;
            case 0x10011:                           
                CamScrSetMove(arg1, 0, (*(s32 *)((u8 *)(D_0023AE64) + 4)));
                CamScrSetMove(arg1, 1, (*(s32 *)((u8 *)(D_0023AE64) + 8)));
                CamScrSetMove(arg1, 2, (*(s32 *)((u8 *)(D_0023AE64) + 0xC)));
block_29:
                D_0023AE64 += 0x10;
block_125:
                if (D_0023AD50 == 0) {
                    goto loop_13;
                }
                break;
            case 0x10012:                           
                CamScrSetPos(arg1, 0, (*(s32 *)((u8 *)(D_0023AE64) + 4)));
                CamScrSetPos(arg1, 1, (*(s32 *)((u8 *)(D_0023AE64) + 8)));
                CamScrSetPos(arg1, 2, (*(s32 *)((u8 *)(D_0023AE64) + 0xC)));
                goto block_29;
            case 0x10013:                           
                CamScrSetTurn(arg1, 0, (*(s32 *)((u8 *)(D_0023AE64) + 4)));
                CamScrSetTurn(arg1, 1, (*(s32 *)((u8 *)(D_0023AE64) + 8)));
                CamScrSetTurn(arg1, 2, (*(s32 *)((u8 *)(D_0023AE64) + 0xC)));
                goto block_29;
            case 0x10014:                           
                CamScrSetClip(arg1, 0, (*(s32 *)((u8 *)(D_0023AE64) + 4)));
                CamScrSetClip(arg1, 1, (*(s32 *)((u8 *)(D_0023AE64) + 8)));
                CamScrSetClip(arg1, 2, (*(s32 *)((u8 *)(D_0023AE64) + 0xC)));
                goto block_29;
            case 0x10015:                           
                temp_a0 = (*(s32 *)((u8 *)(D_0023AE64) + 4));
                if (temp_a0 == 0x7FFFFFFB) {
                    var_f0 = *(f32 *)0x248FF4;
                } else if (temp_a0 == 0x7FFFFFFA) {
                    var_f0 = *(f32 *)0x249064;
                } else {
                    var_f0 = CamScrArgFloat(temp_a0);
                }
                (*(f32 *)((u8 *)(arg1) + 0x5C)) = var_f0;
block_118:
                D_0023AE64 += 8;
                goto block_125;
            case 0x10021:                           
                temp_v0 = (*(s32 *)((u8 *)(D_0023AE64) + 4));
                D_0023AD50 = temp_v0;
                if (temp_v0 < 0) {
                    D_0023AD50 = 0;
                }
                D_0023AE64 += 8;
                goto block_125;
            case 0x10022:                           
                func_001F33D8(1, 0xF0, (*(s32 *)((u8 *)(D_0023AE64) + 4)));
                D_0023AE64 += 8;
                goto block_125;
            case 0x10023:                           
                func_001F7CB0(D_0023AE64 + 4, (f32) (*(s32 *)((u8 *)(D_0023AE64) + 0x14)), (f32) (*(s32 *)((u8 *)(D_0023AE64) + 0x10)));
                D_0023AE64 += 0x18;
                goto block_125;
            default:                                
                temp_v1_3 = (*(s32 *)((u8 *)(D_0023AE64) + 0));
                switch (temp_v1_3) {                
                case 0x10025:                       
                    temp_s0_2 = D_0023AE64 + 4;
                    temp_f20 = CamScrArgFloat((*(s32 *)((u8 *)(D_0023AE64) + 0x14)));
                    func_001F7CB0(temp_s0_2, temp_f20, CamScrArgFloat((*(s32 *)((u8 *)(D_0023AE64) + 0x10))));
                    D_0023AE64 += 0x18;
                    goto block_125;
                case 0x10024:                       
                    if (!(D_0023AE68 & 2)) {
                        var_s6 = 3;
                    }
                    D_0023AE64 += 4;
                    break;
                case 0x10043:                       
                    CamScrPersInterpStart(&D_249208, D_0023AE64, arg1);
                    var_v0 = D_0023AE64 + 0x18;
block_124:
                    D_0023AE64 = var_v0;
                    goto block_125;
                case 0x10031:                       
                    CamScrMoveInterpStart(&D_249078, 0, D_0023AE64, arg1);
                    var_v0 = D_0023AE64 + 0x18;
                    goto block_124;
                case 0x10032:                       
                    CamScrMoveInterpStart(&D_2490A0, 1, D_0023AE64, arg1);
                    var_v0 = D_0023AE64 + 0x18;
                    goto block_124;
                case 0x10033:                       
                    CamScrMoveInterpStart(&D_2490C8, 2, D_0023AE64, arg1);
                    var_v0 = D_0023AE64 + 0x18;
                    goto block_124;
                case 0x10034:                       
                    CamScrTurnInterpStart(&D_2490F0, 0, D_0023AE64, arg1);
                    var_v0 = D_0023AE64 + 0x1C;
                    goto block_124;
                case 0x10035:                       
                    CamScrTurnInterpStart(&D_249118, 1, D_0023AE64, arg1);
                    var_v0 = D_0023AE64 + 0x1C;
                    goto block_124;
                case 0x10036:                       
                    CamScrTurnInterpStart(&D_249140, 2, D_0023AE64, arg1);
                    var_v0 = D_0023AE64 + 0x1C;
                    goto block_124;
                case 0x10037:                       
                    CamScrZoomInterpStart(&D_249168, D_0023AE64, arg1);
                    var_v0 = D_0023AE64 + 0x18;
                    goto block_124;
                default:                            
                    temp_v1_4 = (*(s32 *)((u8 *)(D_0023AE64) + 0));
                    switch (temp_v1_4) {            
                    case 0x10051:                   
                        CamScrPosInterpStart(&D_249190, 0, D_0023AE64, arg1);
                        var_v0 = D_0023AE64 + 0x18;
                        goto block_124;
                    case 0x10052:                   
                        CamScrPosInterpStart(&D_2491B8, 1, D_0023AE64, arg1);
                        var_v0 = D_0023AE64 + 0x18;
                        goto block_124;
                    case 0x10053:                   
                        CamScrPosInterpStart(&D_2491E0, 2, D_0023AE64, arg1);
                        var_v0 = D_0023AE64 + 0x18;
                        goto block_124;
                    case 0x10054:                   
                        CamScrLengthInterpStart(&D_249230, D_0023AE64, arg1);
                        var_v0 = D_0023AE64 + 0x18;
                        goto block_124;
                    case 0x10061:                   
                        CamScrPathStart(&D_249258, (s16) (*(s32 *)((u8 *)(D_0023AE64) + 4)), (s16 **) D_0023AE64);
                        (*(f32 *)((u8 *)(&D_249258) + 8)) = CamScrArgFloat((*(s32 *)((u8 *)(D_0023AE64) + 8)));
                        (*(f32 *)((u8 *)(&D_249258) + 0xC)) = CamScrArgFloat((*(s32 *)((u8 *)(D_0023AE64) + 0xC)));
                        (*(f32 *)((u8 *)(&D_249258) + 0x10)) = CamScrArgFloat((*(s32 *)((u8 *)(D_0023AE64) + 0x10)));
                        var_v0 = D_0023AE64 + 0x14;
                        goto block_124;
                    case 0x10062:                   
                        CamScrPathStart(&D_249278, (s16) (*(s32 *)((u8 *)(D_0023AE64) + 4)), (s16 **) D_0023AE64);
                        (*(f32 *)((u8 *)(&D_249278) + 8)) = CamScrArgFloat((*(s32 *)((u8 *)(D_0023AE64) + 8)));
                        (*(f32 *)((u8 *)(&D_249278) + 0xC)) = CamScrArgFloat((*(s32 *)((u8 *)(D_0023AE64) + 0xC)));
                        (*(f32 *)((u8 *)(&D_249278) + 0x10)) = CamScrArgFloat((*(s32 *)((u8 *)(D_0023AE64) + 0x10)));
                        var_v0 = D_0023AE64 + 0x14;
                        goto block_124;
                    case 0x10046:                   
                        temp_v0_2 = (*(u16 *)((u8 *)(arg1) + 0));
                        if ((*(s32 *)((u8 *)(D_0023AE64) + 4)) == 0) {
                            var_v0_2 = temp_v0_2 & 0xFFFD;
                        } else {
                            var_v0_2 = temp_v0_2 | 2;
                        }
                        (*(u16 *)((u8 *)(arg1) + 0)) = var_v0_2;
                        goto block_118;
                    case 0x10047:                   
                        if ((*(s32 *)((u8 *)(D_0023AE64) + 4)) == 0) {
                            D_002397FE = 0;
                        } else {
                            D_002397FE = 1;
                        }
                        goto block_118;
                    case 0x10048:                   
                        temp_f20_2 = CamScrArgFloat((*(s32 *)((u8 *)(D_0023AE64) + 4)));
                        temp_v0_3 = func_001FCDD8();
                        (*(f32 *)((u8 *)(temp_v0_3) + 0x14)) = temp_f20_2;
                        (*(f32 *)((u8 *)(temp_v0_3) + 0x10)) = temp_f20_2;
                        var_v0 = D_0023AE64 + 8;
                        goto block_124;
                    default:                        
                        var_v0 = D_0023AE64 + 4;
                        if (temp_v1_4 == 0x10001) {
                            goto block_124;
                        }
                        (*(u16 *)((u8 *)(arg1) + 0)) = 0U;
                        var_s6 = 4;
                        D_0023AD50 = 0;
                        break;
                    }
                    break;
                }
                break;
            }
        }
        if (D_0023AD50 > 0) {
            D_0023AD50 -= 1;
            if ((*(s32 *)((u8 *)(&D_249078) + 0x18)) != 0) {
                (*(f32 *)((u8 *)(arg1) + 0x44)) = CamScrInterpStep(&D_249078);
            }
            if ((*(s32 *)((u8 *)(&D_249078) + 0x40)) != 0) {
                (*(f32 *)((u8 *)(arg1) + 0x48)) = CamScrInterpStep(&D_249078 + 0x28);
            }
            if ((*(s32 *)((u8 *)(&D_249078) + 0x68)) != 0) {
                (*(f32 *)((u8 *)(arg1) + 0x4C)) = CamScrInterpStep(&D_249078 + 0x50);
            }
            if ((*(s32 *)((u8 *)(&D_2490F0) + 0x18)) != 0) {
                temp_s0_3 = D_00244F38;
                var_f20 = CamScrInterpStep(&D_2490F0);
                if (((((double) (var_f20))) >= ((s32) temp_s0_3))) {
                    var_v0_3 = ((((double) (var_f20))) - ((s32) temp_s0_3));
                    goto block_139;
                }
                if (var_f20 < 0.0f) {
                    var_v0_3 = ((((double) (var_f20))) + ((s32) temp_s0_3));
block_139:
                    var_f20 = ((f32) (var_v0_3));
                }
                (*(s32 *)((u8 *)(arg1) + 0x54)) = ((s32) (((((((double) (var_f20))) * ((s32) (0x81E0 << 0x2F)))) / ((s32) D_00244F40))));
            }
            if ((*(s32 *)((u8 *)(&D_2490F0) + 0x40)) != 0) {
                temp_s0_4 = D_00244F48;
                var_f20_2 = CamScrInterpStep(&D_2490F0 + 0x28);
                if (((((double) (var_f20_2))) >= ((s32) temp_s0_4))) {
                    var_v0_4 = ((((double) (var_f20_2))) - ((s32) temp_s0_4));
                    goto block_146;
                }
                if (var_f20_2 < 0.0f) {
                    var_v0_4 = ((((double) (var_f20_2))) + ((s32) temp_s0_4));
block_146:
                    var_f20_2 = ((f32) (var_v0_4));
                }
                (*(s32 *)((u8 *)(arg1) + 0x58)) = ((s32) (((((((double) (var_f20_2))) * ((s32) (0x81E0 << 0x2F)))) / ((s32) D_00244F50))));
            }
            if ((*(s32 *)((u8 *)(&D_2490F0) + 0x68)) != 0) {
                temp_s0_5 = D_00244F58;
                var_f20_3 = CamScrInterpStep(&D_2490F0 + 0x50);
                if (((((double) (var_f20_3))) >= ((s32) temp_s0_5))) {
                    var_v0_5 = ((((double) (var_f20_3))) - ((s32) temp_s0_5));
                    goto block_153;
                }
                if (var_f20_3 < 0.0f) {
                    var_v0_5 = ((((double) (var_f20_3))) + ((s32) temp_s0_5));
block_153:
                    var_f20_3 = ((f32) (var_v0_5));
                }
                (*(s32 *)((u8 *)(arg1) + 0x1C)) = ((s32) (((((((double) (var_f20_3))) * ((s32) (0x81E0 << 0x2F)))) / ((s32) D_00244F60))));
            }
            if ((*(s32 *)((u8 *)(&D_249168) + 0x18)) != 0) {
                (*(f32 *)((u8 *)(arg1) + 0x5C)) = CamScrInterpStep(&D_249168);
            }
            if ((*(s32 *)((u8 *)(&D_249190) + 0x18)) != 0) {
                (*(f32 *)((u8 *)(arg1) + 4)) = CamScrInterpStep(&D_249190);
            }
            if ((*(s32 *)((u8 *)(&D_249190) + 0x40)) != 0) {
                (*(f32 *)((u8 *)(arg1) + 8)) = CamScrInterpStep(&D_249190 + 0x28);
            }
            if ((*(s32 *)((u8 *)(&D_249190) + 0x68)) != 0) {
                (*(f32 *)((u8 *)(arg1) + 0xC)) = CamScrInterpStep(&D_249190 + 0x50);
            }
            if ((*(s32 *)((u8 *)(&D_249208) + 0x18)) != 0) {
                CamSetFov(arg1, CamScrInterpStep(&D_249208));
            }
            if ((*(s32 *)((u8 *)(&D_249230) + 0x18)) != 0) {
                (*(f32 *)((u8 *)(arg1) + 0x50)) = CamScrInterpStep(&D_249230);
            }
            if ((*(s32 *)((u8 *)(&D_249258) + 0x14)) != 0) {
                if ((*(s16 *)((u8 *)(&D_249258) + -0x6DA8)) == 0) {
                    temp_a0_2 = D_002390EC + (((*(s16 *)((u8 *)(&D_249258) + 0x18)) * 4) + ((*(s16 *)((u8 *)(&D_249258) + 2)) * 0x300));
                    (*(f32 *)((u8 *)(arg1) + 0x44)) = (f32) ((*(f32 *)((u8 *)(temp_a0_2) + 0x1B10)) + (*(f32 *)((u8 *)(&D_249258) + 8)));
                    (*(f32 *)((u8 *)(arg1) + 0x48)) = (f32) ((*(f32 *)((u8 *)(temp_a0_2) + 0x1C10)) + (*(f32 *)((u8 *)(&D_249258) + 0xC)));
                    var_f0_2 = (*(f32 *)((u8 *)(temp_a0_2) + 0x1D10));
                } else {
                    temp_a0_3 = D_002390EC + (((*(s16 *)((u8 *)(&D_249258) + 0x18)) * 4) + ((*(s16 *)((u8 *)(&D_249258) + 2)) * 0x1980));
                    (*(f32 *)((u8 *)(arg1) + 0x44)) = (f32) ((*(f32 *)((u8 *)(temp_a0_3) + 0x3310)) + (*(f32 *)((u8 *)(&D_249258) + 8)));
                    (*(f32 *)((u8 *)(arg1) + 0x48)) = (f32) ((*(f32 *)((u8 *)(temp_a0_3) + 0x3B90)) + (*(f32 *)((u8 *)(&D_249258) + 0xC)));
                    var_f0_2 = (*(f32 *)((u8 *)(temp_a0_3) + 0x4410));
                }
                (*(f32 *)((u8 *)(arg1) + 0x4C)) = (f32) (var_f0_2 + (*(f32 *)((u8 *)(&D_249258) + 0x10)));
                temp_v0_4 = (u16) (*(s16 *)((u8 *)(&D_249258) + 0x18)) + 1;
                (*(s16 *)((u8 *)(&D_249258) + 0x18)) = temp_v0_4;
                if (temp_v0_4 >= (*(s32 *)((u8 *)(&D_249258) + 4))) {
                    (*(s32 *)((u8 *)(&D_249258) + 0x14)) = 0;
                    if ((*(s16 *)((u8 *)(&D_249258) + -0x6DA8)) == 0) {
                        var_a0 = 0xFF10;
                    } else {
                        var_a0 = 0xFF20;
                    }
                    *(D_002390EC + var_a0 + ((*(s16 *)((u8 *)(&D_249258) + 2)) * 2)) = 0;
                }
            }
            if ((*(s32 *)((u8 *)(&D_249278) + 0x14)) != 0) {
                if ((*(s16 *)((u8 *)(&D_249258) + -0x6DA8)) == 0) {
                    temp_a0_4 = D_002390EC + (((*(s16 *)((u8 *)(&D_249278) + 0x18)) * 4) + ((*(s16 *)((u8 *)(&D_249278) + 2)) * 0x300));
                    (*(f32 *)((u8 *)(arg1) + 4)) = (f32) ((*(f32 *)((u8 *)(temp_a0_4) + 0x1B10)) + (*(f32 *)((u8 *)(&D_249278) + 8)));
                    (*(f32 *)((u8 *)(arg1) + 8)) = (f32) ((*(f32 *)((u8 *)(temp_a0_4) + 0x1C10)) + (*(f32 *)((u8 *)(&D_249278) + 0xC)));
                    var_f0_3 = (*(f32 *)((u8 *)(temp_a0_4) + 0x1D10));
                } else {
                    temp_a0_5 = D_002390EC + (((*(s16 *)((u8 *)(&D_249278) + 0x18)) * 4) + ((*(s16 *)((u8 *)(&D_249278) + 2)) * 0x1980));
                    (*(f32 *)((u8 *)(arg1) + 4)) = (f32) ((*(f32 *)((u8 *)(temp_a0_5) + 0x3310)) + (*(f32 *)((u8 *)(&D_249278) + 8)));
                    (*(f32 *)((u8 *)(arg1) + 8)) = (f32) ((*(f32 *)((u8 *)(temp_a0_5) + 0x3B90)) + (*(f32 *)((u8 *)(&D_249278) + 0xC)));
                    var_f0_3 = (*(f32 *)((u8 *)(temp_a0_5) + 0x4410));
                }
                (*(f32 *)((u8 *)(arg1) + 0xC)) = (f32) (var_f0_3 + (*(f32 *)((u8 *)(&D_249278) + 0x10)));
                temp_v0_5 = (u16) (*(s16 *)((u8 *)(&D_249278) + 0x18)) + 1;
                (*(s16 *)((u8 *)(&D_249278) + 0x18)) = temp_v0_5;
                if (temp_v0_5 >= (*(s32 *)((u8 *)(&D_249278) + 4))) {
                    (*(s32 *)((u8 *)(&D_249278) + 0x14)) = 0;
                    if ((*(s16 *)((u8 *)(&D_249278) + -0x6D88)) == 0) {
                        var_a0_2 = 0xFF10;
                    } else {
                        var_a0_2 = 0xFF20;
                    }
                    *(D_002390EC + var_a0_2 + ((*(s16 *)((u8 *)(&D_249278) + 2)) * 2)) = 0;
                }
            }
        }
        return var_s6;
    case 0:                                         
    case 3:                                         
    case 4:                                         
        return arg0;
    case 16:                                        
        D_0023AE64 = &D_0023AD58;
        CamScrReset((u16 *) arg1);
        goto block_6;
    case 17:                                        
        D_0023AE64 = &D_0023ADD0;
        CamScrReset((u16 *) arg1);
        goto block_6;
    }
}
