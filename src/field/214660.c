#include "common.h"
#include "battle.h"

extern void FieldMatrixTranslate(f32 *);
extern void func_0015F4B0(s32, s32, s32);

void func_00214660(f32 x, f32 y, f32 z) {
    f32 v[4];

    v[0] = x;
    v[1] = y;
    v[2] = z;
    v[3] = 1.0f;
    FieldMatrixTranslate(v);
}
