#include "common.h"

extern void func_00185D58(f32, f32, f32);
extern s32 D_0018EE98;
extern s32 D_0018EEA8;

void func_00185DE0(void) {
    (*(void (**)(void))0x10093C)();
}

void func_00185E08(f32 fparg0, f32 fparg1, f32 fparg2) {
    (*(s32 (**)(s32 *))0x103E40)(&D_0018EE98);
    func_00185D58(fparg0, fparg1, fparg2);
}

void func_00185E60(void) {
    (*(s32 (**)(s32 *))0x103E40)(&D_0018EEA8);
}
