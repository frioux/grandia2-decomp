/* Map collision: moving a sphere, and the tests against single polygons and border lines. */
#pragma cc 991111-01
#include "common.h"
#include "field_matrix.h"
#include "slots.h"
#include "field_mappoly.h"

typedef struct {
    f32 x;
    f32 y;
    f32 z;
} Vec3;

typedef struct {
    s32 count;
    void *items[1];
} PolyList;

typedef struct {
    f32 x;
    f32 y;
    f32 z;
} VuVec3;

typedef f32 FVECTOR[4];

/* a triangle stored as vectors */
typedef struct MapPolyTriVu {
    FVECTOR v0;
    f32 e1[3];
    FVECTOR e2;
    FVECTOR normal;
    s32 kind;
    u8 pad44[0xC];
} MapPolyTriVu;

typedef struct {
    VuVec3 *p0;
    VuVec3 *p1;
    f32 dx;
    f32 dz;
    f32 len;
} BorderWall;

typedef struct {
    f32 center[3];
    f32 radius;
} Circle;

typedef struct {
    u8 unk0[0x6];
    s8 type;
} Op;

extern PolyList *gEvtAreaNearList;
extern s32 mapPolyHitFlags;
extern s8 gFieldCollisionMode;
void *MapSphereMoveByHeight(f32 *pos, f32 *move, f32 r);
void *MapCollMove(f32 *pos, f32 *move, f32 r);
extern s32 gMapCollFlags;
void DbgDrawTriangle(f32 *, f32 *, f32 *, u32);
extern f32 gMapWallEndPoint[];
void DbgDrawSphere(f32 *, u32, f32);
s32 MapHtaHitBox(void *, void *, Op *);
s32 MapHtaHitCapsule(void *, void *, Op *);
s32 MapHtaHitCylinder(void *, void *, Op *);

s32 MapHtaHitArea(void *a, void *b, Op *c, f32 r);
s32 MapCollPushCircle(f32 *c, f32 radius, f32 *v, f32 *pos, f32 r);

void *MapCollSlideHtas(f32 *v, Vec3 *pos, f32 r) {
    Vec3 cur;
    s32 hits, i, n, hit;
    void *floor, *poly;
    f32 px, py, pz, x, y, z;
    f32 *p, *q;

    q = v;
    p = &cur.x;
    *p++ = *q++;
    *p++ = *q++;
    *p = *q;
    hits = 0;
    floor = 0;
    py = 0.0f;
    pz = 0.0f;
    px = 0.0f;
    n = gEvtAreaNearList->count;
    for (i = 0; i < n; i++) {
        poly = gEvtAreaNearList->items[i];
        hit = MapHtaHitArea(pos, &cur, poly, r + 5.0f);
        if (hit != 0) {
            x = cur.x;
            y = cur.y;
            z = cur.z;
            if (hit & 1) {
                floor = poly;
            }
            mapPolyHitFlags |= hit;
            if (px * x + py * y + pz * z > 0.0f) {
                hits++;
            }
            px = x;
            py = y;
            pz = z;
        }
    }
    if (hits >= 2) {
        p = v;
        *p++ = 0;
        *p++ = 0;
        *p = 0;
        return 0;
    }
    p = v;
    q = &cur.x;
    *p++ = *q++;
    *p++ = *q++;
    *p = *q;
    return floor;
}

/* Moves a sphere the way the current mode asks. */
void *MapSphereMove(f32 *pos, f32 *move, f32 r) {
    s32 buf[4];

    switch (gFieldCollisionMode) {
    case 0:
        return buf;
    case 1:
        return MapSphereMoveByHeight(pos, move, r);
    case 2:
        return MapCollMove(pos, move, r);
    }
}

