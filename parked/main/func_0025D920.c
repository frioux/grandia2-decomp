/* score 105: the disc copies the result (mov.s $f2,$f0) before the divide */
#include "common.h"

typedef struct {
    f32 x, y, z;
} Vec;
extern f32 func_0025D588(f32);

static __inline__ f32 norm(f32 x, f32 y, f32 z) {
    return func_0025D588(x * x + y * y + z * z);
}

void func_0025D920(Vec *v) {
    f32 x = v->x;
    f32 y = v->y;
    f32 z = v->z;
    f32 scale = 1.0f / norm(x, y, z);

    v->x = x * scale;
    v->y = y * scale;
    v->z = z * scale;
}
