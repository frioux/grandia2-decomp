#include "common.h"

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

extern f32 D_00238E78[6][4];
extern f32 D_00246DF8[4];
extern f32 D_00246E08[4];
extern f32 D_00246E18[4];

void FieldMatrixTranslate(f32 *);
void FieldMatrixRotate(s32, s32, s32);
void func_002148A8(f32 *, f32 *);
f32 func_00214870(f32);

#define GET(p, v, x, y, z) \
    p = (v);               \
    x = *p++;              \
    y = p[0];              \
    z = p[1]

static inline f32 *put(f32 *p, f32 x, f32 y, f32 z) {
    *p++ = x;
    p[0] = y;
    p[1] = z;
    return p;
}

/* score about 6000. The frame and the flow agree; the pointer the vectors are
 * loaded through, and so the saved registers, differ. */

/* Stops a body moving by a velocity at one box; 1 when it now stands on it and
 * 2 when it slides along a side. */
s32 func_001DF850(f32 *at, f32 *move, Area *o, f32 h) {
    f32 bn[4];
    f32 bp[4];
    f32 *p;
    f32 cx, cy, cz;
    f32 bx, by, bz;
    f32 nx, ny, nz;
    f32 px, py, pz;
    f32 qy;
    f32 dx, dy, dz;
    f32 r0x, r0y, r0z;
    f32 r1x, r1y, r1z;
    f32 ex, ey, ez;
    f32 dn, vn, bd, bv, best, y, gy, k, s;
    s32 turned, scaled;
    s32 ground, hit, i;
    s32 flags;
    Model *m;

    GET(p, move, bx, by, bz);
    flags = o->flags;
    if ((*(f32 (**)(f32))0x101994)(bx * bx + by * by + bz * bz) < 1.0f) {
        move[2] = 0;
        move[0] = 0;
        move[1] = 0;
        return 0;
    }
    (*(void (**)(void))0x10087C)();
    cx = cy = cz = 0;
    m = o->parent;
    if (m != 0) {
        cx = m->pos[0];
        cy = m->pos[1];
        cz = m->pos[2];
    }
    cx += o->pos[0];
    cy += o->pos[1];
    cz += o->pos[2];
    turned = flags & 4;
    scaled = flags & 8;
    hit = 0;
    ground = 0;
    best = 0;
    for (i = 0; i < 6; i++) {
        bx = o->size[0] * 0.5f;
        by = o->size[1] * 0.5f;
        bz = o->size[2] * 0.5f;
        GET(p, D_00238E78[i], nx, ny, nz);
        if (scaled) {
            bx *= o->scale[0];
            by *= o->scale[1];
            bz *= o->scale[2];
        }
        bx *= nx;
        by *= ny;
        bz *= nz;
        if (turned) {
            p = put(D_00246E08, o->offset[0] + bx, o->offset[1] + by, o->offset[2] + bz);
            p[2] = 1.0f;
            p = put(D_00246E18, cx, cy, cz);
            p = put(D_00246DF8, nx, ny, nz);
            p[2] = 0;
            (*(void (**)(s32))0x100A98)(0);
            FieldMatrixTranslate(D_00246E18);
            FieldMatrixRotate(o->turn[0], o->turn[1], o->turn[2]);
            func_002148A8(D_00246DF8, D_00246DF8);
            GET(p, D_00246DF8, nx, ny, nz);
            func_002148A8(D_00246E08, D_00246DF8);
            GET(p, D_00246DF8, px, py, pz);
        } else {
            px = bx + cx;
            py = by + cy;
            pz = bz + cz;
        }
        p = at;
        dx = *p++;
        qy = p[0];
        dz = p[1];
        dx -= px;
        qy += h;
        dz -= pz;
        dy = qy - py;
        if (!(ny < 0.0f) && !(ny < 0.64278757f)) {
            y = py - (nx * dx + nz * dz) / ny - qy + h;
            if (y < 0.0f) {
                if (y < move[1]) {
                    hit = 0;
                    goto skip;
                }
                if (y <= 50.1f) {
                    gy = y;
                    goto set;
                }
            } else if (y <= 50.1f) {
                gy = y;
            set:
                ground = 1;
            }
        skip:;
        }
        dn = nx * dx + dy * ny + nz * dz;
        GET(p, move, bx, by, bz);
        s = bx * nx + by * ny + bz * nz;
        vn = -s;
        y = dn - vn;
        if (h < y) {
            hit = 0;
            break;
        }
        if (y < 0.0f) {
            continue;
        }
        if (0.0f < s) {
            continue;
        }
        if (__builtin_fabsf(vn) < 0.001f) {
            continue;
        }
        y = __builtin_fabsf(y);
        if (best < y) {
            bd = dn;
            bn[0] = nx;
            best = y;
            bn[1] = ny;
            bn[2] = nz;
            bv = vn;
            bp[0] = px;
            hit++;
            bp[1] = py;
            bp[2] = pz;
        }
    }
    (*(void (**)(void))0x10080C)();
    if (hit == 0) {
        return 0;
    }
    if (ground) {
        move[1] = gy;
        return 1;
    }
    nx = bn[0];
    ny = bn[1];
    nz = bn[2];
    if (bd < h) {
        k = h - bd;
        r1x = bx;
        r1y = by;
        r1z = bz;
        r0x = nx * k;
        r0y = ny * k;
        r0z = nz * k;
    } else {
        k = (bd - h) / bv;
        r0x = bx * k;
        r0y = by * k;
        r0z = bz * k;
        s = 1.0f - k;
        r1x = bx * s;
        r1y = by * s;
        r1z = bz * s;
    }
    s = -bv;
    nx *= s;
    ny *= s;
    nz *= s;
    ex = bx - nx;
    ey = by - ny;
    ez = bz - nz;
    y = ex * ex + ey * ey + ez * ez;
    if (y < 0.01f) {
        p = put(move, r0x, r0y, r0z);
        return 2;
    }
    s = func_00214870(y);
    ex *= s;
    ey *= s;
    ez *= s;
    s = r1x * ex + r1y * ey + r1z * ez;
    ex *= s;
    ey *= s;
    ez *= s;
    if (!(ny < 0.64278757f)) {
        ey = 0.0f;
    }
    r0x += ex;
    r0y += ey;
    r0z += ez;
    p = put(move, r0x, r0y, r0z);
    return 2;
}
