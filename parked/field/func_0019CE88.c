/* PARKED at score 730: structure and size match; FPU register allocation, the
 * prologue save order and the load order of D_00239DBC differ. */
#include "common.h"

typedef struct {
    f32 x, y, z;
} Vector;

typedef struct {
    u8 pad0[0x38];
    Vector axis;
    f32 radius;
} Cylinder;

extern Vector D_00239DBC;

#define sysSqrtf (*(f32 (**)(f32))0x101994)

f32 func_00214870(f32 x); /* 1 / sqrt */

void func_0019CE88(Cylinder *c, Vector *pos) {
    f32 *p;
    f32 *q;
    f32 x;
    f32 y;
    f32 z;
    f32 tx;
    f32 dx;
    f32 dy;
    f32 dz;
    f32 nx;
    f32 ny;
    f32 nz;
    f32 dot;
    f32 radius;
    f32 lengthSq;
    f32 length;
    f32 inverse;
    p = (f32 *) pos;
    x = *(p++);
    y = p[0];
    z = p[1];
    q = (f32 *) (&D_00239DBC);
    tx = *(q++);
    do {
        nx = c->axis.x;
    }
    while (0);
    ny = c->axis.y;
    tx = tx - x;
    nz = c->axis.z;
    dx = tx;
    dz = q[1] - z;
    dy = q[0] - y;
    do {
    } while (0);
    dot = ((nx * dx) + (ny * dy)) + (nz * dz);
    radius = c->radius;
    if (dot < 0.0f) {
        dot = -(*((f32 (**)(f32)) 0x101994))(fabsf(dot));
    } else {
        dot = (*((f32 (**)(f32)) 0x101994))(dot);
    }
    dy -= ny * dot;
    dx -= nx * dot;
    dz -= nz * dot;
    lengthSq = ((dx * dx) + (dy * dy)) + (dz * dz);
    length = (*((f32 (**)(f32)) 0x101994))(lengthSq);
    inverse = func_00214870(lengthSq);
    if (length <= radius) {
        x += dx;
        y += dy;
        z += dz;
    } else {
        f32 scale = inverse * radius;
        z += dz * scale;
        x += dx * scale;
        y += dy * scale;
    }
    p = (f32 *) pos;
    do {
        *(p++) = x;
    }
    while (0);
    p[1] = z;
    p[0] = y;
}
