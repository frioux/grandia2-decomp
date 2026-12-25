/* score 885, 60 rows differ: 336 bytes against the disc's 344. */
#include "common.h"

typedef struct {
    f32 m[4][4];
} M;
extern f32 func_0025D528(s32);
extern f32 func_00257DD0(s32);
extern void func_0025A3E0(M *, M *);

void func_00268BE0(M *d, s32 a, s32 b, s32 c) {
    M m;
    f32 sa = func_0025D528(a);
    f32 ca = func_00257DD0(a);
    f32 sb = func_0025D528(b);
    f32 cb = func_00257DD0(b);
    f32 sc = func_0025D528(c);
    f32 cc = func_00257DD0(c);

    m.m[0][0] = cb * cc;
    m.m[1][0] = sa * sb * cc - ca * sc;
    m.m[2][0] = ca * sb * cc + sa * sc;
    m.m[0][1] = cb * sc;
    m.m[1][1] = sa * sb * sc + ca * cc;
    m.m[2][1] = ca * sb * sc - sa * cc;
    m.m[0][2] = -sb;
    m.m[1][2] = sa * cb;
    m.m[2][2] = ca * cb;
    m.m[0][3] = 0;
    m.m[1][3] = 0;
    m.m[2][3] = 0;
    m.m[3][0] = 0;
    m.m[3][1] = 0;
    m.m[3][2] = 0;
    m.m[3][3] = 1.0f;
    func_0025A3E0(d, &m);
}
