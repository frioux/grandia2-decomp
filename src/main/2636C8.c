#include "common.h"

extern void func_0025A3E0(void *, s32);
extern void func_002694B8(void *, void *);

void func_002636C8(void *arg0, s32 arg1, void *arg2) {
    u8 sp[64];
    func_002694B8(sp, arg2);
    func_0025A3E0(sp, arg1);
    func_002694B8(arg0, sp);
}

typedef struct {
    f32 m[4][4];
} M;
typedef struct {
    f32 x, y, z;
} P;
extern M *D_002E6BA0;
extern void func_00269498(s32, P *);

void func_00263718(M *m, P *in, s32 a) {
    P p;

    if (m == 0) {
        m = D_002E6BA0;
    }
    p.x = in->x * m->m[0][0] + in->y * m->m[1][0] + in->z * m->m[2][0] + m->m[3][0];
    p.y = in->x * m->m[0][1] + in->y * m->m[1][1] + in->z * m->m[2][1] + m->m[3][1];
    p.z = in->x * m->m[0][2] + in->y * m->m[1][2] + in->z * m->m[2][2] + m->m[3][2];
    func_00269498(a, &p);
}
