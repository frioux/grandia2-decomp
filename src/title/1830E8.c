#include "common.h"

void func_001830E8(void *arg0) {
    f32 temp_f0;

    temp_f0 = -*(f32 *)((u8 *)(arg0) + 8);
    *(f32 *)((u8 *)(arg0) + 8) = (f32) *(f32 *)((u8 *)(arg0) + 0);
    *(f32 *)((u8 *)(arg0) + 0) = temp_f0;
}

typedef struct {
    f32 x;
    f32 y;
    f32 z;
} Vec;

extern s32 func_00185E88(Vec *a, Vec *b);
extern s32 func_00185F48(s32 x);

void func_00183100(Vec *v) {
    f32 scale = func_00185F48(func_00185E88(v, v));

    v->x *= scale;
    v->y *= scale;
    v->z *= scale;
}
