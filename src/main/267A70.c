#include "common.h"

typedef struct {
    f32 x, y, z;
} V;
extern V *D_008459D0;
extern void func_00266F18(s32, V *, s32, s32, s32, s32);

void func_00267A70(s32 a, s32 b, V *src, s32 d) {
    V t;

    t.x = src->x;
    t.y = src->y;
    t.z = src->z;
    D_008459D0 = &t;
    func_00266F18(a, src, b, d, 4, 0);
}

typedef struct {
    f32 x, y, z;
} P;
typedef struct {
    f32 x, y, z, w;
} Q;
extern u8 *njCurrentMatrix;
extern void func_002694B8(u8 *, u8 *);
extern void func_00263718(u8 *, Q *, Q *);

s32 func_00267AC0(P *p, u8 *m) {
    s32 out = 0;
    u8 inv[0x30];
    Q z;
    Q q;

    if (m == 0) {
        m = njCurrentMatrix;
    }
    func_002694B8(inv, m);
    q.x = p->x;
    q.y = p->y;
    q.z = p->z;
    z.x = 0;
    z.y = 0;
    z.z = 0;
    z.w = 1.0f;
    func_00263718(m, &q, &q);
    p[0].x = q.x;
    p[0].y = q.y;
    p[0].z = q.z;
    if (q.z < 1.0f) {
        out = 1;
    }
    if (65535.0f < q.z) {
        out = 1;
    }
    q.x = p[1].x;
    q.y = p[1].y;
    q.z = p[1].z;
    func_00263718(inv, &q, &q);
    p[1].x = q.x;
    p[1].y = q.y;
    p[1].z = q.z;
    return out;
}
