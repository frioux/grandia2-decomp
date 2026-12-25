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
