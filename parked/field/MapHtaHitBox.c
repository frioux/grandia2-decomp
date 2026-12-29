/* score 40: the two loads of px and pz after the second MtxTransformFull are swapped,
 * and px stands for a temporary in the slide (f7, the disc has f1).
 * The plain s = (bd - h) / bv gives f1, but then px and pz tie and swap registers (50): both follow if
 * the first scheduling pass had px's load before pz's. Forms of the loads, do-while weights: no.
 * Sixteen forms of those loads, each with one or two statements in a do-while (0): none below 50. */
#pragma cc 991111-01
#include "common.h"
#include "slots.h"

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

typedef struct Vec4 {
    f32 x, y, z, w;
} __attribute__((aligned(16))) Vec4;

extern f32 D_00238E78[6][4];
extern f32 D_00246DF8[4];
extern f32 D_00246E08[4];
extern f32 D_00246E18[4];

void MtxSetTranslationVec(f32 *);
void MtxRotateXYZ(s32, s32, s32);
void MtxTransformFull(f32 *, f32 *);
f32 InvSqrt(f32);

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
        px = bd - h;
        s = px / bv;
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
