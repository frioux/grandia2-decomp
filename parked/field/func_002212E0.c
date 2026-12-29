/* score 2900 - 2 instructions fewer than the disc, so the shape of the code differs */
#include "common.h"
#include "slots.h"

typedef struct {
    f32 x;
    f32 y;
    f32 q;
    f32 s;
    f32 t;
    s32 color;
} S2212E0Vert;

typedef struct {
    u8 pad0[8];
    f32 depth;
    f32 scale;
    f32 angle;
    f32 x;
    f32 y;
    s32 texture;
} S2212E0;

extern S2212E0Vert *gFieldWorkBuffer;
extern s32 func_002220D8(void);
extern void MtxSinCos(s32, f32 *, f32 *);

void func_002212E0(S2212E0 *wipe) {
    S2212E0Vert *verts;
    S2212E0Vert *v;
    f32 x;
    f32 y;
    f32 angle;
    f32 cx;
    f32 cy;
    f32 q;
    f32 s;
    f32 scale;
    f32 sine;
    f32 cosine;
    s32 turn;
    s32 i;

    cy = 240.0f;
    cx = 320.0f;
    y = wipe->y;
    x = wipe->x;
    angle = (s32)(wipe->angle * 65536.0 / 360.0);
    scale = wipe->scale;
    x -= cx;
    y -= cy;
    verts = gFieldWorkBuffer;
    (*(void (**)(s32))njTextureClampSlot)(1);
    q = 1.0f / wipe->depth;
    s = 0.0f;
    for (i = 0; i < 2; i++) {
        verts[i * 2].x = x;
        verts[i * 2].y = y;
        verts[i * 2].q = q;
        verts[i * 2].s = s;
        verts[i * 2].t = 0.0f;
        verts[i * 2].color = -1;
        verts[i * 2 + 1].x = x;
        verts[i * 2 + 1].y = y + 512.0f;
        verts[i * 2 + 1].q = q;
        verts[i * 2 + 1].s = s;
        verts[i * 2 + 1].t = 1.0f;
        verts[i * 2 + 1].color = -1;
        x += 1024.0f;
        s += 1.0f;
    }
    turn = angle;
    v = verts;
    for (i = 0; i < 4; i++) {
        f32 px = v->x * scale;
        f32 py = v->y * scale;

        MtxSinCos(turn, &sine, &cosine);
        verts[i].x = px * cosine + py * -sine + cx;
        v->y = px * sine + py * cosine + cy;
        v++;
    }
    if (func_002220D8() != 0) {
        njFogDisable();
    }
    (*(void (**)(S2212E0Vert *, s32, s32, s32))njDrawTextureSlot)(verts, 4, wipe->texture, 0);
    if (func_002220D8() != 0) {
        njFogEnable();
    }
    (*(void (**)(s32))njTextureClampSlot)(0);
}