/* Whether a circle of radius r at pos + move is over a triangle (any of its edges for a steep one). */
s32 MapPolyHitTest(f32 *pos, f32 *move, f32 r, MapPoly *t) {
    f32 a[4];
    f32 b[4];
    f32 px, py, pz;
    f32 e1x, e1y, e1z;
    f32 e2x, e2y, e2z;
    f32 nx, ny, nz;
    f32 tx, ty, tz;
    f32 inv, d, dist, dx, dy, dz;
    f32 *v0 = &t->p0.x;
    f32 *p;

    p = pos;
    px = *p++;
    py = *p++;
    pz = *p;
    e1x = t->e1.x;
    e1y = t->e1.y;
    e1z = t->e1.z;
    e2x = t->e2.x;
    e2y = t->e2.y;
    e2z = t->e2.z;
    nx = t->n.x;
    ny = t->n.y;
    nz = t->n.z;
    p = move;
    px += *p++;
    py += *p++;
    pz += *p;
    px -= t->p0.x;
    py -= t->p0.y;
    pz -= t->p0.z;
    if (__builtin_fabsf(ny) < 0.2f) {
        d = nx * px + ny * py + nz * pz;
        if (d < 0.0f) {
            return 0;
        }
        if (r < d) {
            return 0;
        }
        tx = e1y * nz - e1z * ny;
        ty = e1z * nx - e1x * nz;
        tz = e1x * ny - e1y * nx;
        inv = InvSqrt(tx * tx + ty * ty + tz * tz);
        inv *= px * tx + py * ty + pz * tz;
        if (r < inv) {
            return 0;
        }
        tx = ny * e2z - nz * e2y;
        ty = nz * e2x - nx * e2z;
        tz = nx * e2y - ny * e2x;
        inv = InvSqrt(tx * tx + ty * ty + tz * tz);
        inv *= px * tx + py * ty + pz * tz;
        if (r < inv) {
            return 0;
        }
        px -= e1x;
        py -= e1y;
        pz -= e1z;
        dx = e2x - e1x;
        dy = e2y - e1y;
        dz = e2z - e1z;
        tx = dy * nz - dz * ny;
        ty = dz * nx - dx * nz;
        tz = dx * ny - dy * nx;
        inv = InvSqrt(tx * tx + ty * ty + tz * tz);
        dist = (px * tx + py * ty + pz * tz) * inv;
        if (r < dist) {
            return 0;
        }
    } else if (0.0f < ny) {
        tx = -e1z;
        tz = e1x;
        inv = InvSqrt(tx * tx + tz * tz);
        dist = (tx * px + tz * pz) * inv;
        if (r < dist) {
            return 0;
        }
        tx = e2z;
        tz = -e2x;
        inv = InvSqrt(tx * tx + tz * tz);
        dist = (tx * px + tz * pz) * inv;
        if (r < dist) {
            return 0;
        }
        px -= e1x;
        pz -= e1z;
        inv = e2x - e1x;
        tz = e2z - e1z;
        tx = -tz;
        tz = inv;
        inv = InvSqrt(tx * tx + tz * tz);
        dist = (tx * px + tz * pz) * inv;
        if (r < dist) {
            return 0;
        }
    } else {
        tx = e1z;
        tz = -e1x;
        inv = InvSqrt(tx * tx + tz * tz);
        dist = (tx * px + tz * pz) * inv;
        if (r < dist) {
            return 0;
        }
        tx = -e2z;
        tz = e2x;
        inv = InvSqrt(tx * tx + tz * tz);
        dist = (tx * px + tz * pz) * inv;
        if (r < dist) {
            return 0;
        }
        px -= e1x;
        pz -= e1z;
        tx = e2z - e1z;
        inv = e2x - e1x;
        tz = -inv;
        inv = InvSqrt(tx * tx + tz * tz);
        dist = (tx * px + tz * pz) * inv;
        if (r < dist) {
            return 0;
        }
    }
    if (gMapCollFlags != 0) {
        p = &t->p0.x;
        a[0] = e1x + *p++;
        a[1] = e1y + *p++;
        a[2] = e1z + *p;
        p = &t->p0.x;
        b[0] = e2x + *p++;
        b[1] = e2y + *p++;
        b[2] = e2z + *p;
        DbgDrawTriangle(v0, a, b, 0xFF00C0C0);
    }
    return 1;
}

