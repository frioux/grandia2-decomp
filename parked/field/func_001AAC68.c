/* PARKED at score 7125: which address halves and locals get saved registers differs. */
#include "common.h"

typedef struct  {
    u8 pad0[8];
    u32 held;
    u32 unkC;
    u32 pressed;
} DebugPad;
extern DebugPad *gFieldPad;
extern s32 gDebugPage;

inline static u64 DebugFlagBit(u64 v, s32 n) {
    return (v >> n) & 1;
}
extern s8 D_00236B7C;
extern u16 D_00236CC0;
extern s32 D_00236DC8;
extern u32 D_002373E4;
extern f32 D_0023796C;
extern u16 D_002397EC;
extern s8 D_002397FD;
extern s32 D_00239890;
extern u8 gFieldMenuOpen;
extern s8 D_00246810;

void MsgPlaySound(s32 sound);
void MsgTick(void);
s32 ScriptVarRead(s32 width, s32 var);
s32 DebugGetMode(void);
void func_00188B48(void);
void func_00188BF8(void);
void func_00188C38(void);
s32 ScriptFlagTest(s32 flag);
void SndRestoreEmitters(void);
s32 func_001A1880(void);
s32 func_001A1CC8(void);
void MenuSetupScreenLabels(void);
void func_001A3E50(s32 a);
void func_001A58F0(void);
void func_001A5ED8(void);
void func_001A6A30(void);
void func_001A7160(void);
void func_001A7450(void);
void func_001A8070(void);
void func_001A8248(void);
void func_001A8930(void);
void func_001A8FD8(void);
void func_001A94F8(void);
void func_001AA3C8(void);
void func_001AA908(void);
void func_001ACFB8(void);
void func_001B1760(void);
void func_001B4948(void);
void func_001B6778(void);
void func_001B6A58(void);
void func_001B8AF0();
void func_001BB568(void);
void func_001BB850(s32 *value);
void func_001BD3F0(s32 a, s32 b, s32 c);
s32 func_001BFE08(void);
void func_001C0000(s32 a, s32 b, s32 c);
s32 func_001C0690(void);
void func_001C72D0(s32 a);
void func_001F7510(void);
void func_00204B60(s32 a);
void func_00221FF0(void);
s32 func_002220D8(void);
void func_00222518(f32 *a, f32 *b);

