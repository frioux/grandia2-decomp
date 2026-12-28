#include "common.h"

extern void func_00222518(f32 *a, f32 *b);
extern void FldMoveCmdGlobalUpdate(void);
extern void func_00221FF0(void);
extern s32 func_001C13A8(void);
extern void func_001A3E50(s32 flag);
extern void func_001C1738(void);
extern void func_001C72D0(s32 arg);
extern void func_001C1790(void);
extern void func_001C2C08(s32 screen);
extern void func_001C3698(u32 preset);
extern void func_001C3388(u32 preset);
extern void func_001C48C8(void);
extern void func_001C4CD8(s32 arg0);
extern void func_001C4D40(void);
extern void func_001C4DA8(void);
extern void func_001C55C8(s32 arg0);
extern void func_001C5630(void);
extern void func_001B8AF0(void);
extern volatile s32 D_002378C0;
extern u8 gFieldShopOpen;
extern s32 D_00239830;

/* one frame of the shop: the steps of opening it, then the screen it is on */
s32 func_001C27C8(void) {
    f32 a;
    f32 b;

    ((void (**)(s32))0x100A68)[0](0);
    ((void (**)(s32, s32))0x100588)[0](0, 8);
    ((void (**)(s32, s32))0x100588)[0](1, 6);
    D_002378C0++;
    func_00222518(&a, &b);
    if (gFieldShopOpen != 1) {
        FldMoveCmdGlobalUpdate();
        func_00221FF0();
    }
    func_00222518(&a, &b);
    if (gFieldShopOpen == 1) {
        if (b == 1.0f && func_001C13A8() == 1) {
            func_001A3E50(0);
            gFieldShopOpen = 2;
        }
        return 0;
    }
    if (gFieldShopOpen == 3 && b == 1.0f) {
        func_001C1738();
        return 1;
    }
    if (gFieldShopOpen == 2) {
        if (D_00239830 != -1) {
            func_001C72D0(0);
        }
        if (b == 0.0f) {
            func_001C1790();
        }
    }
    switch (D_00239830) {
    case -1:
        D_00239830 = 0xA000;
        func_001C2C08(0xA000);
        func_001C3698(0x10);
        func_001C3388(0x10);
        return 1;
    case 0xA000:
        func_001C48C8();
        break;
    case 0xA100:
        func_001C4CD8(0);
        break;
    case 0xA110:
        func_001C4CD8(1);
        break;
    case 0xA120:
        func_001C4D40();
        break;
    case 0xA130:
        func_001C4DA8();
        break;
    case 0xA200:
        func_001C55C8(0);
        break;
    case 0xA210:
        func_001C55C8(1);
        break;
    case 0xA220:
        func_001C5630();
        break;
    }
    func_001B8AF0();
    return 1;
}
