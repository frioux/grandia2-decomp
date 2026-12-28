#include "common.h"

f32 func_0022DD60(f32 fparg0) {
    return (((f32) (*(s32 (**)())0x101970)() * 0.000030517578f) - 0.5f) * (2.0f * fparg0);
}

f32 func_0022DDB8(f32 fparg0) {
    return (f32) (*(s32 (**)())0x101970)() * 0.000030517578f * fparg0;
}

typedef struct  {
    f32 x;
    f32 y;
    f32 z;
    f32 u;
    f32 v;
    s32 color;
} QuadVert;
typedef struct  {
    f32 x;
    f32 y;
    f32 z;
    f32 w;
    f32 h;
    f32 u0;
    f32 v0;
    f32 u1;
    f32 v1;
    s32 color;
} QuadDesc;

void func_0022DE00(QuadDesc *q) {
    QuadVert v[4];
    f32 x = q->x;
    f32 y = q->y;
    f32 y1 = y + q->h;
    f32 x1 = x + q->w;
    f32 z = q->z;
    s32 color = q->color;
    f32 u0 = q->u0;
    f32 v0 = q->v0;
    f32 v1 = q->v1;
    f32 u1 = q->u1;
    v[0].x = x;
    v[0].y = y;
    (v + 0)->z = z;
    v[0].u = u0;
    v[0].v = v0;
    v[0].color = color;
    v[1].x = x;
    v[1].y = y1;
    v[1].z = z;
    v[1].u = u0;
    v[1].v = v1;
    v[1].color = color;
    v[2].x = x + q->w;
    v[2].y = y;
    v[2].z = z;
    v[2].u = u1;
    v[2].v = v0;
    v[2].color = color;
    v[3].x = x + q->w;
    v[3].y = y1;
    v[3].z = z;
    v[3].u = u1;
    v[3].v = v1;
    v[3].color = color;
    (*((void (**)(QuadVert *, s32, s32, s32)) 0x10061C))(v, 4, 0x64, 1);
}
