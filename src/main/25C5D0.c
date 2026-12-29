#include "common.h"

extern void gsSetClearColor(s32, s32, s32, s32);

void njSetBorderColor(u32 color) {
    gsSetClearColor((color >> 16) & 0xFF, (color >> 8) & 0xFF, color & 0xFF, color >> 24);
}

#pragma cc 991111-01
#include "ninja.h"

typedef struct {
    f32 m[16];
} Matrix;

typedef struct {
    NJS_VECTOR pos;
    NJS_VECTOR vec;
    s32 roll;
    s32 ang;
    f32 cx, cy;
} Camera;

extern f32 sqrtf(f32);
extern f32 njScreen[];
extern Matrix njViewMatrix;
extern Matrix njCameraMatrix;
extern Matrix *njMatrixStack;
extern f32 njCameraScreenX;
extern f32 njCameraScreenY;
extern f32 njAspectX;
extern s32 njMatrixStackDepth;
extern Matrix njIdentityMatrix;
extern void njMultiMatrix(Matrix *, Matrix *);
extern void njScale(Matrix *, f32, f32, f32);
extern f32 njTan(s32);
extern void thScreenPacketUpdate(void);

/* what Ninja calls njSetCamera: the view matrix from the eye, the direction and the roll */
void njSetCamera(Camera *c) {
    f32 s, co;
    f32 d, h, len;
    f32 sx, cx;
    f32 sy, cy;
    f32 *m = njCameraMatrix.m;

    s = njSin(-c->roll);
    co = njCos(-c->roll);
    d = c->vec.x * c->vec.x + c->vec.z * c->vec.z;
    h = sqrtf(d);
    len = 1.0f / sqrtf(c->vec.y * c->vec.y + d);
    cx = h * len;
    sx = c->vec.y * len;
    if (d > 0.000001f) {
        f32 t = 1.0f / sqrtf(d);

        cy = c->vec.z * t;
        sy = -c->vec.x * t;
    } else {
        sy = 0.0f;
        cy = 1.0f;
    }
    njCurrentMatrix = njMatrixStack->m;
    njMatrixStackDepth = 1;
    m[6] = sx;
    m[3] = 0.0f;
    m[7] = 0.0f;
    m[11] = 0.0f;
    m[0] = co * cy - s * sx * sy;
    m[1] = s * cy + co * sx * sy;
    m[2] = -cx * sy;
    m[4] = -s * cx;
    m[5] = co * cx;
    m[8] = co * sy + s * sx * cy;
    m[9] = s * sy - co * sx * cy;
    m[10] = cx * cy;
    m[12] = -c->pos.x * m[0] + -c->pos.y * m[4] + -c->pos.z * m[8];
    m[13] = -c->pos.x * m[1] + -c->pos.y * m[5] + -c->pos.z * m[9];
    m[14] = -c->pos.x * m[2] + -c->pos.y * m[6] + -c->pos.z * m[10];
    m[15] = 1.0f;
    *njMatrixStack = njIdentityMatrix;
    njScale(njMatrixStack, -1.0f, -1.0f, 1.0f);
    njMultiMatrix(njMatrixStack, &njCameraMatrix);
    njViewMatrix = *njMatrixStack;
    njScreen[0] = njScreen[1] / njAspectX / (njTan(c->ang / 2) * 2.0f);
    njCameraScreenX = -c->cx;
    njCameraScreenY = -c->cy;
    thScreenPacketUpdate();
}
