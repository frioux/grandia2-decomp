#include "common.h"

extern char D_003FBDC0[];
extern void func_002A6A80(char *);
extern char D_003FBDD0[];

void njAlphaMode(void) {
    func_002A6A80(D_003FBDC0);
}

void njBezierSpline(void) {
    func_002A6A80(D_003FBDD0);
}

typedef struct {
    f32 m[4][4];
} M;
typedef struct {
    f32 x, y, z;
} Vec;
extern M *D_002E6BA0;
void func_00256C70(M *m, Vec *in, Vec *out) {
    Vec v;

    if (m == 0) {
        m = D_002E6BA0;
    }
    v.x = m->m[0][0] * in->x + m->m[1][0] * in->y + m->m[2][0] * in->z + m->m[3][0];
    v.y = m->m[0][1] * in->x + m->m[1][1] * in->y + m->m[2][1] * in->z + m->m[3][1];
    v.z = m->m[0][2] * in->x + m->m[1][2] * in->y + m->m[2][2] * in->z + m->m[3][2];
    out->x = v.x;
    out->y = v.y;
    out->z = v.z;
}
