#include "common.h"

extern void func_00232078(u32, s32);

void func_00232138(void) {
    func_00232078(0x8CFFF000, 0x10);
}

extern u8 D_0023BA90[];
extern void func_00216848(s32 *, s32, s32, s32);

void func_00232148(s32 *arg0, s32 arg1, s32 arg2) {
    func_00216848(arg0, 0, arg1, arg2);
    (*(void (**)(u8 *))0x100A98)(D_0023BA90);
    (*(void (**)(u8 *, s32, s32, s32))0x100920)(D_0023BA90, arg0[5], arg0[6], arg0[7]);
    (*(void (**)(u8 *, s32, s32))0x100414)(D_0023BA90, arg2, arg2);
}
