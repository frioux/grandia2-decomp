#include "common.h"

extern void EvtScnrInputUpdate(void);
extern void func_001A3E50(s32);
extern s32 D_00237298;
extern u8 gFieldMenuOpen;
extern u16 D_002397EC;
extern void func_00204AE0(s32);

void func_00204B48(void) {
    EvtScnrInputUpdate();
}

void func_00204B50(void) {
}

void func_00204B58(void) {
}

void func_00204B60(void) {
    gFieldMenuOpen = 1;
    D_00237298 = 1;
    D_002397EC = 0xE000;
    (*((s32 (**)(s32, s32, s32, s32)) 0x100250))(0, 0, 0, 0);
    func_001A3E50(1);
}

void func_00204BB8(s32 arg0) {
    gFieldMenuOpen = 1;
    D_00237298 = 1;
    D_002397EC = 0xE800;
    func_00204B50();
    func_00204AE0(arg0);
}
