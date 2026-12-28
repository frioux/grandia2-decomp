/* score 1290. The frame's float registers are handed out differently. */
#include "common.h"

typedef struct Disc {
    u8 pad0[7];
    u8 flags;
    u8 pad8[0xC];
    f32 x;
    f32 y;
    f32 z;
    u8 pad20[0x24];
    f32 sx;
    f32 sy;
    u8 pad4C[8];
    f32 ox;
    f32 oy;
    f32 oz;
    f32 radius;
    f32 height;
} Disc;

typedef struct Vec4 {
    f32 x;
    f32 y;
    f32 z;
    f32 w;
} __attribute__((aligned(16))) Vec4;

f32 func_00214870(f32);

#define SQRT(x) (*(f32 (**)(f32))0x101994)(x)

/* Keeps a circle moving by v from pos out of an upright cylinder. */
s32 func_001DFE78(f32 *pos, f32 *v, Disc *o, f32 r) {
    Vec4 center;
    f32 radius, height;
    f32 *b;
    f32 px, pz, mx, mz, len, out, over, inv;
    f32 tx, tz, d, len2, zero;

    b = &o->ox;
    center.x = o->ox + o->x;
    center.y = o->oy + o->y;
    center.z = o->oz + o->z;
    radius = b[3];
    height = b[4];
    if (o->flags & 8) {
        radius *= o->sx;
        height *= o->sy;
    }
    if (center.y + height < pos[1]) {
        return 0;
    }
    if (pos[1] < center.y - 64.0f) {
        return 0;
    }
    px = pos[0];
    pz = pos[2];
    mx = v[0] + px;
    mz = v[2] + pz;
    px -= center.x;
    mx -= center.x;
    mz -= center.z;
    pz -= center.z;
    len = SQRT(mx * mx + mz * mz);
    if (len < 0.1f) {
        v[0] = 0;
        v[2] = 0;
        return 2;
    }
    out = radius + r;
    over = out - len;
    if (over < 0.0f) {

        return 0;
    }
    if (0.0f < v[0] * px + v[2] * pz) {
        return 0;
    }
    d = mx * v[0] + mz * v[2];
    if (d < 0.0f) {
        inv = over / len;
        v[1] += zero;
        v[2] += mz * inv;
        v[0] += mx * inv;
    } else {
        tx = -v[2];
        tz = v[0];
        len2 = tx * tx + tz * tz;
        if (len2 < 0.1f) {
            v[0] = 0;
        v[2] = 0;
            return 2;
        }
        inv = func_00214870(len2);
        d = mx * tx + mz * tz;
        if (0.0f < d * inv) {
            inv *= out - d * inv;
        } else {
            inv = -inv * (out + d * inv);
        }
        v[0] += tx * inv;
        v[2] += tz * inv;
    }
    return 2;
}
