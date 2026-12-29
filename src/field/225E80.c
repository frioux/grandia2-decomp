#include "common.h"
#pragma cc 991111-01
#include "slots.h"
#include "field_camera.h"

typedef struct {
    f32 x;
    f32 y;
    f32 q;
    f32 s;
    f32 t;
    s32 color;
} SkyVertex;

extern SkyVertex *gFieldWorkBuffer;
extern s32 D_0023B290;
extern f32 D_0023B298;
extern f32 D_0023B29C;
extern f32 D_0023B2A0;
extern s8 D_0023B2B4;
extern s32 D_0024978C;
extern s32 FogIsOn(void);
extern void MtxSinCos(s32, f32 *, f32 *);

#define ANG_DEG(a) ((a) * 360.0 / 65536.0)

void func_00225E80(void) {
    SkyVertex *verts;
    SkyVertex *second;
    SkyVertex *third;
    f32 *p;
    f32 whole;
    f32 sine;
    f32 cosine;
    f32 wide, high, aspect;
    f32 cx, cy;
    f32 yaw, pitch, fov;
    f32 turn, scale;
    f32 tiles, step;
    f32 u, v, dt, half;
    f32 left, top, base;
    f32 x, y, s, t, q;
    f32 nx, ny;
    s32 color;
    s32 angle;
    s32 i;

    if (D_0023B290 == 0) {
        return;
    }
    color = -1;
    wide = D_0023B298;
    high = D_0023B29C;
    aspect = wide / high;
    cx = wide * 0.5f;
    cy = high * 0.5f;
    turn = -camField.roll;
    yaw = -ANG_DEG(camField.yaw);
    v = ANG_DEG(camField.pitch);
    fov = ANG_DEG(camField.fov);
    scale = camField.zoom;
    tiles = D_0023B2B4;
    step = 360.0f / tiles;
    dt = fov / step;
    base = D_0023B2A0;
    u = (*(f32(**)(f32, f32 *)) modff_2Slot)(yaw / step, &whole) + 0.5f;
    v = v / (360.0f / (tiles * aspect));
    v += base + 0.5f;
    half = dt * 0.5f;
    verts = gFieldWorkBuffer;
    (*(void (**)(s32)) njTextureClampSlot)(1);
    q = 1.0f / 65535.0f;
    p = (f32 *) verts;
    x = -cx * 3.0f;
    y = -cy * 3.0f;
    s = u - half * 3.0f;
    t = v - half * 3.0f;
    for (i = 0; i < 4; i++) {
        *p++ = x;
        *p++ = y;
        *p++ = q;
        *p++ = s;
        *p++ = t;
        *(s32 *) p = color;
        p++;
        *p++ = x;
        *p++ = y + high;
        *p++ = q;
        *p++ = s;
        *p++ = t + dt;
        *(s32 *) p = color;
        p++;
        x += wide;
        s += dt;
    }
    second = (SkyVertex *) p;
    x = -cx * 3.0f;
    y = -cy;
    s = u - half * 3.0f;
    t = v - half;
    for (i = 0; i < 4; i++) {
        *p++ = x;
        *p++ = y;
        *p++ = q;
        *p++ = s;
        *p++ = t;
        *(s32 *) p = color;
        p++;
        *p++ = x;
        *p++ = y + high;
        *p++ = q;
        *p++ = s;
        *p++ = t + dt;
        *(s32 *) p = color;
        p++;
        x += wide;
        s += dt;
    }
    third = (SkyVertex *) p;
    x = -cx * 3.0f;
    y = cy;
    s = u - half * 3.0f;
    t = v + half;
    for (i = 0; i < 4; i++) {
        *p++ = x;
        *p++ = y;
        *p++ = q;
        *p++ = s;
        *p++ = t;
        *(s32 *) p = color;
        p++;
        *p++ = x;
        *p++ = y + high;
        *p++ = q;
        *p++ = s;
        *p++ = t + dt;
        *(s32 *) p = color;
        p++;
        x += wide;
        s += dt;
    }
    angle = turn;
    p = (f32 *) verts;
    for (i = 0; i < 24; i++) {
        x = *p++;
        y = *p--;
        x *= scale;
        y *= scale;
        MtxSinCos(angle, &sine, &cosine);
        nx = x * cosine + y * -sine + cx;
        ny = x * sine + y * cosine + cy;
        *p++ = nx;
        *p++ = ny;
        p += 4;
    }
    if (FogIsOn() != 0) {
        njFogDisable();
    }
    (*(void (**)(SkyVertex *, s32, s32, s32)) njDrawTextureNumSlot)(verts, 8, D_0024978C, 0);
    (*(void (**)(SkyVertex *, s32, s32, s32)) njDrawTextureNumSlot)(second, 8, D_0024978C, 0);
    (*(void (**)(SkyVertex *, s32, s32, s32)) njDrawTextureNumSlot)(third, 8, D_0024978C, 0);
    if (FogIsOn() != 0) {
        njFogEnable();
    }
    (*(void (**)(s32)) njTextureClampSlot)(0);
}
