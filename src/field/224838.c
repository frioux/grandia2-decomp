#include "common.h"

typedef struct  {
    f32 x;
    f32 y;
    f32 z;
} S224838Vec;

s32 func_00224838(S224838Vec *tri, S224838Vec *at, f32 *height) {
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
    length = (*(f32 (**)(f32))0x100A4C)(nx * nx + ny * ny + nz * nz);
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

extern S249738 D_249738[4];
extern S212DB8 *func_00212DB8(void);

void func_002249A0(void) {
    S212DB8 *cam;
    S249738 b;
    S249738 a;
    s32 i;
    f32 sa;
    f32 ca;
    f32 sb;
    f32 cb;

    cam = func_00212DB8();
    D_249738[0].x = -32.0f;
    D_249738[0].y = 64.0f;
    D_249738[0].z = 0.0f;
    D_249738[1].x = -32.0f;
    D_249738[1].y = 0.0f;
    D_249738[1].z = 0.0f;
    D_249738[2].x = 32.0f;
    D_249738[2].y = 64.0f;
    D_249738[2].z = 0.0f;
    D_249738[3].x = 32.0f;
    D_249738[3].y = 0.0f;
    D_249738[3].z = 0.0f;
    sa = (*(f32 (**)(s32))0x100598)(-cam->pitch);
    ca = (*(f32 (**)(s32))0x100A44)(-cam->pitch);
    sb = (*(f32 (**)(s32))0x100598)(cam->yaw);
    cb = (*(f32 (**)(s32))0x100A44)(cam->yaw);
    for (i = 0; i < 4; i++) {
        a.x = D_249738[i].x;
        a.y = D_249738[i].y * sa - D_249738[i].z * ca;
        a.z = D_249738[i].y * ca + D_249738[i].z * sa;
        b.x = a.x * sb + a.z * cb;
        b.y = a.y;
        b.z = -(a.x * cb) + a.z * sb;
        D_249738[i].x = b.x;
        D_249738[i].y = b.y;
        D_249738[i].z = b.z;
    }
}
