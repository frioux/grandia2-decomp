#include "common.h"
#include "slots.h"

typedef struct  {
    f32 x;
    f32 y;
    f32 z;
} S224838Vec;

s32 FldRainTriHeight(S224838Vec *tri, S224838Vec *at, f32 *height) {
    f32 ax;
    f32 ay;
    f32 az;
    f32 bx;
    f32 by;
    f32 nx;
    f32 ny;
    f32 nz;
    f32 length;
    ax = tri[1].x - tri[0].x;
    ay = tri[1].y - tri[0].y;
    az = tri[1].z - tri[0].z;
    bx = tri[2].x - tri[0].x;
    by = tri[2].y - tri[0].y;
    nx = (ay * (tri[2].z - tri[0].z)) - (az * by);
    nz = (ax * by) - (ay * bx);
    ny = (az * bx) - (ax * (tri[2].z - tri[0].z));
    length = njSqrt(nx * nx + ny * ny + nz * nz);
    if (ny == 0.0f || length == 0.0f) {
        return 0;
    }
    if (__builtin_fabsf(ny / length) < 0.1736) {
        return 0;
    }
    *height = ((((-nx) * (at->x - tri->x)) - (nz * (at->z - tri->z))) / ny) + tri->y;
    return 1;
}

typedef struct {
    f32 x;
    f32 y;
    f32 z;
} S249738;

typedef struct {
    u8 pad0[0x54];
    s32 pitch;
    s32 yaw;
} S212DB8;

extern S249738 gFldRainSplashCorners[4];
extern S212DB8 *CamGet(void);

void FldRainDropQuadBuild(void) {
    S212DB8 *cam;
    S249738 b;
    S249738 a;
    s32 i;
    f32 sa;
    f32 ca;
    f32 sb;
    f32 cb;

    cam = CamGet();
    gFldRainSplashCorners[0].x = -32.0f;
    gFldRainSplashCorners[0].y = 64.0f;
    gFldRainSplashCorners[0].z = 0.0f;
    gFldRainSplashCorners[1].x = -32.0f;
    gFldRainSplashCorners[1].y = 0.0f;
    gFldRainSplashCorners[1].z = 0.0f;
    gFldRainSplashCorners[2].x = 32.0f;
    gFldRainSplashCorners[2].y = 64.0f;
    gFldRainSplashCorners[2].z = 0.0f;
    gFldRainSplashCorners[3].x = 32.0f;
    gFldRainSplashCorners[3].y = 0.0f;
    gFldRainSplashCorners[3].z = 0.0f;
    sa = njCos(-cam->pitch);
    ca = njSin(-cam->pitch);
    sb = njCos(cam->yaw);
    cb = njSin(cam->yaw);
    for (i = 0; i < 4; i++) {
        a.x = gFldRainSplashCorners[i].x;
        a.y = gFldRainSplashCorners[i].y * sa - gFldRainSplashCorners[i].z * ca;
        a.z = gFldRainSplashCorners[i].y * ca + gFldRainSplashCorners[i].z * sa;
        b.x = a.x * sb + a.z * cb;
        b.y = a.y;
        b.z = -(a.x * cb) + a.z * sb;
        gFldRainSplashCorners[i].x = b.x;
        gFldRainSplashCorners[i].y = b.y;
        gFldRainSplashCorners[i].z = b.z;
    }
}
