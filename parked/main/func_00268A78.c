/* score 700, 36 rows differ: same size, different instructions. */
#include "common.h"

typedef struct {
    f32 m[4][4];
} M;
extern M *D_002E6BA0;

extern void func_0025D860(M *);

typedef struct {
    f32 w, x, y, z;
} Quat;
extern s64 func_00299F90(f32);
extern s64 func_0027EE50(s64);
extern f32 dptofp(s64);

void func_00268A78(M *m, Quat *q) {
    f32 w, x, y, z, s, sq;

    if (m == 0) {
        m = D_002E6BA0;
    }
    func_0025D860(m);
    w = q->w;
    x = q->x;
    y = q->y;
    z = q->z;
    sq = w * w + x * x + y * y + z * z;
    func_00299F90(sq);
    s = 1.0f / dptofp(func_0027EE50(func_00299F90(sq)));
    y *= s;
    x *= s;
    z *= s;
    w *= s;
    m->m[0][1] = (x + x) * y + (z + z) * w;
    m->m[1][2] = (y + y) * z + (x + x) * w;
    m->m[0][2] = (x + x) * z - (y + y) * w;
    m->m[2][2] = 1.0f - (x * x + y * y + (x * x + y * y));
    m->m[0][0] = 1.0f - (y * y + z * z + (y * y + z * z));
    m->m[1][0] = (x + x) * y - (z + z) * w;
    m->m[2][0] = (x + x) * z + (y + y) * w;
    m->m[1][1] = 1.0f - (x * x + z * z + (x * x + z * z));
    m->m[2][1] = (y + y) * z - (x + x) * w;
}
