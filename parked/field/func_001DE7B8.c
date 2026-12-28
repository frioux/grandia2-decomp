#include "common.h"

typedef struct Tri {
    s32 kind;
    f32 v0[3];
    f32 e1[3];
    f32 e2[3];
    f32 n[3];
} Tri;

extern s32 D_00246E34;

f32 func_00214870(f32);
void func_00232F68(f32 *, f32 *, f32 *, u32);

/* score 1135. The registers of the point and of the normal differ, and the loads
 * of the move are ordered otherwise. */

/* Whether a circle of radius r that moves from pos reaches a triangle. */
s32 func_001DE7B8(f32 *pos, f32 *move, f32 r, Tri *t) {
    f32 a[4];
    f32 b[4];
    f32 px;
    f32 py;
    f32 pz;
    f32 e1x;
    f32 e1y;
    f32 e1z;
    f32 e2x;
    f32 e2y;
    f32 e2z;
    float new_var;
    f32 nx;
    f32 ny;
    f32 nz;
    f32 tx;
    f32 ty;
    f32 tz;
    f32 inv;
    f32 d;
    f32 *v0 = t->v0;
    e1x = t->e1[0];
    e1y = t->e1[1];
    e1z = t->e1[2];
    e2x = t->e2[0];
    e2y = t->e2[1];
    e2z = t->e2[2];
    nx = t->n[0];
    ny = t->n[1];
    nz = t->n[2];
    px = *(pos++);
    py = pos[0];
    pz = pos[1];
    px += *(move++);
    py += move[0];
    pz += move[1];
    px -= t->v0[0];
    py -= t->v0[1];
    pz -= t->v0[2];
    if (__builtin_fabsf(ny) < 0.2f) {
        d = ((nx * px) + (ny * py)) + (nz * pz);
        if (d < 0.0f) {
            return 0;
        }
        if (r < d) {
            return 0;
        }
        tx = (e1y * nz) - (e1z * ny);
        ty = (e1z * nx) - (e1x * nz);
        tz = (e1x * ny) - (e1y * nx);
        inv = func_00214870(((tx * tx) + (ty * ty)) + (tz * tz));
        if (r < (inv * (((px * tx) + (py * ty)) + (pz * tz)))) {
            return 0;
        }
        tx = (ny * e2z) - (nz * e2y);
        ty = (nz * e2x) - (nx * e2z);
        tz = (nx * e2y) - (ny * e2x);
        inv = func_00214870(((tx * tx) + (ty * ty)) + (tz * tz));
        if (r < (inv * (((px * tx) + (py * ty)) + (pz * tz)))) {
            return 0;
        }
        px -= e1x;
        py -= e1y;
        new_var = e2x - e1x;
        pz -= e1z;
        tx = ((e2y - e1y) * nz) - ((e2z - e1z) * ny);
        ty = ((e2z - e1z) * nx) - ((e2x - e1x) * nz);
        tz = (new_var * ny) - ((e2y - e1y) * nx);
        inv = func_00214870(((tx * tx) + (ty * ty)) + (tz * tz));
        if (r < (inv * (((px * tx) + (py * ty)) + (pz * tz)))) {
            return 0;
        }
    } else
        if (0.0f < ny) {
        tx = -e1z;
        tz = e1x;
        inv = func_00214870((tx * tx) + (tz * tz));
        if (r < (inv * ((tx * px) + (tz * pz)))) {
            return 0;
        }
        tx = e2z;
        tz = -e2x;
        inv = func_00214870((tx * tx) + (tz * tz));
        if (r < (inv * ((tx * px) + (tz * pz)))) {
            return 0;
        }
        px -= e1x;
        pz -= e1z;
        tx = -(e2z - e1z);
        tz = e2x - e1x;
        inv = func_00214870((tx * tx) + (tz * tz));
        if (r < (inv * ((tx * px) + (tz * pz)))) {
            return 0;
        }
    } else {
        tx = e1z;
        tz = -e1x;
        inv = func_00214870((tx * tx) + (tz * tz));
        if (r < (inv * ((tx * px) + (tz * pz)))) {
            return 0;
        }
        tx = -e2z;
        tz = e2x;
        inv = func_00214870((tx * tx) + (tz * tz));
        if (r < (inv * ((tx * px) + (tz * pz)))) {
            return 0;
        }
        px -= e1x;
        pz -= e1z;
        tx = e2z - e1z;
        tz = -(e2x - e1x);
        inv = func_00214870((tx * tx) + (tz * tz));
        if (r < (inv * ((tx * px) + (tz * pz)))) {
            return 0;
        }
    }
    if (D_00246E34 != 0) {
        a[0] = e1x + t->v0[0];
        a[1] = e1y + t->v0[1];
        a[2] = e1z + t->v0[2];
        b[0] = e2x + t->v0[0];
        b[1] = e2y + t->v0[1];
        b[2] = e2z + t->v0[2];
        func_00232F68(v0, a, b, 0xFF00C0C0);
    }
    return 1;
}
