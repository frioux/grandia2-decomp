#include "common.h"

void func_00232050(void *arg0, f32 fparg0, f32 fparg1, f32 fparg2) {
    *((f32 *) (((u8 *) arg0) + 0)) = fparg0;
    *((f32 *) (((u8 *) arg0) + 4)) = fparg1;
    *((f32 *) (((u8 *) arg0) + 8)) = fparg2;
}

void func_00232060(u8 *arg0, u8 arg1, u8 arg2, u8 arg3, u8 arg4) {
    arg0[3] = arg1;
    arg0[2] = arg3;
    arg0[1] = arg2;
    arg0[0] = arg4;
}
