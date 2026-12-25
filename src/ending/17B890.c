#include "common.h"

extern f32 func_0017DE10(f32 *, f32 *);
extern f32 func_0017DF20(f32);

void func_0017B890(void *arg0) {
    f32 temp_f0;

    temp_f0 = -*(f32 *)((u8 *)(arg0) + 8);
    *(f32 *)((u8 *)(arg0) + 8) = (f32) *(f32 *)((u8 *)(arg0) + 0);
    *(f32 *)((u8 *)(arg0) + 0) = temp_f0;
}

void func_0017B8A8(f32 *v) {
    f32 s = func_0017DF20(func_0017DE10(v, v));

    v[0] *= s;
    v[1] *= s;
    v[2] *= s;
}
