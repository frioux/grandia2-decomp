#include "common.h"

extern void func_0017DB58(void);
extern void func_0017DCE0(f32, f32, f32);
extern s32 D_001830A0;
extern s32 D_001830B0;

void func_0017DD60(void) {
    func_0017DB58();
}

void func_0017DD68(void) {
    (*(void (**)(void))0x10093C)();
}

void func_0017DD90(f32 fparg0, f32 fparg1, f32 fparg2) {
    (*(s32 (**)(s32 *))0x103E40)(&D_001830A0);
    func_0017DCE0(fparg0, fparg1, fparg2);
}

void func_0017DDE8(void) {
    (*(s32 (**)(s32 *))0x103E40)(&D_001830B0);
}
