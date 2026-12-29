/* PARKED at score 610: structure and size match; FPU register allocation, the
 * prologue save order and the load order of gCamFieldEye differ. */
#include "common.h"
#include "slots.h"

typedef struct  {
    f32 x;
    f32 y;
    f32 z;
} Vector;
typedef struct  {
    u8 pad0[0x38];
    Vector axis;
    f32 radius;
} Cylinder;
extern Vector gCamFieldEye;

f32 InvSqrt(f32 x);

void SndEmitterCylinderPosition(Cylinder *c, Vector *pos) {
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
    q = (f32 *) (&gCamFieldEye);
    tx = *(q++);
    do {
        do {
        nx = c->axis.x;
        } while (0);
    }
    while (0);
    do {} while (0);
    do {
    ny = c->axis.y;
    } while (0);
    do {
    }
    while (0);
    tx = tx - x;
    nz = c->axis.z;
    dx = tx;
    dz = q[1] - z;
    dy = q[0] - y;
    dot = ((nx * dx) + (ny * dy)) + (nz * dz);
    radius = c->radius;
    if (dot < 0.0f) {
        dot = -sqrtf(fabsf(dot));
    } else {
        dot = sqrtf(dot);
    }
    dx -= nx * dot;
    dy -= ny * dot;
    dz -= nz * dot;
    lengthSq = ((dx * dx) + (dy * dy)) + (dz * dz);
    length = sqrtf(lengthSq);
    inverse = InvSqrt(lengthSq);
    if (length <= radius) {
        x = x + dx;
        y = y + dy;
        z += dz;
    } else {
        f32 scale = inverse * radius;
        z += dz * scale;
        y += dy * scale;
        x += dx * scale;
    }
    p = (f32 *) pos;
    do {
        *(p++) = x;
    }
    while (0);
    p[1] = z;
    p[0] = y;
}
