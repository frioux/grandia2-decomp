#include "common.h"

typedef struct  {
    f32 x;
    f32 y;
    f32 z;
} NJS_VECTOR;
typedef s32 NJS_ANGLE3[3];
typedef struct NJS_OBJECT {
    u32 evalflags;
    void *model;
    NJS_VECTOR pos;
    NJS_ANGLE3 ang;
    NJS_VECTOR scl;
    struct NJS_OBJECT *child;
    struct NJS_OBJECT *sibling;
} NJS_OBJECT;
typedef f32 NJS_MATRIX[16];
extern f32 *D_002E6BA0;
extern f32 func_0025D528(s32 angle);
extern f32 func_00257DD0(s32 angle);

inline static void njTurnRows(f32 *m, s32 i, s32 j, f32 s, f32 c) {
    f32 t;
    t = m[i + 0];
    m[i + 0] = (t * c) + (m[j + 0] * s);
    m[j + 0] = (m[j + 0] * c) - (t * s);
    t = m[i + 1];
    m[i + 1] = (t * c) + (m[j + 1] * s);
    m[j + 1] = (m[j + 1] * c) - (t * s);
    t = m[i + 2];
    m[i + 2] = (t * c) + (m[j + 2] * s);
    m[j + 2] = (m[j + 2] * c) - (t * s);
    t = m[i + 3];
    m[i + 3] = (t * c) + (m[j + 3] * s);
    m[j + 3] = (m[j + 3] * c) - (t * s);
}

inline static void njTurnRowsY(f32 *m, f32 s, f32 c) {
    f32 t;
    t = m[0];
    m[0] = (t * c) - (m[8] * s);
    m[8] = (m[8] * c) + (t * s);
    t = m[1];
    m[1] = (t * c) - (m[9] * s);
    m[9] = (m[9] * c) + (t * s);
    t = m[2];
    m[2] = (t * c) - (m[10] * s);
    m[10] = (m[10] * c) + (t * s);
    t = m[3];
    m[3] = (t * c) - (m[11] * s);
    m[11] = (m[11] * c) + (t * s);
}

inline static void njTurnRowsWhole(f32 *m, s32 i, s32 j, f32 s, f32 c) {
    f32 a0 = m[i];
    f32 a1 = m[i + 1];
    f32 a2 = m[i + 2];
    f32 a3 = m[i + 3];
    f32 b0 = m[j];
    f32 b1 = m[j + 1];
    f32 b2 = m[j + 2];
    f32 b3 = m[j + 3];
    m[i] = (a0 * c) + (b0 * s);
    m[i + 1] = (a1 * c) + (b1 * s);
    m[i + 2] = (a2 * c) + (b2 * s);
    m[i + 3] = (a3 * c) + (b3 * s);
    m[j] = (b0 * c) - (a0 * s);
    m[j + 1] = (b1 * c) - (a1 * s);
    m[j + 2] = (b2 * c) - (a2 * s);
    m[j + 3] = (b3 * c) - (a3 * s);
}

inline static void njTurnRowsWholeY(f32 *m, f32 s, f32 c) {
    f32 a0 = m[0];
    f32 a1 = m[1];
    f32 a2 = m[2];
    f32 a3 = m[3];
    f32 b0 = m[8];
    f32 b1 = m[9];
    f32 b2 = m[10];
    f32 b3 = m[11];
    m[0] = (a0 * c) - (b0 * s);
    m[1] = (a1 * c) - (b1 * s);
    m[2] = (a2 * c) - (b2 * s);
    m[3] = (a3 * c) - (b3 * s);
    m[8] = (b0 * c) + (a0 * s);
    m[9] = (b1 * c) + (a1 * s);
    m[10] = (b2 * c) + (a2 * s);
    m[11] = (b3 * c) + (a3 * s);
}
extern f32 func_0025D588(f32);

void func_0025B878(f32 *m, NJS_VECTOR *v, s32 angle) {
    f32 x = v->x;
    f32 y = v->y;
    f32 z = v->z;
    f32 d = func_0025D588((y * y) + (z * z));
    f32 s1;
    f32 c1;
    f32 s2;
    f32 c2;
    f32 s;
    f32 c;
    if ((z == 0.0f) && (y != 0.0f)) {
        s1 = (y > 0.0f) ? (1.0f) : (-1.0f);
        c1 = 0.0f;
    } else
        if (y == 0.0f) {
        s1 = 0.0f;
        c1 = (z > 0.0f) ? (1.0f) : (-1.0f);
    } else {
        s1 = y / d;
        c1 = z / d;
    }
    ;
    if ((d == 0.0f) && (x != 0.0f)) {
        s2 = (x > 0.0f) ? (1.0f) : (-1.0f);
        c2 = 0.0f;
    } else
        if (x == 0.0f) {
        s2 = 0.0f;
        c2 = (d > 0.0f) ? (1.0f) : (-1.0f);
    } else {
        s2 = x / 1.0f;
        c2 = d / 1.0f;
    }
    ;
    if (m == 0) {
        m = D_002E6BA0;
    }
    njTurnRows(m, 4, 8, -s1, c1);
    njTurnRows(m, 8, 0, s2, c2);
    do {
    }
    while (0);
    s = func_0025D528(angle);
    c = func_00257DD0(angle);
    njTurnRows(m, 0, 4, s, c);
    njTurnRowsWhole(m, 8, 0, -s2, c2);
    njTurnRows(m, 4, 8, s1, c1);
}
