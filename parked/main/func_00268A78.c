/* permuter best, score 160: the quaternion matrix; multiply order and registers differ. */
#include "common.h"

typedef struct  {
    f32 m[4][4];
} M;
extern M *D_002E6BA0;
extern void func_0025D860(M *);

typedef struct  {
    f32 w;
    f32 x;
    f32 y;
    f32 z;
} Quat;
extern s64 func_00299F90(f32);
extern s64 func_0027EE50(s64);
extern f32 dptofp(s64);

void func_00268A78(M *m, Quat *q) {
    float new_var;
    f32 y;
    f32 w;
    f32 x;
    f32 z;
    f32 s;
    float new_var2;
    f32 sq;
    if (m == 0) {
        m = D_002E6BA0;
    }
    func_0025D860(m);
    w = q->w;
    x = q->x;
    y = q->y;
    z = q->z;
    sq = (((w * w) + (x * x)) + (y * y)) + (z * z);
    func_00299F90(sq);
    s = 1.0f / dptofp(func_0027EE50(func_00299F90(sq)));
    w *= s;
    x *= s;
    y *= s;
    new_var2 = (2.0f * x) * y;
    z *= s;
    new_var = (y * y) + (z * z);
    m->m[2][1] = ((2.0f * y) * z) - ((2.0f * x) * w);
    m->m[0][0] = 1.0f - (2.0f * new_var);
    m->m[0][1] = new_var2 + ((2.0f * z) * w);
    m->m[0][2] = ((2.0f * x) * z) - ((2.0f * y) * w);
    m->m[1][1] = 1.0f - (2.0f * ((x * x) + (z * z)));
    m->m[1][2] = ((2.0f * y) * z) + ((2.0f * x) * w);
    m->m[2][0] = ((2.0f * x) * z) + ((2.0f * y) * w);
    m->m[1][0] = new_var2 - ((2.0f * z) * w);
    m->m[2][2] = 1.0f - (2.0f * ((x * x) + (y * y)));
}
