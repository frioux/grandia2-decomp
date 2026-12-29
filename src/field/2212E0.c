#include "common.h"
#include "slots.h"

typedef struct {
    f32 x;
    f32 y;
    f32 q;
    f32 s;
    f32 t;
    s32 color;
} WipeVertex;

typedef struct {
    u8 pad0[8];
    f32 depth;
    f32 scale;
    f32 angle;
    f32 x;
    f32 y;
    s32 texture;
} Wipe;

extern WipeVertex *gFieldWorkBuffer;
extern s32 FogIsOn(void);
extern void MtxSinCos(s32, f32 *, f32 *);

void GphWipeDrawStripB(Wipe *wipe) {
    f32 cx = 320.0f;
    f32 cy = 240.0f;
    f32 x, y, px, py, nx, ny;
    WipeVertex *verts;
    f32 *p;
    f32 angle;
    f32 scale;
    f32 q;
    f32 s;
    f32 t0;
    f32 t1;
    f32 sine;
    f32 cosine;
    s32 color = -1;
    s32 turn;
    s32 i;

    px = wipe->x;
    x = px - cx;
    py = wipe->y;
    angle = (s32) (wipe->angle * 65536.0 / 360.0);
    y = py - cy;
    scale = wipe->scale;
    verts = gFieldWorkBuffer;
    (*(void (**)(s32)) njTextureClampSlot)(1);
    q = 1.0f / wipe->depth;
    s = 0.0f;
    t0 = 0.0f;
    t1 = 1.0f;
    p = (f32 *) verts;
    for (i = 0; i < 2; i++) {
        *p++ = x;
        *p++ = y;
        *p++ = q;
        *p++ = s;
        *p++ = t0;
        *(s32 *) p = color;
        p++;
        *p++ = x;
        *p++ = y + 512.0f;
        *p++ = q;
        *p++ = s;
        *p++ = 1.0f;
        *(s32 *) p = color;
        p++;
        x += 1024.0f;
        s += t1;
    }
    turn = angle;
    p = (f32 *) verts;
    for (i = 0; i < 4; i++) {
        px = *p++;
        y = *p--;
        px *= scale;
        y *= scale;
        MtxSinCos(turn, &sine, &cosine);
        nx = px * cosine + y * -sine + cx;
        ny = px * sine + y * cosine + cy;
        *p++ = nx;
        *p++ = ny;
        p += 4;
    }
    if (FogIsOn() != 0) {
        njFogDisable();
    }
    (*(void (**)(WipeVertex *, s32, s32, s32)) njDrawTextureSlot)(verts, 4, wipe->texture, 0);
    if (FogIsOn() != 0) {
        njFogEnable();
    }
    (*(void (**)(s32)) njTextureClampSlot)(0);
}
