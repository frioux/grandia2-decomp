/* score 4834 - 5 instructions fewer than the disc, so the shape of the code differs */
/* one of four backdrop strip renderers that differ in strip sizes - register and loop-pointer shape differ */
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
    f32 rotation;
    f32 x;
    f32 y;
    s32 texture0;
    s32 texture1;
} S2208B0;
extern S2208B0Vertex *gFieldWorkBuffer;
extern void MtxSinCos();
extern s32 func_002220D8(void);

void func_0021FDE8(S2208B0 *obj) {
    S2208B0Vertex *verts;
    S2208B0Vertex *second;
    f32 x;
    f32 y;
    f32 x0;
    f32 cx;
    f32 cy;
    f32 y0;
    f32 scale;
    f32 u;
    f32 step;
    f32 angle;
    f32 sine;
    f32 cosine;
    f32 px;
    f32 py;
    s32 i;
    cx = 320.0f;
    cy = 240.0f;
    x = obj->x - cx;
    y = obj->y - cy;
    angle = (s32) ((obj->rotation * 65536.0) / 360.0);
    scale = obj->scale;
    verts = gFieldWorkBuffer;
    (*((void (**)(s32)) njTextureClampSlot))(1);
    step = 1.0f / obj->width;
    u = 0.0f;
    x0 = x;
    y0 = y;
    for (i = 0; i < 2; i++) {
        verts[i * 2].x = x;
        verts[i * 2].y = y;
        verts[i * 2].z = step;
        verts[i * 2].u = u;
        verts[i * 2].v = 0.0f;
        verts[i * 2].colour = -1;
        verts[(i * 2) + 1].x = x;
        verts[(i * 2) + 1].y = y + 512.0f;
        verts[(i * 2) + 1].z = step;
        verts[(i * 2) + 1].u = u;
        verts[(i * 2) + 1].v = 1.0f;
        verts[(i * 2) + 1].colour = -1;
        x += 512.0f;
        u += 1.0f;
    }
    second = verts + 4;
    x = x0 + 512.0f;
    y = y0;
    u = 0.0f;
    for (i = 0; i < 2; i++) {
        second[i * 2].x = x;
        second[i * 2].y = y;
        second[i * 2].z = step;
        second[i * 2].u = u;
        second[i * 2].v = 0.0f;
        second[i * 2].colour = -1;
        second[(i * 2) + 1].x = x;
        second[(i * 2) + 1].y = y + 512.0f;
        second[(i * 2) + 1].z = step;
        second[(i * 2) + 1].u = u;
        second[(i * 2) + 1].v = 1.0f;
        second[(i * 2) + 1].colour = -1;
        x += 128.0f;
        u += 1.0f;
    }
    for (i = 0; i < 8; i++) {
        px = verts[i].x * scale;
        py = verts[i].y * scale;
        MtxSinCos((s32) angle, &sine, &cosine, i);
        verts[i].x = ((px * cosine) - (py * sine)) + cx;
        do {
            verts[i].y = ((px * sine) + (py * cosine)) + cy;
        }
        while (0);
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
