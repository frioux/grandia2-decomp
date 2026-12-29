#include "common.h"

extern char D_003FBE00[];
extern void scePrintf(char *);

void njCalcTextureSize(void) {
    scePrintf(D_003FBE00);
}

typedef struct {
    f32 m[4][4];
} M;
typedef struct {
    f32 x, y, z;
} Vec;
extern M *njCurrentMatrix;
extern s32 njVectorNormalize;
extern f32 sqrtf(f32);

static inline f32 root(f32 x) {
    f32 r;

    __asm__("sqrt.s %0, %1" : "=f"(r) : "f"(x));
    return r;
}

void njCalcVector(M *m, Vec *in, Vec *out) {
    volatile Vec v;
    f32 x, y, z;

    if (m == 0) {
        m = njCurrentMatrix;
    }
    x = in->x * m->m[0][0] + in->y * m->m[1][0] + in->z * m->m[2][0];
    v.x = x;
    y = in->x * m->m[0][1] + in->y * m->m[1][1] + in->z * m->m[2][1];
    v.y = y;
    z = in->x * m->m[0][2] + in->y * m->m[1][2] + in->z * m->m[2][2];
    out->x = x;
    out->y = y;
    v.z = z;
    out->z = z;
    if (njVectorNormalize != 0) {
        f32 length = sqrtf(out->x * out->x + out->y * out->y + out->z * out->z);

        if (length > 0.0f) {
            f32 scale = 1.0f / length;

            out->x *= scale;
            out->y *= scale;
            out->z *= scale;
        }
    }
}
