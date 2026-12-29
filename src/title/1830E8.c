#include "common.h"

void VecRotateQuarterDirSnd(void *arg0) {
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

extern s32 VuVecDot(Vec *a, Vec *b);
extern s32 InvSqrt(s32 x);

void VecNormalizeDirSnd(Vec *v) {
    f32 scale = InvSqrt(VuVecDot(v, v));

    v->x *= scale;
    v->y *= scale;
    v->z *= scale;
}
