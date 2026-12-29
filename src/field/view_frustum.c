/*
 * The view volume: which spheres and points are on screen.
 */

#include "common.h"
#include "field_matrix.h"
#include "field_camera.h"
#include "field_node.h"
#include "slots.h"

#pragma cc 991111-01
#define fabsf __builtin_fabsf

extern f32 gViewScreenScaleX;
extern f32 gViewScreenScaleY;
extern f32 gViewRadiusScaleX;
extern f32 gViewSlopeX;
extern f32 gViewRadiusScaleY;
extern f32 gViewSlopeY;
extern f32 gViewFarZ;
extern f32 gViewNearZ;
extern void DbgDrawBox(f32 *, f32 *, u32);

s32 ViewSphereVisible(f32 *pos, f32 radius);
s32 ViewScaledSphereVisible(f32 *pos, f32 radius);
s32 ViewRadiusVisible(f32 *pos, f32 radius);

/* the view's slopes and depths, from the camera and the screen */
void ViewFrustumUpdate(void) {
    f32 width;
    f32 height;
    f32 zoom;
    f32 angle;
    s32 unused[2];

    width = gFieldDisplay.screen.w * 0.5f - 15.0f;
    height = gFieldDisplay.screen.h * 0.5f - 18.0f;
    zoom = gFieldDisplay.zoomed.dist;
    gViewScreenScaleX = **(f32 **) 0x102020;
    gViewScreenScaleY = **(f32 **) 0x102024;
    width /= gViewScreenScaleX;
    height /= gViewScreenScaleY;
    width /= zoom;
    angle = atanf(width);
    height /= zoom;
    gViewRadiusScaleX = 1.0f / cosf(angle);
    gViewSlopeX = width;
    gViewRadiusScaleY = 1.0f / cosf(atanf(height));
    gViewSlopeY = height;
    gViewNearZ = fabsf(camField.clipNear);
    gViewFarZ = fabsf(camField.clipFar);
}

/* draws the box around a model's bounding sphere */
void DbgDrawSphereBox(FieldNodeModel *model) {
    f32 size[4];
    f32 width = model->radius * 2.0f;

    size[0] = width;
    size[1] = width;
    size[2] = width;
    DbgDrawBox(model->centre, size, 0xFFC0C0C0);
}

/* prints whether a sphere is seen, and says it is */
s32 ViewSpherePrintVisible(f32 *pos, f32 radius) {
    if (ViewSphereVisible(pos, radius) == 0) {
        (*(void (**)(char *, s32, s32, s32, s32))scePrintfSlot)(STR_00245120, pos[0], pos[1], pos[2], radius);
    } else {
        (*(void (**)(char *, s32, s32, s32, s32))scePrintfSlot)(STR_00245140, pos[0], pos[1], pos[2], radius);
    }
    return 1;
}

s32 ViewScaledSphereTest(f32 *pos, f32 radius) {
    return ViewScaledSphereVisible(pos, radius);
}

s32 ViewRadiusTest(f32 *pos, f32 radius) {
    return ViewRadiusVisible(pos, radius);
}

/* whether a sphere is on screen, its radius scaled by the current matrix */
s32 ViewSphereVisible(f32 *pos, f32 radius) {
    f32 v[4];
    f32 corner[4]; /* of length 1: what becomes of its length is the scale */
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
    radius *= sqrtf(VuVecDot(corner, corner));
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

/* the same */
s32 ViewScaledSphereVisible(f32 *pos, f32 radius) {
    f32 v[4];
    f32 corner[4]; /* of length 1: what becomes of its length is the scale */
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
    radius *= sqrtf(VuVecDot(corner, corner));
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

/* whether a point is within slopes that are given, but MtxTransformInPlace does not transform it; nothing calls it */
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

/* the same, where the matrix does not scale */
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
