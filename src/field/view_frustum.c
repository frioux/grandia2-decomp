/*
 * The view volume: which spheres and points are on screen.
 */

#include "common.h"
#include "slots.h"

#pragma cc 991111-01
#define fabsf __builtin_fabsf

typedef struct {
    s32 unk0;
    f32 distance;
    f32 width;
    f32 height;
    u8 pad10[8];
    f32 zoom;
} S239E28;

typedef struct {
    u8 pad0[0x24];
    f32 near;
    f32 far;
} S239DB8;

extern S239E28 gFieldDisplay;
extern S239DB8 camField;
extern f32 gViewScreenScaleX;
extern f32 gViewScreenScaleY;
extern f32 gViewRadiusScaleX;
extern f32 gViewSlopeX;
extern f32 gViewRadiusScaleY;
extern f32 gViewSlopeY;
extern f32 gViewFarZ;
extern f32 gViewNearZ;
extern void DbgDrawBox(u8 *, f32 *, u32);
extern void MtxTransformFull(f32 *, f32 *);
extern f32 VuVecDot(f32 *, f32 *);
extern void MtxTransformInPlace(f32 *);

s32 ViewSphereVisible(f32 *pos, f32 half);
s32 ViewScaledSphereVisible(f32 *pos, f32 half);
s32 ViewRadiusVisible(f32 *pos, f32 radius);

void ViewFrustumUpdate(void) {
    f32 width;
    f32 height;
    f32 zoom;
    f32 angle;
    s32 unused[2];

    width = gFieldDisplay.width * 0.5f - 15.0f;
    height = gFieldDisplay.height * 0.5f - 18.0f;
    zoom = gFieldDisplay.zoom;
    gViewScreenScaleX = **(f32 **) 0x102020;
    gViewScreenScaleY = **(f32 **) 0x102024;
    width /= gViewScreenScaleX;
    height /= gViewScreenScaleY;
    width /= zoom;
    angle = (*(f32 (**)(f32)) atanfSlot)(width);
    height /= zoom;
    gViewRadiusScaleX = 1.0f / cosf(angle);
    gViewSlopeX = width;
    gViewRadiusScaleY = 1.0f / cosf((*(f32 (**)(f32)) atanfSlot)(height));
    gViewSlopeY = height;
    gViewNearZ = fabsf(camField.near);
    gViewFarZ = fabsf(camField.far);
}

void DbgDrawSphereBox(u8 *arg0) {
    f32 size[4];
    f32 v = *(f32 *)(arg0 + 0x14) + *(f32 *)(arg0 + 0x14);

    size[0] = v;
    size[1] = v;
    size[2] = v;
    DbgDrawBox(arg0 + 8, size, 0xFFC0C0C0);
}

s32 ViewSpherePrintVisible(f32 *p, f32 t) {
    if (ViewSphereVisible(p, t) == 0) {
        (*(void (**)(char *, s32, s32, s32, s32))scePrintfSlot)(STR_00245120, p[0], p[1], p[2], t);
    } else {
        (*(void (**)(char *, s32, s32, s32, s32))scePrintfSlot)(STR_00245140, p[0], p[1], p[2], t);
    }
    return 1;
}

s32 ViewScaledSphereTest(f32 *p, f32 t) {
    return ViewScaledSphereVisible(p, t);
}

s32 ViewRadiusTest(f32 *pos, f32 radius) {
    return ViewRadiusVisible(pos, radius);
}

s32 ViewSphereVisible(f32 *pos, f32 half) {
    f32 v[4];
    f32 corner[4];
    f32 z;
    f32 ax;
    f32 ay;

    v[0] = pos[0];
    v[1] = pos[1];
    v[2] = pos[2];
    v[3] = 1.0f;
    corner[0] = 0.57735f;
    corner[1] = 0.57735f;
    corner[2] = 0.57735f;
    corner[3] = 0.0f;
    MtxTransformFull(v, v);
    MtxTransformFull(corner, corner);
    z = v[2];
    ax = __builtin_fabsf(v[0]);
    ay = __builtin_fabsf(v[1]);
    half *= sqrtf(VuVecDot(corner, corner));
    if (z + half < 0.0f) {
        return 0;
    }
    if (gViewSlopeX * z + half * gViewRadiusScaleX < ax) {
        return 0;
    }
    if (gViewSlopeY * z + half * gViewRadiusScaleY < ay) {
        return 0;
    }
    if (gViewFarZ < z - half) {
        return 0;
    }
    if (z + half < gViewNearZ) {
        return 0;
    }
    return 1;
}

s32 ViewScaledSphereVisible(f32 *pos, f32 half) {
    f32 v[4];
    f32 corner[4];
    f32 z;
    f32 ax;
    f32 ay;

    v[0] = pos[0];
    v[1] = pos[1];
    v[2] = pos[2];
    v[3] = 1.0f;
    corner[0] = 0.57735f;
    corner[1] = 0.57735f;
    corner[2] = 0.57735f;
    corner[3] = 0.0f;
    MtxTransformFull(v, v);
    MtxTransformFull(corner, corner);
    z = v[2];
    ax = __builtin_fabsf(v[0]);
    ay = __builtin_fabsf(v[1]);
    half *= sqrtf(VuVecDot(corner, corner));
    if (z + half < 0.0f) {
        return 0;
    }
    if (gViewSlopeX * z + half * gViewRadiusScaleX < ax) {
        return 0;
    }
    if (gViewSlopeY * z + half * gViewRadiusScaleY < ay) {
        return 0;
    }
    if (gViewFarZ < z - half) {
        return 0;
    }
    if (z + half < gViewNearZ) {
        return 0;
    }
    return 1;
}

s32 ViewPointInFrustum(f32 x, f32 y, f32 z, f32 base, f32 spreadX, f32 slopeX, f32 spreadY, f32 slopeY) {
    f32 v[4];
    f32 side;
    f32 height;
    f32 limit;
    v[0] = x;
    v[1] = y;
    v[3] = 1.0f;
    v[2] = z;
    MtxTransformInPlace(v);
    side = v[0];
    height = base * slopeX;
    if (side < 0.0f) {
        side = -side;
    }
    v[0] = side;
    height += z * spreadX;
    if (height < side) {
        return 0;
    }
    side = v[1];
    limit = base * slopeY;
    if (side < 0.0f) {
        side = -side;
    }
    v[1] = side;
    limit += z * spreadY;
    if (limit < side) {
        return 0;
    }
    return 1;
}

s32 ViewRadiusVisible(f32 *pos, f32 radius) {
    f32 v[4];
    f32 z;
    f32 ax;
    f32 ay;

    v[0] = pos[0];
    v[1] = pos[1];
    v[2] = pos[2];
    v[3] = 1.0f;
    MtxTransformFull(v, v);
    z = v[2];
    ax = __builtin_fabsf(v[0]);
    ay = __builtin_fabsf(v[1]);
    if (z + radius < 0.0f) {
        return 0;
    }
    if (gViewSlopeX * z + radius * gViewRadiusScaleX < ax) {
        return 0;
    }
    if (gViewSlopeY * z + radius * gViewRadiusScaleY < ay) {
        return 0;
    }
    if (gViewFarZ < z - radius) {
        return 0;
    }
    if (z + radius < gViewNearZ) {
        return 0;
    }
    return 1;
}
