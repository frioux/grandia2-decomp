#include "common.h"

typedef struct {
    s32 unk0;
    s32 started;
    s32 time;
} Ripple001160E8;

typedef struct {
    f32 x, y, z, w;
} Point001160E8;

typedef struct {
    s32 u0 : 16;
    s32 v0 : 16;
    s32 u1 : 16;
    s32 v1 : 16;
} Uv001160E8;

typedef struct {
    s32 point;
    s32 color;
    s32 uv;
} Strip001160E8;

extern Ripple001160E8 D_0016CBF0;
extern u8 D_0016CBE8[];
extern void func_0010B0B0(Strip001160E8 *, s32);
extern void func_0010DEB8(Strip001160E8 *, f32, s32, u32);
extern void func_0010B130(Strip001160E8 *);

/* Draws the screen as a waving strip of seventeen rows. */
void func_001160E8(void) {
    Ripple001160E8 *ripple = &D_0016CBF0;
    Strip001160E8 strip;
    s32 i;
    f32 y;

    if (ripple->started == 0) {
        ripple->time = 0;
        ripple->started = 1;
    } else {
        ripple->time++;
    }
    (*(void (**)(void *))0x100A14)(D_0016CBE8);
    (*(s32 (**)(s32))0x100A24)(0);
    (*(void (**)(s32))0x1008E4)(0);
    func_0010B0B0(&strip, 0x22);
    for (i = 0; i < 17; i++) {
        ((Point001160E8 *)strip.point)[i].x = 0.0f;
        ((Point001160E8 *)strip.point)[i].z = 640.0f;
        y = i * 30.0f + (*(f32 (**)(s32))0x100A44)(((ripple->time + i * 4) & 0x3F) << 10) * 30.0f;
        ((Point001160E8 *)strip.point)[i].y = ((Point001160E8 *)strip.point)[i].w = y;
    }
    for (i = 0; i < 34; i++) {
        ((u32 *)strip.color)[i] = 0xFFFFFFFF;
    }
    for (i = 0; i < 17; i++) {
        ((Uv001160E8 *)strip.uv)[i].u0 = 0;
        ((Uv001160E8 *)strip.uv)[i].u1 = 160;
        ((Uv001160E8 *)strip.uv)[i].v0 = ((Uv001160E8 *)strip.uv)[i].v1 = i * 15;
    }
    func_0010DEB8(&strip, -3.0f, 0x20, 0x80000022);
    func_0010B130(&strip);
}
