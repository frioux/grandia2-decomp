#include "common.h"

extern void func_0015F4B0(void);
extern void func_0015F638(f32, f32, f32);
extern s32 D_0016C1E8;
extern s32 D_0016C1F8;

void func_0015F6B8(void) {
    func_0015F4B0();
}

void func_0015F6C0(void) {
    (*(void (**)(void))0x10093C)();
}

void func_0015F6E8(f32 fparg0, f32 fparg1, f32 fparg2) {
    (*(s32 (**)(s32 *))0x103E40)(&D_0016C1E8);
    func_0015F638(fparg0, fparg1, fparg2);
}

void func_0015F740(void) {
    (*(s32 (**)(s32 *))0x103E40)(&D_0016C1F8);
}