/* Keeps a sphere of radius r moving by v from pos in front of a face. */
s32 MapPolyWallSlide(f32 *pos, f32 *v, MapPoly *face, f32 r) {
    f32 *p;
    f32 dx, dy, dz, before;
    f32 hx, hy, hz, rx, ry, rz;
    f32 nx, ny, nz, k, d;
    f32 x, y, z;
    f32 t;
    s32 hit;
    s32 unused[4]; /* the frame has room for it */

    hit = 0;
    do { /* left by break, with nothing hit */
        p = pos;
        nx = face->n.x;
        ny = face->n.y;
        nz = face->n.z;
        dx = *p++;
        dy = *p++;
        dz = *p;
        dx -= face->p0.x;
        dy -= face->p0.y;
        dz -= face->p0.z;
        d = dx * nx + dy * ny + dz * nz;
        before = d;
        if (before < 0.0f) {
            break;
        }
        p = v;
        x = *p++;
        y = *p++;
        k = *p;
        x += dx;
        y += dy;
        k += dz;
        d = x * nx + y * ny + k * nz;
        if (r < d) {
            break;
        }
        d = before;
        if (d < r) {
            k = r - d;
            hx = nx * k;
            hy = ny * k;
            hz = nz * k;
            p = v;
            rx = *p++;
            ry = *p++;
            rz = *p;
        } else {
            p = v;
            x = *p++;
            y = *p++;
            k = *p;
            t = x * nx + y * ny + k * nz;
            k = __builtin_fabsf(t);
            if (__builtin_fabsf(k) < 0.01f) {
                break;
            }
            p = v;
            hx = *p++;
            hy = *p++;
            hz = *p;
            k = (d - r) / k;
            p = v;
            rx = *p++;
            ry = *p++;
            rz = *p;
            hx *= k;
            hy *= k;
            hz *= k;
            k = 1.0f - k;
            rx *= k;
            ry *= k;
            rz *= k;
        }
        k = nx;
        nx = -nz;
        nz = k;
        d = rx * nx + rz * nz;
        if (d < 0.0f) {
            nx = -nx;
            nz = -k;
        }
        k = 1.0f / sqrtf(nx * nx + nz * nz);
        d = (nx * rx + nz * rz) * k;
        k *= d;
        rx = nx * k;
        rz = nz * k;
        p = v;
        *p++ = hx + rx;
        *p++ = hy + ry;
        *p = hz + rz;
        hit = face->attr;
    } while (0);
    return hit;
}

inline static f32 Max(f32 a, f32 b) {
    if (a < b) {
        a = b;
    }
    return a;
}

f32 MapPolyHeightAt(VuVec3 *a, MapPoly *p) {
    f32 ny;
    f32 an;
    f32 dz;
    f32 z;
    f32 dx;
    f32 lo;
    f32 hi;
    f32 nx;
    f32 nz;
    f32 y;
    f32 h;
    f32 mx;
    f32 mn;
    s32 unused[4];
    ny = p->n.y;
    dx = a->x - p->p0.x;
    lo = p->e1.y;
    an = __builtin_fabsf(ny);
    hi = p->e2.y;
    nx = p->n.x;
    nz = p->n.z;
    y = p->p0.y;
    dz = a->z - p->p0.z;
    if (an >= 0.6427876f) {
        h = (-((nx * dx) + (nz * dz))) / ny;
        return h + y;
    }
    z = 0.0f;
    if (an < 0.17f) {
        h = z;
        if (z < lo) {
            h = lo;
        }
        if (h < hi) {
            h = hi;
        }
        return h + y;
    }
    h = (-((nx * dx) + (nz * dz))) / ny;
    mx = z;
    if (z < lo) {
        mx = lo;
    }
    if (mx < hi) {
        mx = hi;
    }
    if (mx < h) {
        return mx + y;
    }
    mn = 0.0f;
    if (lo < 0.0f) {
        mn = lo;
    }
    if (hi < mn) {
        mn = hi;
    }
    if (h < mn) {
        return mn + y;
    }
    return h + y;
}

