#include "common.h"

typedef struct {
    f32 x, y, z;
} V;
extern V *thPolygon3DSortPos;
extern void thPolygon3DAdd(s32, V *, s32, s32, s32, s32);

void thPolygon3DTextureEntry(s32 a, s32 b, V *src, s32 d) {
    V t;

    t.x = src->x;
    t.y = src->y;
    t.z = src->z;
    thPolygon3DSortPos = &t;
    thPolygon3DAdd(a, src, b, d, 4, 0);
}

typedef struct {
    f32 x, y, z;
} P;
typedef struct {
    f32 x, y, z, w;
} Q;
extern u8 *njCurrentMatrix;
extern void thMtxCopy(u8 *, u8 *);
extern void thCalcPoint(u8 *, Q *, Q *);

s32 thTransformVertexNormal(P *p, u8 *m) {
    s32 out = 0;
    u8 inv[0x30];
    Q z;
    Q q;

    if (m == 0) {
        m = njCurrentMatrix;
    }
    thMtxCopy(inv, m);
    q.x = p->x;
    q.y = p->y;
    q.z = p->z;
    z.x = 0;
    z.y = 0;
    z.z = 0;
    z.w = 1.0f;
    thCalcPoint(m, &q, &q);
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
    thCalcPoint(inv, &q, &q);
    p[1].x = q.x;
    p[1].y = q.y;
    p[1].z = q.z;
    return out;
}
