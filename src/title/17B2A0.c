#include "common.h"

extern void func_0017A6F8(s32);
extern void func_0017ACC0(s32);
extern void func_0017B9B8();
extern void func_0017BDC8(s32);
extern void func_001826E0();
extern s32 D_00187C78;
extern s32 D_00187CB8;

void func_0017B2A0(void) {
    D_00187CB8 = 1;
    func_001826E0();
    func_0017B9B8();
    func_0017BDC8(0);
    func_0017ACC0(0);
    (*(s32 (**)(s32, s32, s32, s32))0x100250)(0, 0, 0, 0);
    func_0017A6F8(D_00187C78);
}

extern s8 D_00187C18;
extern s32 D_00187C1C;
extern u8 D_00187C20;
extern void func_0017A760(s32 x);
extern s32 func_00179CD8(s32 mode);

void func_0017B300(void) {
    func_0017A760(D_00187C78);
    if (D_00187C18 != -1) {
        D_00187C1C = 1;
        D_00187CB8 = 0;
        D_00187C20 = 6;
        func_00179CD8(1);
    } else {
        D_00187C20 |= 0xF0;
    }
}