f32 MapPolyNearestVertexHeight(VuVec3 *a, MapPolyTriVu *p) {
    f32 dx;
    f32 dz;
    f32 y;
    f32 vy;
    f32 d;
    f32 best;
    f32 t;
    f32 x;
    f32 z;
    f32 h;
    dx = a->x - p->v0[0x1];
    dz = a->z - p->v0[0x3];
    h = (y = p->v0[0x2]);
    vy = p->e1[1];
    best = (dx * dx) + (dz * dz);
    x = p->e1[0];
    z = p->e1[2];
    t = x - dx;
    d = t * t;
    t = z - dz;
    d += t * t;
    if (d < best) {
        h = vy + y;
        best = d;
    }
    x = p->e2[0];
    z = p->e2[2];
    t = x - dx;
    d = t * t;
    t = z - dz;
    d += t * t;
    vy = p->e2[1];
    if (d < best) {
        h = vy + y;
    }
    return h;
}

/* Whether a sphere touches the one around a triangle. */
s32 MapPolyBoundsTouchSphere(f32 *pos, MapPoly *t, f32 r) {
    f32 cx, cy, cz;
    f32 x, y, z;
    f32 d;

    cx = t->e1.x;
    cy = t->e1.y;
    cz = t->e1.z;
    x = t->e2.x;
    y = t->e2.y;
    z = t->e2.z;
    cx += x;
    cy += y;
    cz += z;
    cx *= 0.3333334f;
    cy *= 0.3333334f;
    cz *= 0.3333334f;
    x = pos[0];
    y = pos[1];
    z = pos[2];
    x -= t->p0.x;
    y -= t->p0.y;
    z -= t->p0.z;
    x -= cx;
    y -= cy;
    z -= cz;
    d = sqrtf(x * x + y * y + z * z) - r;
    if (d < sqrtf(cx * cx + cy * cy + cz * cz)) {
        return 1;
    }
    x = t->e1.x;
    y = t->e1.y;
    z = t->e1.z;
    x -= cx;
    y -= cy;
    z -= cz;
    if (d < sqrtf(x * x + y * y + z * z)) {
        return 1;
    }
    x = t->e2.x;
    y = t->e2.y;
    z = t->e2.z;
    x -= cx;
    y -= cy;
    z -= cz;
    if (d < sqrtf(x * x + y * y + z * z)) {
        return 1;
    }
    return 0;
}

s32 MapPolyPlaneTouchSphere(f32 *v, MapPoly *t, f32 d) {
    f32 x;
    f32 y;
    f32 z;
    f32 nx;
    f32 ny;
    f32 nz;
    f32 s;
    f32 dot;
    f32 ax, ay, az, bx, by, bz;
    x = v[0];
    y = v[1];
    z = v[2];
    x -= t->p0.x;
    y -= t->p0.y;
    z -= t->p0.z;
    ax = t->e1.x;
    ay = t->e1.y;
    az = t->e1.z;
    bx = t->e2.x;
    by = t->e2.y;
    bz = t->e2.z;
    nx = ay * bz - az * by;
    ny = az * bx - ax * bz;
    nz = ax * by - ay * bx;
    s = InvSqrt(((nx * nx) + (ny * ny)) + (nz * nz));
    nx *= s;
    ny *= s;
    nz *= s;
    t->n.x = nx;
    t->n.y = ny;
    t->n.z = nz;
    dot = __builtin_fabsf(((x * nx) + (y * ny)) + (z * nz));
    if (d < dot) {
        return 0;
    }
    return 1;
}

