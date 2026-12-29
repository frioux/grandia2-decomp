/* Ninja's cameras and scene set-up. */
#include "common.h"
#include "ninja.h"

extern s32 (*njVSyncCallback)();
extern void scePrintf(char *);
extern s32 njDisplayOffsetX;
extern s32 njDisplayOffsetY;
extern s32 njVectorNormalize;
extern f32 sqrtf(f32);
extern NJS_CAMERA njCameraMotionLast;
extern void njCnkStartMotion(void *motion);
extern s32 thMotionGetValue(s32 type, void *value, s32 node);

void func_00256BB8(void) {
}

s32 njVSyncHandler(void) {
    if (njVSyncCallback != 0) {
        njVSyncCallback();
    }
    return 0;
}

void njAddMatrix(void) {
    scePrintf(STR_003FBDB0);
}

void njAddVector(NJS_VECTOR *vd, NJS_VECTOR *vs) {
    vd->x += vs->x;
    vd->y += vs->y;
    vd->z += vs->z;
}

void njAdjustDisplay(s32 x, s32 y) {
    njDisplayOffsetX = x;
    njDisplayOffsetY = y;
}

void njAlphaMode(void) {
    scePrintf(STR_003FBDC0);
}

void njBezierSpline(void) {
    scePrintf(STR_003FBDD0);
}

void njCalcPoint(NJS_MATRIX *matrix, NJS_POINT3 *ps, NJS_POINT3 *pd) {
    f32 *m = (f32 *)matrix;
    NJS_POINT3 v;

    if (m == 0) {
        m = njCurrentMatrix;
    }
    v.x = m[0] * ps->x + m[4] * ps->y + m[8] * ps->z + m[12];
    v.y = m[1] * ps->x + m[5] * ps->y + m[9] * ps->z + m[13];
    v.z = m[2] * ps->x + m[6] * ps->y + m[10] * ps->z + m[14];
    pd->x = v.x;
    pd->y = v.y;
    pd->z = v.z;
}

void njCalcPoints(void) {
    scePrintf(STR_003FBDE0);
}

void njCalcScreen(void) {
    scePrintf(STR_003FBDF0);
}

s32 njCalcTexture(void) {
    return 0x500000;
}

void njCalcTextureSize(void) {
    scePrintf(STR_003FBE00);
}

static inline f32 root(f32 x) {
    f32 r;

    __asm__("sqrt.s %0, %1" : "=f"(r) : "f"(x));
    return r;
}

/* a direction through the matrix, made a unit one if njInitMatrix asked */
void njCalcVector(NJS_MATRIX *matrix, NJS_VECTOR *vs, NJS_VECTOR *vd) {
    f32 *m = (f32 *)matrix;
    volatile NJS_VECTOR v;
    f32 x, y, z;

    if (m == 0) {
        m = njCurrentMatrix;
    }
    x = vs->x * m[0] + vs->y * m[4] + vs->z * m[8];
    v.x = x;
    y = vs->x * m[1] + vs->y * m[5] + vs->z * m[9];
    v.y = y;
    z = vs->x * m[2] + vs->y * m[6] + vs->z * m[10];
    vd->x = x;
    vd->y = y;
    v.z = z;
    vd->z = z;
    if (njVectorNormalize != 0) {
        f32 length = sqrtf(vd->x * vd->x + vd->y * vd->y + vd->z * vd->z);

        if (length > 0.0f) {
            f32 scale = 1.0f / length;

            vd->x *= scale;
            vd->y *= scale;
            vd->z *= scale;
        }
    }
}

void njCalcVectors(void) {
    scePrintf(STR_003FBE18);
}

void njCameraAction(void) {
    scePrintf(STR_003FBE28);
}

/* puts the current frame of a camera motion into the camera */
void njCameraMotion(NJS_CAMERA *camera, void *motion) {
    NJS_VECTOR v;
    Angle angle;

    njCnkStartMotion(motion);
    if (thMotionGetValue(1, &v, 0) != 0) {
        camera->pos.x = v.x;
        camera->pos.y = v.y;
        camera->pos.z = v.z;
    }
    if (thMotionGetValue(8, &v, 0) != 0) {
        camera->vec.x = v.x;
        camera->vec.y = v.y;
        camera->vec.z = v.z;
    } else if (thMotionGetValue(0x40, &v, 0) != 0) {
        camera->vec.x = v.x - camera->pos.x;
        camera->vec.y = v.y - camera->pos.y;
        camera->vec.z = v.z - camera->pos.z;
    }
    if (thMotionGetValue(0x80, &angle, 0) != 0) {
        camera->roll = angle;
    }
    if (thMotionGetValue(0x100, &angle, 0) != 0) {
        camera->ang = angle;
    }
    njCameraMotionLast = *camera;
}
