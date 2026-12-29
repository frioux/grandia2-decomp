#include "common.h"
#include "slots.h"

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

extern Ripple001160E8 btlScreenFxKind;
extern u8 btlScreenFxTexList[];
extern void Point2ColTexAlloc(Strip001160E8 *, s32);
extern void BtlDrawTriangle2D(Strip001160E8 *, f32, s32, u32);
extern void Point2ColTexFree(Strip001160E8 *);

/* Draws the screen as a waving strip of seventeen rows. */
void BtlScreenFxDrawWave(void) {
    Ripple001160E8 *ripple = &btlScreenFxKind;
    Strip001160E8 strip;
    s32 i;
    f32 y;

    if (ripple->started == 0) {
        ripple->time = 0;
        ripple->started = 1;
    } else {
        ripple->time++;
    }
    (*(void (**)(void *))njSetTextureSlot)(btlScreenFxTexList);
    njSetTextureNum(0);
    njRenderTextureNum(0);
    Point2ColTexAlloc(&strip, 0x22);
    for (i = 0; i < 17; i++) {
        ((Point001160E8 *)strip.point)[i].x = 0.0f;
        ((Point001160E8 *)strip.point)[i].z = 640.0f;
        y = i * 30.0f + njSin(((ripple->time + i * 4) & 0x3F) << 10) * 30.0f;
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
    BtlDrawTriangle2D(&strip, -3.0f, 0x20, 0x80000022);
    Point2ColTexFree(&strip);
}
