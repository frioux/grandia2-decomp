#include "ninja.h"

extern char D_003FCD80[];
extern void scePrintf(char *);
extern char D_003FCD90[];
extern char D_003FCDA8[];

void njRenderStart(void) {
    scePrintf(D_003FCD80);
}

void njRenderTextureNum(void) {
    scePrintf(D_003FCD90);
}

void func_0025B770(void) {
}

void njResMatrix(void) {
    scePrintf(D_003FCDA8);
}

typedef struct {
    u8 pad0[0xC];
    NJS_VECTOR pos;
    s32 angle;
    u8 pad1C[0xC];
    NJS_VECTOR a;
    NJS_VECTOR b;
} O;
extern NJS_MATRIX njCameraMatrix;
extern void njUnitMatrix(f32 *);
extern void njRotate(f32 *, NJS_VECTOR *, s32);
extern void njCalcVector(f32 *, NJS_VECTOR *, NJS_VECTOR *);
extern void njUnitVector(NJS_VECTOR *);

void njRollCameraInterest(O *o, s32 delta) {
    NJS_VECTOR v0, v1, v2;

    o->angle += delta;
    njUnitMatrix(njCameraMatrix);
    v0.x = o->pos.x;
    v0.y = o->pos.y;
    v0.z = o->pos.z;
    njRotate(njCameraMatrix, &v0, delta);
    v1.x = o->a.x;
    v1.y = o->a.y;
    v1.z = o->a.z;
    njCalcVector(njCameraMatrix, &v1, &o->a);
    njUnitVector(&o->a);
    v2.x = o->b.x;
    v2.y = o->b.y;
    v2.z = o->b.z;
    njCalcVector(njCameraMatrix, &v2, &o->b);
    njUnitVector(&o->b);
}

extern f32 njSqrt(f32);

/* Turn rows i and j (row numbers times 4) by the angle with sine s, cosine c;
 * the Y form turns the other way. Uses the function's `t`. */
#define TURN(m, i, j, s, c, k)         \
    t = m[i + k];                      \
    m[i + k] = t * c + m[j + k] * (s); \
    m[j + k] = m[j + k] * c - t * (s)
#define TURN_Y(m, i, j, s, c, k)       \
    t = m[i + k];                      \
    m[i + k] = t * c - m[j + k] * (s); \
    m[j + k] = m[j + k] * c + t * (s)
#define TURN_ROWS(m, i, j, s, c) \
    TURN(m, i, j, s, c, 0);      \
    TURN(m, i, j, s, c, 1);      \
    TURN(m, i, j, s, c, 2);      \
    TURN(m, i, j, s, c, 3)
#define TURN_ROWS_Y(m, i, j, s, c) \
    TURN_Y(m, i, j, s, c, 0);      \
    TURN_Y(m, i, j, s, c, 1);      \
    TURN_Y(m, i, j, s, c, 2);      \
    TURN_Y(m, i, j, s, c, 3)

void njRotate(f32 *m, NJS_VECTOR *v, s32 angle) {
    f32 x = v->x;
    f32 y = v->y;
    f32 z = v->z;
    f32 d = njSqrt((y * y) + (z * z));
    f32 t;
    f32 n;
    f32 s1;
    f32 c1;
    f32 s2;
    f32 c2;
    f32 s;
    f32 c;
    if ((z == 0.0f) && (y != 0.0f)) {
        s1 = (y > 0.0f) ? 1.0f : -1.0f;
        c1 = 0.0f;
    } else if (y == 0.0f) {
        s1 = 0.0f;
        c1 = (z > 0.0f) ? 1.0f : -1.0f;
    } else {
        s1 = y / d;
        c1 = z / d;
    }
    if ((d == 0.0f) && (x != 0.0f)) {
        s2 = (x > 0.0f) ? 1.0f : -1.0f;
        c2 = 0.0f;
    } else if (x == 0.0f) {
        s2 = 0.0f;
        c2 = (d > 0.0f) ? 1.0f : -1.0f;
    } else {
        s2 = x / 1.0f;
        c2 = d / 1.0f;
    }
    if (m == 0) {
        m = njCurrentMatrix;
    }
    n = -s1;
    TURN_ROWS(m, 4, 8, n, c1);
    TURN_ROWS_Y(m, 0, 8, s2, c2);
    s = njSin(angle);
    c = njCos(angle);
    TURN_ROWS(m, 0, 4, s, c);
    TURN_ROWS_Y(m, 0, 8, -s2, c2);
    TURN_ROWS(m, 4, 8, s1, c1);
}