void func_001AAC68(void) {
    s32 state = D_002397EC;
    s32 held = gFieldPad->held;
    s32 pressed = gFieldPad->pressed;
    f32 time;
    f32 fade;
    u8 open;
    (*((void (**)(s32)) 0x100A68))(0);
    (*((void (**)(s32, s32)) 0x100588))(0, 8);
    (*((void (**)(s32, s32)) 0x100588))(1, 6);
    func_001F7510();
    func_00221FF0();
    func_00222518(&time, &fade);
    if (func_002220D8() != 0) {
        (*((void (**)(void)) 0x10066C))();
    }
    open = gFieldMenuOpen;
    if (open == 1) {
        s32 r = func_001A1880();
        if ((fade == 1.0f) && (r == open)) {
            func_001A3E50(0);
            gFieldMenuOpen = 2;
            D_00246810 = 0;
        }
        if (func_002220D8() != 0) {
            (*((void (**)(void)) 0x100670))();
        }
    } else
        if (open == 3) {
        if (fade == 1.0f) {
            if (func_001A1CC8() != 0) {
                (*((void (**)(s32, s32)) 0x100684))(D_00239890, 0x200);
                func_001A3E50(0);
                gFieldMenuOpen = 0;
                D_002397EC = 0xFFFF;
                if (ScriptFlagTest(0x8DF) == 0) {
                    SndRestoreEmitters();
                }
            }
        } else {
            func_001B6A58();
            func_001B6778();
            func_001B8AF0();
        }
        if (func_002220D8() != 0) {
            (*((void (**)(void)) 0x100670))();
        }
    } else {
        if (((open != 1) && (D_00236CC0 != 0xFFFF)) && (ScriptVarRead(0, 0x11C) != 0)) {
            MsgTick();
        }
        if (gFieldMenuOpen == 0x63) {
            func_001B6A58();
            func_001B8AF0();
            MenuSetupScreenLabels();
            func_001ACFB8();
            gFieldMenuOpen = 2;
            return;
        }
        if (ScriptVarRead(0, 0x11C) != 0) {
            func_001BB568();
        }
        if (D_00236DC8 != 0) {
            func_001BB850(&D_00236DC8);
        }
        if (D_00246810 != 0) {
            D_00246810 = 0;
            func_001ACFB8();
            func_001B6A58();
            func_001B8AF0();
            do {
                if ((D_002397EC & 0xF000) == 0xE000) {
                    func_001B6778();
                }
            }
            while (0);
            if (D_002397EC == 0x4000) {
                func_001B1760();
            }
            if (D_002397EC == 0x6000) {
                func_001B4948();
            }
        } else
            if (D_002373E4 & 4) {
            D_002373E4 &= ~4;
            func_001B6A58();
            func_001B8AF0();
            if ((D_002397EC & 0xF000) == 0x4000) {
                func_001A8070();
            }
        } else {
            if ((DebugGetMode() != 0) && (D_00236B7C != 0)) {
                func_00188B48();
                func_00188C38();
                func_00188BF8();
                func_001B8AF0();
            } else {
                if ((D_002397EC & 0xF000) != 0xE000) {
                    func_001C72D0(0);
                }
                func_001AA908();
                if (fade == 0.0f) {
                    switch (D_002397EC) {
                        case 0xFFFF:
                            func_001C0690();
                            if ((!(D_0023796C < 160.0f)) && (fade == 0.0f)) {
                            if (gFieldPad->pressed & 4) {
                                gFieldMenuOpen = 0x63;
                                func_001BFE08();
                                switch (D_002397EC & 0xF000) {
                                    case 0x1000:
                                    case 0x2000:
                                    case 0x3000:
                                    case 0x5000:
                                        func_001C0000(0, 2, 1);
                                        break;
                                    case 0x6000:
                                        func_001C0000(0, 2, 1);
                                        break;
                                }
                                func_001B6A58();
                                func_001B8AF0();
                                goto restore;
                            }
                            if (gFieldPad->pressed & 2) {
                                do {
                                }
                                while (0);
                                func_001BD3F0(4, 0x12, 1);
                                func_001A3E50(1);
                                MsgPlaySound(3);
                                gFieldMenuOpen = 3;
                                gFieldPad->held = 0;
                                gFieldPad->pressed = 0;
                            }
                            if (((DebugGetMode() != 0) && (D_002397FD != 0)) && ((gFieldPad->held & 0x30000) == 0x30000)) {
                                func_001A3E50(1);
                                if (gFieldPad->held & 0x200) {
                                    func_00204B60(0);
                                }
                            }
                        }
                            break;
                        case 0:
                        case 0x100:
                        case 0x110:
                        case 0x120:
                        case 0x130:
                            func_001A58F0();
                            break;
                        case 0x1000:
                        case 0x1100:
                        case 0x1110:
                        case 0x1120:
                            func_001A5ED8();
                            break;
                        case 0x2000:
                        case 0x2100:
                        case 0x2200:
                            func_001A6A30();
                            break;
                        case 0x3000:
                        case 0x3100:
                        case 0x3110:
                            func_001A7160();
                            break;
                        case 0x4000:
                        case 0x4010:
                        case 0x4100:
                        case 0x4110:
                        case 0x4200:
                        case 0x4210:
                            func_001A7450();
                            break;
                        case 0x5000:
                        case 0x5100:
                        case 0x5200:
                            func_001A8248();
                            break;
                        case 0x6000:
                        case 0x6110:
                        case 0x6200:
                            func_001A8930();
                            break;
                        case 0x7000:
                            func_001A8FD8();
                            break;
                        case 0xE000:
                        case 0xE001:
                        case 0xE002:
                        case 0xE003:
                        case 0xE010:
                        case 0xE011:
                        case 0xE020:
                            if (fade == 0.0f) {
                            func_001A94F8();
                        }
                            break;
                        case 0xE800:
                        case 0xE810:
                            if (fade == 0.0f) {
                            func_001AA3C8();
                        }
                            break;
                    }
                }
                if (D_002397EC != state) {
                    func_001B6A58();
                    func_001B8AF0();
                    D_00246810 = 1;
                    D_002373E4 = 0;
                    if ((D_002397EC & 0xF000) == 0xE000) {
                        func_001B6778();
                    }
                    func_001C72D0(1);
                } else
                    if (D_002373E4 & 8) {
                    D_002373E4 = (D_002373E4 & (~8)) | 4;
                    func_001B6A58();
                    func_001B8AF0(held);
                } else {
                    func_001B6A58();
                    func_001B6778();
                    func_001B8AF0();
                    if (func_002220D8() != 0) {
                        (*((void (**)(void)) 0x100670))();
                    }
                }
            }
            restore:
            gFieldPad->held = held;
            gFieldPad->pressed = pressed;
        }
    }
}
