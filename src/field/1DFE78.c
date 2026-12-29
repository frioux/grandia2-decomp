#include "common.h"
#include "slots.h"

typedef struct Disc {
    u8 pad0[7];
    u8 flags;
    u8 pad8[0xC];
    f32 pos[3];
    u8 pad20[0x24];
    f32 scale[3];
    u8 pad50[4];
    f32 ofs[3];
    f32 radius;
    f32 height;
} Disc;

typedef struct Vec4 {
    f32 x;
    f32 y;
    f32 z;
    f32 w;
} __attribute__((aligned(16))) Vec4;

f32 InvSqrt(f32);

/* Keeps a circle moving by v from pos out of an upright cylinder. */
s32 MapHtaHitCylinder(f32 *pos, f32 *v, Disc *o, f32 r) {
    Vec4 c;
    f32 *ofs;
    f32 radius, height;
    f32 tx, ox, oz, x, z, d, sum, gap, vx, vz, vy, t, k;

    ofs = o->ofs;
    c.x = o->ofs[0] + o->pos[0];
    c.y = o->ofs[1] + o->pos[1];
    c.z = o->ofs[2] + o->pos[2];
    radius = ofs[3];
    height = ofs[4];
    if (o->flags & 8) {
        radius *= o->scale[0];
        height *= o->scale[1];
    }
    if (c.y + height < pos[1]) {
        return 0;
    }
    if (pos[1] < c.y - 64.0f) {
        return 0;
    }
    ox = pos[0];
    oz = pos[2];
    x = v[0];
    z = v[2];
    x += ox;
    z += oz;
    oz -= c.z;
    x -= c.x;
    z -= c.z;
    ox -= c.x;
    d = sqrtf(x * x + z * z);
    if (d < 0.1f) {
        v[0] = 0.0f;
        v[2] = 0.0f;
        return 2;
    }
    sum = radius + r;
    t = sum - d;
    gap = t;
    if (gap < 0.0f) {
        return 0;
    }
    vx = v[0];
    vy = v[1];
    vz = v[2];
    if (vx * ox + vz * oz > 0.0f) {
        return 0;
    }
    t = x * vx + z * vz;
    if (t < 0.0f) {
        t = gap / d;
        vy += 0.0f;
        v[1] = vy;
        x *= t;
        z *= t;
        vx += x;
        vz += z;
        v[0] = vx;
        v[2] = vz;
    } else {
        k = vx;
        vx = -vz;
        vz = k;
        t = vx * vx + vz * vz;
        if (t < 0.1f) {
            v[0] = 0.0f;
            v[2] = 0.0f;
            return 2;
        }
        t = InvSqrt(t);
        tx = x * vx + z * vz;
        k = tx * t;
        if (k > 0.0f) {
            t = t * (sum - k);
            vx *= t;
            vz *= t;
        } else {
            t = -t * (sum + k);
            vx *= t;
            vz *= t;
        }
        v[0] += vx;
        v[2] += vz;
    }
    return 2;
}
