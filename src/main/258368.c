#include "common.h"

extern s32 njDrawFlags;

void njDrawPolygon3DExStart(s32 arg0) {
    s32 temp_v0;
    s32 temp_v1;

    temp_v0 = njDrawFlags;
    temp_v1 = temp_v0 | 0x10;
    njDrawFlags = temp_v1;
    if (arg0 != 0) {
        njDrawFlags = temp_v0 | 0x30;
        return;
    }
    njDrawFlags = temp_v1 & 0xFFFFFFDF;
}

typedef struct  {
    f32 x;
    f32 y;
    f32 z;
    f32 u;
    f32 v;
    u32 color;
} Corner;
typedef struct  {
    f32 x0;
    f32 y0;
    f32 x1;
    f32 y1;
    f32 u0;
    f32 v0;
    f32 u1;
    f32 v1;
} Sprite;
typedef struct  {
    f32 x0;
    f32 y0;
    f32 z0;
    f32 u0;
    f32 v0;
    u32 color0;
    f32 x1;
    f32 y1;
    f32 z1;
    f32 u1;
    f32 v1;
    u32 color1;
} Pair;
extern s32 njDisplayOffsetX;
extern s32 njDisplayOffsetY;
extern s32 njDrawFlags;
extern u32 njQuadGbix;
extern u32 njQuadColor;
extern f32 thInvDepth2D(f32);
extern s32 thTexMemListFind(s32);
extern void __th_PolygonEntry(s32, s32, void *, s32, s32);

void njDrawQuadTexture(f32 *r, f32 z) {
    s32 entry = 0;
    f32 ox = ((f32) njDisplayOffsetX) + 2048.0f;
    f32 oy;
    u32 color;
    Pair pair;
    if (((r[0] + ox) < 0.0f) || ((r[2] + ox) > 4095.9375f)) {
        return;
    }
    oy = ((f32) njDisplayOffsetY) + 2048.0f;
    if (((r[1] + oy) < 0.0f) || ((r[3] + oy) > 4095.9375f)) {
        return;
    }
    if ((r[0] < 0.0f) && (r[2] < 0.0f)) {
        return;
    }
    if ((r[1] < 0.0f) && (r[3] < 0.0f)) {
        return;
    }
    if ((r[0] > 640.0f) && (r[2] > 640.0f)) {
        return;
    }
    if ((r[1] > 480.0f) && (r[3] > 480.0f)) {
        return;
    }
    z = thInvDepth2D(z);
    color = njQuadColor;
    pair.x0 = r[0];
    pair.y0 = r[1];
    pair.z0 = z;
    pair.u0 = r[4];
    pair.v0 = r[5];
    pair.color0 = color;
    pair.x1 = r[2];
    pair.y1 = r[3];
    pair.z1 = z;
    pair.u1 = r[6];
    pair.v1 = r[7];
    pair.color1 = color;
    if (njQuadGbix != 0xFFFFFFFF) {
        entry = thTexMemListFind(njQuadGbix);
    }
    {
        s32 blend = njDrawFlags & 2;
        if (entry != 0) {
            __th_PolygonEntry(entry, 4, &pair, 2, blend);
        }
    }
}
