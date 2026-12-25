#include "common.h"

extern s8 D_0010ACA0;
extern f32 D_0010ACA4;
extern f32 D_0010ACA8;

void func_001085E0(void) {
}

void func_001085E8(s8 arg0, f32 fparg0) {
    short new_var;
    D_0010ACA0 = arg0;
    D_0010ACA4 = fparg0;
    new_var = -1;
    if (arg0 == new_var) {
        (*((s32 (**)(s8)) 0x100664))(arg0);
        D_0010ACA0 = 0;
        D_0010ACA8 = 1.0f;
        (*((s32 (**)(s32)) 0x1009A0))(0xFF000000);
        (*((s32 (**)(f32)) 0x100650))(D_0010ACA8);
    }
}
