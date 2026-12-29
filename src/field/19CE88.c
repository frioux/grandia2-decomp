#include "common.h"
#include "field_matrix.h"
#include "slots.h"
#include "snd_manager.h"

extern f32 gCamFieldEye[3]; /* where the sounds are heard from */


/* The point of a cylinder nearest the listener, relative to `position`. */
void SndEmitterCylinderPosition(SndEmitter *emitter, f32 *position) {
    f32 *p;
    f32 x, y, z;
    f32 dx, dy, dz;
    f32 nx, ny, nz;
    f32 vx, vy, vz;
    f32 radius, t, squared, length, inverse;

    p = position;
    x = *p++;
    y = *p++;
    z = *p;
    p = gCamFieldEye;
    dx = *p++;
    dy = *p++;
    dz = *p;
    dx -= x;
    dy -= y;
    dz -= z;
    radius = emitter->to[0];
    nx = emitter->from[0];
    ny = emitter->from[1];
    nz = emitter->from[2];
    t = nx * dx + ny * dy + nz * dz;
    if (t < 0.0f) {
        t = -sqrtf(fabsf(t));
    } else {
        t = sqrtf(t);
    }
    vx = dx - nx * t;
    vy = dy - ny * t;
    vz = dz - nz * t;
    squared = vx * vx + vy * vy + vz * vz;
    length = sqrtf(squared);
    inverse = InvSqrt(squared);
    if (length <= radius) {
        p = position;
        x += vx;
        y += vy;
        z += vz;
        *p++ = x;
        *p++ = y;
        *p = z;
    } else {
        p = position;
        t = inverse * radius;
        vx *= t;
        vy *= t;
        vz *= t;
        x += vx;
        y += vy;
        z += vz;
        *p++ = x;
        *p++ = y;
        *p = z;
    }
}
