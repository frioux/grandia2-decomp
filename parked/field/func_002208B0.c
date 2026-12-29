/* score 3971 - the two vertex strip loops use separate field pointers in the original */
#pragma nosched
#include "common.h"
#include "slots.h"

typedef struct  {
    f32 x;
    f32 y;
    f32 z;
    f32 u;
    f32 v;
    s32 colour;
} S2208B0Vertex;
typedef struct  {
    u8 pad0[8];
    f32 width;
    f32 scale;
    u8 pad10[4];
    f32 x;
    f32 y;
    s32 texture0;
    s32 texture1;
} S2208B0;
extern S2208B0Vertex *gFieldWorkBuffer;
extern void MtxSinCos(s32, f32 *, f32 *);
extern s32 func_002220D8(void);

void func_002208B0(S2208B0 *obj) {
    S2208B0Vertex *verts;
    S2208B0Vertex *second;
    S2208B0Vertex *p;
    f32 x;
    f32 y;
    f32 scale;
    f32 u;
    f32 step;
    f32 sine;
    f32 cosine;
    f32 px;
    f32 py;
    f32 width;
    f32 startX;
    f32 bottom;
    f32 angle;
    S2208B0Vertex *out;
    s32 i;
    bottom = 1.0f;
    verts = gFieldWorkBuffer;
    scale = obj->scale;
    x = obj->x;
    y = obj->y;
    width = obj->width;
    (*((void (**)(s32)) njTextureClampSlot))(1);
    y -= 240.0f;
    x -= 320.0f;
    startX = x;
    step = 1.0f / width;
    u = 0.0f;
    p = verts;
    for (i = 1; i >= 0; i--) {
        p[0].x = x;
        p[0].y = y;
        p[0].z = step;
        p[0].u = u;
        p[0].v = 0.0f;
        p[0].colour = -1;
        p[1].x = x;
        p[1].y = y + 512.0f;
        p[1].z = step;
        p[1].u = u;
        p[1].v = bottom;
        p[1].colour = -1;
        x += 1024.0f;
        u += 1.0f;
        p += 2;
    }
    second = p;
    y += 512.0f;
    x = startX + 0.0f;
    for (i = 1; i >= 0; i--) {
        p[0].x = x;
        p[0].y = y;
        p[0].z = step;
        p[0].u = u;
        p[0].v = 0.0f;
        p[0].colour = -1;
        p[1].x = x;
        p[1].y = y + 512.0f;
        p[1].z = step;
        p[1].u = u;
        p[1].v = bottom;
        p[1].colour = -1;
        x += 1024.0f;
        u += 1.0f;
        p += 2;
    }
    angle = 0.0f;
    out = verts;
    p = verts;
    for (i = 7; i >= 0; i--) {
        px = p->x * scale;
        py = p->y * scale;
        MtxSinCos((s32) angle, &sine, &cosine);
        out->x = ((px * cosine) - (py * sine)) + 320.0f;
        p->y = ((px * sine) + (py * cosine)) + 240.0f;
        do {
            out++;
        }
        while (0);
        p++;
    }
    if (func_002220D8() != 0) {
        njFogDisable();
    }
    (*((void (**)(S2208B0Vertex *, s32, s32, s32)) njDrawTextureSlot))(verts, 4, obj->texture0, 0);
    (*((void (**)(S2208B0Vertex *, s32, s32, s32)) njDrawTextureSlot))(second, 4, obj->texture1, 0);
    if (func_002220D8() != 0) {
        njFogEnable();
    }
    (*((void (**)(s32)) njTextureClampSlot))(0);
}