/* Keeps a circle of radius r moving by v from pos on its side of a wall. */
s32 MapBorderSlideWall(BorderWall *w, VuVec3 *v, VuVec3 *pos, f32 r) {
    f32 dx;
    f32 dz;
    f32 px;
    f32 pz;
    f32 nx;
    f32 rx;
    f32 rz;
    f32 nz;
    f32 t;
    f32 s;
    f32 d;
    f32 ex;
    f32 ez;
    f32 a;
    f32 b;
    f32 vx;
    f32 vz;
    f32 *p;
    dz = w->dz;
    dx = w->dx;
    p = (f32 *)w->p0;
    px = p[0];
    rx = pos->x - px;
    pz = p[2];
    rz = pos->z - pz;
    nx = -dz;
    nz = dx;
    t = (rx * nx) + (rz * nz);
    if (t < 0.0f) {
        nz = -nz;
        nx = dz;
    }
    vx = v->x;
    vz = v->z;
    ex = vx + rx;
    ez = vz + rz;
    t = (ex * nx) + (ez * nz);
    if (r < t) {
        return 0;
    }
    t = w->len;
    s = (ex * dx) + (ez * dz);
    if (t < s) {
        p = gMapWallEndPoint;
        *p++ = px + dx * t;
        *p++ = 0.0f;
        *p = pz + dz * t;
        return MapCollPushCircle(p - 2, 0.0f, v, pos, r);
    }
    if (s < 0.0f) {
        p = gMapWallEndPoint;
        *p++ = px + dx * t;
        *p++ = 0.0f;
        *p = pz + dz * t;
        return MapCollPushCircle(p - 2, 0.0f, v, pos, r);
    }
    s = __builtin_fabsf((nx * rx) + (nz * rz));
    d = s - r;
    do { /* matching quirk */
        if (d > 0.0f) {
            s = __builtin_fabsf((nx * vx) + (nz * vz));
            if (__builtin_fabsf(s) < 0.001f) {
                d = 0.0f;
            } else {
                d = d / s;
            }
            ex = d * vx;
            ez = d * vz;
            d = 1.0f - d;
            b = d * vx;
            a = d * vz;
            t = (dx * b) + (dz * a);
            b = dx * t;
            a = dz * t;
            v->z = ez + a;
            v->x = ex + b;
        } else {
            d = __builtin_fabsf(d);
            t = (vx * dx) + (vz * dz);
            b = dx * t;
            a = dz * t;
            b = b + (nx * d);
            a = a + (nz * d);
            v->z = a;
            v->x = b;
        }
    } while (0);
    return 1;
}

/* Keeps a circle of radius r moving by v from pos out of a round wall. */
s32 MapBorderSlideCircle(Circle *wall, f32 *v, f32 *pos, f32 r) {
    return MapCollPushCircle(wall->center, wall->radius, v, pos, r);
}

/* Keeps a circle of radius r moving by v from pos out of another circle. */
s32 MapCollPushCircle(f32 *c, f32 radius, f32 *v, f32 *pos, f32 r) {
    f32 tx, ox, oz, x, z, d, sum, gap, vx, vz, vy, t, k;

    ox = pos[0];
    oz = pos[2];
    x = v[0];
    z = v[2];
    x += ox;
    z += oz;
    ox -= c[0];
    x -= c[0];
    z -= c[2];
    oz -= c[2];
    d = sqrtf(x * x + z * z);
    if (d < 0.001f) {
        v[0] = 0.0f;
        v[2] = 0.0f;
        return 1;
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
        if (t < 0.001f) {
            v[0] = 0.0f;
            v[2] = 0.0f;
            return 1;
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
    if (gMapCollFlags != 0) {
        DbgDrawSphere(c, 0xFFC0C000, r);
    }
    return 1;
}

s32 MapHtaHitArea(void *a, void *b, Op *c, f32 r) {
    switch (c->type) {
    case 0:
        return MapHtaHitBox(a, b, c);
    case 1:
        return MapHtaHitCapsule(a, b, c);
    case 2:
        return MapHtaHitCylinder(a, b, c);
    case 3:
        return 1;
    }
}
