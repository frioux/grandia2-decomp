/* Map collision: the hit areas (Hta) a character can bump into. */
#include "common.h"
#include "field_matrix.h"
#include "slots.h"
#include "field_evtarea.h"

typedef struct {
    f32 x;
    f32 y;
    f32 z;
    f32 w;
} __attribute__((aligned(16))) Vec4;

typedef struct Model {
    u8 pad0[8];
    f32 pos[3];
} Model;

typedef struct Area {
    u8 pad0[7];
    s8 flags;
    u8 pad8[4];
    Model *parent;
    u8 pad10[4];
    f32 pos[3];
    u8 pad20[0xC];
    f32 offset[3];
    s32 turn[3];
    f32 scale[3];
    u8 pad50[4];
    f32 size[3];
} Area;

extern f32 gMapCollEndPoint[3];
s32 MapCollPushCircle(f32 *, f32, f32 *, f32 *, f32);

extern f32 D_00238E78[6][4];
extern f32 D_00246DF8[4];
extern f32 D_00246E08[4];
extern f32 D_00246E18[4];

/* Stops a body moving by v at one box; 1 when it now stands on it and
 * 2 when it slides along a side. */
s32 MapHtaHitBox(f32 *pos, f32 *v, Area *o, f32 h) {
    Vec4 bn, bp;
    f32 *p, *q;
    f32 x, y, z;
    f32 nx, ny, nz;
    f32 cx, cy, cz;
    f32 px, py, pz;
    f32 dx, dy, dz, ty;
    f32 r0x, r0y, r0z;
    f32 r1x, r1y, r1z;
    f32 d, dn, vn, s, k, bd, gy, t;
    s32 i, ground, flags;
    s32 hit;
    f32 best, bv;
    s32 turned, scaled;

    flags = o->flags;
    p = v;
    x = *p++;
    y = *p++;
    z = *p;
    d = x * x + y * y + z * z;
    if (sqrtf(d) < 1.0f) {
        v[0] = 0.0f;
        v[1] = 0.0f;
        v[2] = 0.0f;
        return 0;
    }
    (*(void (**)(void))njPushMatrixExSlot)();
    cx = cy = cz = 0.0f;
    if (o->parent != 0) {
        cx = o->parent->pos[0];
        cy = o->parent->pos[1];
        cz = o->parent->pos[2];
    }
    cx += o->pos[0];
    cy += o->pos[1];
    cz += o->pos[2];
    hit = 0;
    ground = 0;
    best = 0.0f;

    for (i = 0; i < 6; i++) {
        p = D_00238E78[i];
        nx = *p++;
        ny = *p++;
        nz = *p;
        x = o->size[0];
        y = o->size[1];
        z = o->size[2];
        d = 0.5f;
        x *= d;
        y *= d;
        z *= d;
        if (flags & 8) {
            x *= o->scale[0];
            y *= o->scale[1];
            z *= o->scale[2];
        }
        x *= nx;
        y *= ny;
        z *= nz;
        if (flags & 4) {
            f32 ox = o->offset[0] + x;
            f32 oy = o->offset[1] + y;
            f32 oz = o->offset[2] + z;
            q = D_00246E08;
            *q++ = ox;
            *q++ = oy;
            *q++ = oz;
            *q = 1.0f;
            q = D_00246E18;
            *q++ = cx;
            *q++ = cy;
            *q = cz;
            q = D_00246DF8;
            *q++ = nx;
            *q++ = ny;
            *q++ = nz;
            *q = 0.0f;
            njUnitMatrix(0);
            MtxSetTranslationVec(D_00246E18);
            MtxRotateXYZ(o->turn[0], o->turn[1], o->turn[2]);
            MtxTransformFull(D_00246DF8, D_00246DF8);
            p = D_00246DF8;
            nx = *p++;
            ny = *p++;
            nz = *p;
            p = D_00246DF8;
            MtxTransformFull(D_00246E08, p);
            px = *p++;
            __asm__("" : : "f"(px));
            py = *p++;
            pz = *p;
        } else {
            px = x + cx;
            py = y + cy;
            do { pz = z + cz; } while (0);
        }
        p = pos;
        dx = *p++ - px;
        s = *p++ + h;
        dz = *p;
        dy = s - py;
        dz -= pz;
        do {
            if (ny < 0.0f) {
                break;
            }
            if (ny < 0.64278757f) {
                break;
            }
            y = py - (nx * dx + nz * dz) / ny;
            d = y - s + h;
            if (d < 0.0f && d < v[1]) {
                hit = 0;
                break;
            }
            if (d <= 50.1f) {
                gy = d;
                ground = 1;
            }
        } while (0);
        dn = nx * dx + dy * ny + nz * dz;
        p = v;
        x = *p++;
        y = *p++;
        z = *p;
        d = x * nx + y * ny + z * nz;
        s = d;
        vn = -s;
        d = dn - vn;
        if (h < d) {
            hit = 0;
            break;
        }
        if (d < 0.0f) {
            continue;
        }
        if (0.0f < s) {
            continue;
        }
        if (__builtin_fabsf(vn) < 0.001f) {
            continue;
        }
        t = __builtin_fabsf(d);
        if (best < t) {
            best = t;
            bd = dn;
            bn.x = nx;
            bn.y = ny;
            bn.z = nz;
            bv = vn;
            bp.x = px;
            bp.y = py;
            bp.z = pz;
            hit++;
        }
    }
    njPopMatrixEx();
    if (hit == 0) {
        return 0;
    }
    if (ground) {
        v[1] = gy;
        return 1;
    }
    nx = bn.x;
    ny = bn.y;
    nz = bn.z;
    if (bd < h) {
        s = h - bd;
        r1x = x;
        r1y = y;
        r1z = z;
        r0x = nx * s;
        r0y = ny * s;
        r0z = nz * s;
    } else {
        s = (bd - h) / bv;
        k = 1.0f - s;
        r0x = x * s;
        r0y = y * s;
        r1x = x * k;
        r1y = y * k;
        r1z = z * k;
        r0z = z * s;
    }
    d = -bv;
    nx *= d;
    ny *= d;
    nz *= d;
    x -= nx;
    y -= ny;
    z -= nz;
    d = x * x + y * y + z * z;
    if (d < 0.01f) {
        p = v;
        *p++ = r0x;
        *p++ = r0y;
        *p = r0z;
        return 2;
    }
    d = InvSqrt(d);
    x *= d;
    y *= d;
    z *= d;
    d = r1x * x + r1y * y + r1z * z;
    x *= d;
    y *= d;
    z *= d;
    if (ny < 0.64278757f) {
        r0x += x;
        r0y += y;
        r0z += z;
        p = v;
        *p++ = r0x;
        *p++ = r0y;
        *p = r0z;
    } else {
        r0x += x;
        r0y += 0.0f;
        r0z += z;
        p = v;
        *p++ = r0x;
        *p++ = r0y;
        *p = r0z;
    }
    return 2;
}

/* Keeps a circle moving by v from pos out of an upright cylinder. */
s32 MapHtaHitCylinder(f32 *pos, f32 *v, EvtArea *o, f32 r) {
    Vec4 c;
    f32 *ofs;
    f32 radius, height;
    f32 tx, ox, oz, x, z, d, sum, gap, vx, vz, vy, t, k;

    ofs = o->shapeData.cylinder.ofs;
    c.x = o->shapeData.cylinder.ofs[0] + o->pos[0];
    c.y = o->shapeData.cylinder.ofs[1] + o->pos[1];
    c.z = o->shapeData.cylinder.ofs[2] + o->pos[2];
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
s32 MapHtaHitCapsule(f32 *pos, f32 *v, EvtArea *o, f32 r) {
    EvtAreaCapsule *w = &o->shapeData.capsule;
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
