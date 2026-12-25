#include "common.h"

extern u8 D_00239802;
extern s32 D_00239E60;
extern s32 D_00239E68;

void func_001F9010(void) {
    (*(void (**)(s32)) 0x100594)(4);
    (*(void (**)(u32, s32)) 0x10097C)(0xFDFFFFFF, 0);
    (*(void (**)(s32, s32, s32)) 0x100954)(0, 0, 0);
    (*(void (**)(s32)) 0x100958)(0);
    D_00239802 = 0;
    D_00239E60 = D_00239E68;
}
