/* Map collision: the hit areas (Hta) a character can bump into. */
#pragma cc 991111-01
#include "common.h"
#include "slots.h"

typedef struct {
    u8 unk0[0x7];
    u8 flags;
    u8 unk8[0xC];
    f32 pos[3];
    u8 unk20[0x24];
    f32 scale[3];
    u8 unk50[0x4];
    f32 ofs[3];
    f32 radius;
    f32 height;
} Disc;

typedef struct {
    f32 x;
    f32 y;
    f32 z;
    f32 w;
} __attribute__((aligned(16))) Vec4;

typedef struct {
    f32 a[3];
    f32 b[3];
    f32 height;
} Fence;

typedef struct {
    u8 unk0[0x14];
    f32 pos[3];
    u8 unk20[0x34];
    Fence fence;
} Shape;

f32 InvSqrt(f32);
extern f32 gMapCollEndPoint[3];
s32 MapCollPushCircle(f32 *, f32, f32 *, f32 *, f32);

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

/* Keeps a circle of radius r moving by v from pos on its side of a wall (a fence
 * from a to b). Vectors are read and written through p and q. */
s32 MapHtaHitCapsule(f32 *pos, f32 *v, Shape *o, f32 r) {
    Fence *w = &o->fence;
    f32 *p, *q;
    f32 x, y, z;
    f32 dx, dy, dz, len, d, s;
    f32 rx, ry, rz, nx, nz, mx, my, mz, ax, ay, az, tx, tz;

    p = pos;
    q = o->pos;
    x = *p++;
    y = *p++;
    z = *p;
    x -= *q++;
    y -= *q++;
    z -= *q;
    do { /* matching quirk */
        if (!(w->a[1] - 30.0f < y) && !(w->b[1] - 30.0f < y)) {
            return 0;
        }
    } while (0);
    if (!(y < w->a[1] + w->height) && !(y < w->b[1] + w->height)) {
        return 0;
    }
    p = w->a;
    q = w->b;
    dx = *q++ - *p++;
    dy = *q++ - *p++;
    dz = *q - *p;
    d = dx * dx + dz * dz;
    len = sqrtf(d);
    d = InvSqrt(d);
    dx *= d;
    dz *= d;
    q = w->a;
    rx = x - *q++;
    ry = y - *q++;
    rz = z - *q;
    p = w->a;
    ax = *p++;
    ay = *p++;
    az = *p;
    nx = -dz;
    nz = dx;
    d = rx * nx + rz * nz;
    if (d < 0.0f) {
        nz = -nz;
        nx = dz;
    }
    p = v;
    mx = *p++;
    my = *p++;
    mz = *p;
    mx += rx;
    my += ry;
    mz += rz;
    d = mx * nx + mz * nz;
    if (r < d) {
        return 0;
    }
    s = mx * dx + mz * dz;
    if (len < s) {
        p = gMapCollEndPoint;
        *p++ = o->pos[0] + w->b[0];
        *p++ = 0.0f;
        *p = o->pos[2] + w->b[2];
        return MapCollPushCircle(gMapCollEndPoint, 0.0f, v, pos, r);
    }
    if (s < 0.0f) {
        p = gMapCollEndPoint;
        *p++ = o->pos[0] + w->a[0];
        *p++ = 0.0f;
        *p = o->pos[2] + w->a[2];
        return MapCollPushCircle(gMapCollEndPoint, 0.0f, v, pos, r);
    }
    rx = x - ax;
    ry = y - ay;
    rz = z - az;
    d = __builtin_fabsf(nx * rx + nz * rz) - r;
    if (0.0f < d) {
        p = v;
        rx = *p++;
        ry = *p++;
        rz = *p;
        q = v;
        ry = *q++; /* matching quirk: read again, never used */
        s = __builtin_fabsf(nx * rx + nz * rz);
        if (__builtin_fabsf(s) < 0.001f) {
            d = 0.0f;
        } else {
            d /= s;
        }
        mx = d * rx;
        mz = d * rz;
        d = 1.0f - d;
        tx = d * rx;
        tz = d * rz;
        len = dx * tx + dz * tz;
        tx = dx * len;
        tz = dz * len;
        p = v;
        *p++ = mx + tx;
        p++;
        *p = mz + tz;
    } else {
        d = __builtin_fabsf(d);
        p = v;
        rx = *p++;
        ry = *p++;
        rz = *p;
        len = rx * dx + rz * dz;
        tx = dx * len;
        tz = dz * len;
        tx = tx + nx * d;
        tz = tz + nz * d;
        p = v;
        *p++ = tx;
        p++;
        *p = tz;
    }
    return 2;
}
