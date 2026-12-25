#include "common.h"

typedef struct {
    f32 x, y, z;
} Vec;
extern f32 func_0025D588(f32);

void func_0025D920(Vec *v) {
    f32 z = v->z;
    f32 x = v->x;
    f32 y = v->y;
    f32 scale = 1.0f / func_0025D588(x * x + y * y + z * z);

    v->z = z * scale;
    v->x = x * scale;
    v->y = y * scale;
}

