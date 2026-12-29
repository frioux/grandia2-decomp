#include "common.h"
#include "slots.h"

typedef struct {
    f32 x;
    f32 y;
    f32 q;
    f32 s;
    f32 t;
    s32 color;
} BgVertex;

typedef struct {
    u8 pad0[8];
    f32 depth;
    f32 scale;
    f32 angle;
    f32 x;
    f32 y;
    s32 texture0;
    s32 texture1;
    s32 texture2;
    s32 texture3;
} BgPicture;

extern BgVertex *gFieldWorkBuffer;
extern s32 FogIsOn(void);
extern void MtxSinCos(s32, f32 *, f32 *);

void func_00220418(BgPicture *bg) {
    f32 cx = 320.0f;
    f32 cy = 240.0f;
    f32 x, y, px, py, nx, ny;
    BgVertex *verts;
    BgVertex *second;
    BgVertex *third;
    BgVertex *fourth;
    f32 *p;
    f32 angle;
    f32 scale;
    f32 left;
    f32 top;
    f32 bottom;
    f32 y0;
    f32 q;
    f32 s;
    f32 t0;
    f32 t1;
    f32 size;
    f32 wide;
    f32 high;
    f32 sine;
    f32 cosine;
    s32 color = -1;
    s32 turn;
    s32 i;

    px = bg->x;
    x = px - cx;
    py = bg->y;
    angle = (s32) (bg->angle * 65536.0 / 360.0);
    y = py - cy;
    scale = bg->scale;
    wide = 512.0f;
    verts = gFieldWorkBuffer;
    (*(void (**)(s32)) njTextureClampSlot)(1);
    left = x;
    top = y;
    q = 1.0f / bg->depth;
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
        *p++ = y + 1024.0f;
        *p++ = q;
        *p++ = s;
        *p++ = t0 + 1.0f;
        *(s32 *) p = color;
        p++;
        x += wide;
        s += t1;
    }
    second = (BgVertex *) p;
    wide = 128.0f;
    x = left + 512.0f;
    s = 0.0f;
    t0 = 0.0f;
    t1 = 1.0f;
    bottom = y + 1024.0f;
    y = top;
    for (i = 0; i < 2; i++) {
        *p++ = x;
        *p++ = y;
        *p++ = q;
        *p++ = s;
        *p++ = t0;
        *(s32 *) p = color;
        p++;
        *p++ = x;
        *p++ = bottom;
        *p++ = q;
        *p++ = s;
        *p++ = t0 + t1;
        *(s32 *) p = color;
        p++;
        x += wide;
        s += t1;
    }
    third = (BgVertex *) p;
    wide = 512.0f;
    x = left;
    y = top + 1024.0f;
    s = 0.0f;
    t0 = 0.0f;
    t1 = 1.0f;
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
        *p++ = t0 + t1;
        *(s32 *) p = color;
        p++;
        x += wide;
        s += t1;
    }
    fourth = (BgVertex *) p;
    wide = 128.0f;
    x = left + 512.0f;
    y = top + 1024.0f;
    s = 0.0f;
    t0 = 0.0f;
    t1 = 1.0f;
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
        *p++ = t0 + t1;
        *(s32 *) p = color;
        p++;
        x += wide;
        s += t1;
    }
    turn = angle;
    p = (f32 *) verts;
    for (i = 0; i < 16; i++) {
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
    (*(void (**)(BgVertex *, s32, s32, s32)) njDrawTextureSlot)(verts, 4, bg->texture0, 0);
    (*(void (**)(BgVertex *, s32, s32, s32)) njDrawTextureSlot)(second, 4, bg->texture1, 0);
    (*(void (**)(BgVertex *, s32, s32, s32)) njDrawTextureSlot)(third, 4, bg->texture2, 0);
    (*(void (**)(BgVertex *, s32, s32, s32)) njDrawTextureSlot)(fourth, 4, bg->texture3, 0);
    if (FogIsOn() != 0) {
        njFogEnable();
    }
    (*(void (**)(s32)) njTextureClampSlot)(0);
}
