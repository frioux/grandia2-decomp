#include "common.h"

extern void MsgTick();
extern void func_0019D180();
extern void func_001C60A0();
extern void func_001E3B18();
extern void func_001F2BE8();
extern void FldMoveCmdGlobalUpdate();
extern s32 D_00239424;
extern u8 D_002397E8;
extern u8 gFieldShopOpen;

void FieldStateMap1000(void) {
    FldMoveCmdGlobalUpdate();
    func_001C60A0();
    func_001F2BE8();
    func_001E3B18();
    func_0019D180();
    if ((gFieldShopOpen == 0) && (D_002397E8 != 2)) {
        MsgTick(2);
    }
    D_00239424 += 1;
}

typedef struct {
    u8 pad0[8];
    u32 held;
    u32 down;
    u32 pressed;
} Pad;
extern void MsgBoxesClose(void);
extern void MsgClose(void);
extern void MsgPlaySound(s32);
extern s32 func_00192360(s32);
extern void func_0019AB38(u8 *);
extern void func_001A3E50(s32);
extern void func_001AAC68(void);
extern void func_001C27C8(void);
extern void func_001DA7D0(void);
extern void FieldPlayFrame(void);
extern void func_001F9DC0(void);
extern void func_001FA970(void);
extern s32 func_002074E8(void);
extern s32 FieldGetState(void);
extern s32 func_00207658(s32, s32);
extern s32 func_002076D0(s32);
extern void func_00213B68(void);
extern void func_00222518(f32 *, f32 *);
extern Pad *gFieldPad;
extern u16 D_00236CC0;
extern u8 D_00237168[];
extern u8 gFieldMenuOpen;
extern u16 D_002397EC;
extern u32 D_002397F4;
extern s8 D_002397FD;
extern u8 D_0023980B;
extern s32 D_00239E94;
extern s32 D_00239E98;
extern s32 D_00239E9C;
extern u8 D_00239ECC;

/* state 2: a frame of walking about, with the field menu and the shop */
s32 FieldStatePlay(void) {
    f32 x, y;
    s32 start;
    s32 moved;
    s32 before;

    start = (*(s32 (**)(void)) 0x101828)();
    D_0023980B = 0;
    D_0023980B |= (~func_00207658(0x18, 0xC0) >> 5) & 6;
    if (gFieldMenuOpen == 0) {
        /* the loop matches the disc's padding after the branch */
        do {
            D_002397F4 = 0;
            if (func_002074E8() == 1 || func_00192360(0x8F0) == 1) {
                D_002397F4 |= 3;
            }
        } while (0);
        D_002397F4 |= func_002076D0(0);
        if (D_002397FD == 1) {
            if (gFieldPad->held & 0x400) {
                D_002397F4 |= 1;
            }
            func_00213B68();
        }
    }
    D_00239ECC = 0;
    if (gFieldMenuOpen == 0) {
        if (D_002397FD == 0) {
            FieldPlayFrame();
        } else {
            func_001F9DC0();
        }
    }
    moved = (*(s32 (**)(void)) 0x101828)();
    if (gFieldPad->pressed & 8) {
        if (!(D_002397FD == 1 && (gFieldPad->held & 0x208) == 0x208) && func_00192360(0x8F0) == 0) {
            if (gFieldMenuOpen != 0) {
                goto menu;
            }
            if (D_00236CC0 != 0xFFFF) {
                if ((D_00236CC0 & 0xF000) != 0xE000) {
                    goto open;
                }
                MsgBoxesClose();
                MsgClose();
            }
            func_00222518(&x, &y);
            {
                s32 state = FieldGetState();

                if (func_00192360(0x8F3) == 0 && func_00192360(0x8C5) == 0 && state == 2 && y == 0.0f) {
                    if (func_00192360(0x8F9) != 0) {
                        MsgPlaySound(4);
                    } else {
                        gFieldMenuOpen = 1;
                        D_002397EC = 0xFFFF;
                        func_001A3E50(1);
                        MsgPlaySound(2);
                    }
                }
            }
        }
    }
open:
    if (gFieldMenuOpen != 0) {
    menu:
        func_001AAC68();
    } else if (gFieldShopOpen != 0) {
        func_001C27C8();
    }
    func_0019AB38(D_00237168);
    D_00239E9C = (*(s32 (**)(s32, s32)) 0x1017FC)(moved, (*(s32 (**)(void)) 0x101828)());
    before = (*(s32 (**)(void)) 0x101828)();
    D_00239E98 = (*(s32 (**)(s32, s32)) 0x1017FC)(start, before);
    if (gFieldMenuOpen < 2 && gFieldShopOpen < 2) {
        func_001FA970();
    }
    func_001DA7D0();
    D_00239E94 = (*(s32 (**)(s32, s32)) 0x1017FC)(before, (*(s32 (**)(void)) 0x101828)());
    return 0;
}
