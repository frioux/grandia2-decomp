#include "common.h"

extern void njUnitMatrix(f32 *);
extern f32 cosf(f32);
extern f32 sinf(f32);

void thMtxMakeRotX(f32 *m, s32 angle) {
    f32 a = angle * 6.283184 / 65536.0;

    njUnitMatrix(m);
    m[5] = cosf(a);
    m[9] = -sinf(a);
    m[6] = sinf(a);
    m[10] = cosf(a);
}

void thMtxMakeRotY(f32 *m, s32 angle) {
    f32 a = angle * 6.283184 / 65536.0;

    njUnitMatrix(m);
    m[0] = cosf(a);
    m[8] = sinf(a);
    m[2] = -sinf(a);
    m[10] = cosf(a);
}

void thMtxMakeRotZ(f32 *m, s32 angle) {
    f32 a = angle * 6.283184 / 65536.0;

    njUnitMatrix(m);
    m[0] = cosf(a);
    m[4] = -sinf(a);
    m[1] = sinf(a);
    m[5] = cosf(a);
}

typedef struct  {
    f32 m[4][4];
} M;
extern M *njCurrentMatrix;

typedef struct  {
    f32 w;
    f32 x;
    f32 y;
    f32 z;
} Quat;
extern s64 __extendsfdf2(f32);
extern s64 sqrt(s64);
extern f32 dptofp(s64);
static __inline__ f32 sqrtf_(f32 v) { __extendsfdf2(v); return dptofp(sqrt(__extendsfdf2(v))); }

void thMtxFromQuat(M *m, Quat *q) {
    f32 w;
    f32 x;
    f32 y;
    f32 z;
    f32 s;
    if (m == 0) {
        m = njCurrentMatrix;
    }
    njUnitMatrix((f32 *)m);
    w = q->w;
    x = q->x;
    y = q->y;
    z = q->z;
    s = 1.0f / sqrtf_(w * w + x * x + y * y + z * z);
    w *= s;
    x *= s;
    y *= s;
    z *= s;
    m->m[0][0] = 1.0f - 2.0f * (y * y + z * z);
    m->m[1][0] = 2.0f * x * y - 2.0f * z * w;
    m->m[1][1] = 1.0f - 2.0f * (x * x + z * z);
    m->m[0][1] = 2.0f * x * y + 2.0f * z * w;
    m->m[2][0] = 2.0f * x * z + 2.0f * y * w;
    m->m[0][2] = 2.0f * x * z - 2.0f * y * w;
    m->m[2][1] = 2.0f * y * z - 2.0f * x * w;
    m->m[1][2] = 2.0f * y * z + 2.0f * x * w;
    m->m[2][2] = 1.0f - 2.0f * (x * x + y * y);
}
