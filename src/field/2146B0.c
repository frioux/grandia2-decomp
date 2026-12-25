#include "common.h"

extern void func_002144A8(void);
extern void func_00214630(f32, f32, f32);
extern s32 D_002450E0;
extern s32 D_002450F0;

void func_002146B0(void) {
    func_002144A8();
}

void func_002146B8(void) {
    (*(void (**)(void))0x10093C)();
}

void func_002146E0(f32 fparg0, f32 fparg1, f32 fparg2) {
    (*(s32 (**)(s32 *))0x103E40)(&D_002450E0);
    func_00214630(fparg0, fparg1, fparg2);
}

void func_00214738(void) {
    (*(s32 (**)(s32 *))0x103E40)(&D_002450F0);
}
