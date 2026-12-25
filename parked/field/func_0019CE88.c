/* PARKED at score 1510: structure and size match; FPU register allocation, the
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
    f32 *p, *q;
    f32 x, y, z;
    f32 tx;
    f32 dx, dy, dz;
    f32 nx, ny, nz;
    f32 dot;
    f32 radius;
    f32 lengthSq;
    f32 length;
    f32 inverse;

    p = (f32 *)pos;
    x = *p++;
    z = p[1];
    y = p[0];
    q = (f32 *)&D_00239DBC;
    tx = *q++;
    nx = c->axis.x;
    ny = c->axis.y;
    nz = c->axis.z;
    dx = tx - x;
    dy = q[0] - y;
    dz = q[1] - z;
    dot = nx * dx + ny * dy + nz * dz;
    radius = c->radius;
    if (dot < 0.0f) {
        dot = -sysSqrtf(fabsf(dot));
    } else {
        dot = sysSqrtf(dot);
    }
    dx -= nx * dot;
    dy -= ny * dot;
    dz -= nz * dot;
    lengthSq = dx * dx + dy * dy + dz * dz;
    length = sysSqrtf(lengthSq);
    inverse = func_00214870(lengthSq);
    if (length <= radius) {
        x += dx;
        y += dy;
        z += dz;
    } else {
        f32 scale = inverse * radius;

        x += dx * scale;
        z += dz * scale;
        y += dy * scale;
    }
    p = (f32 *)pos;
    *p++ = x;
    p[1] = z;
    p[0] = y;
}
