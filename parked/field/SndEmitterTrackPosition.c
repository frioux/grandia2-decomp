/* PARKED at score 210 (permuter: loading ex through a temp, then ey, from p++
 * shifts a few float registers). On the disc p is in a1 and ax is allocated
 * after bz. Both come right if the last arm has a few more instructions that use p
 * and vanish before allocation; `p = position;` there gives the registers of p but
 * leaves a copy. Not found by every order of the statements and declarations. */
#include "common.h"
#include "slots.h"
#include "snd_manager.h"

extern f32 gCamFieldEye[3]; /* where the sounds are heard from */

/* The point of a track nearest the listener, relative to `position`. */
void SndEmitterTrackPosition(SndEmitter *emitter, f32 *position) {
    f32 *p;
    f32 px, py, pz, new_var;
    f32 ax, ay, az;
    f32 length, inverse, t;
    f32 bx, by, bz;
    f32 ex, ey, ez;
    f32 dx, dy, dz;

    ay = emitter->from[1];
    az = emitter->from[2];
    ax = emitter->from[0];
    ax += position[0];
    ay += position[1];
    az += position[2];
    bx = emitter->to[0];
    by = emitter->to[1];
    bz = emitter->to[2];
    bx += position[0];
    by += position[1];
    bz += position[2];
    p = gCamFieldEye;
    new_var = *(p++);
    ex = new_var;
    ey = *(p++);
    ez = *p;
    ex -= ax;
    ey -= ay;
    ez -= az;
    dx = bx - ax;
    dy = by - ay;
    dz = bz - az;
    length = sqrtf(dx * dx + dy * dy + dz * dz);
    inverse = 1.0f / length;
    dy *= inverse;
    dz *= inverse;
    dx *= inverse;
    t = dx * ex + dy * ey + dz * ez;
    if (t < 0.0f) {
        position[0] = ax;
        position[1] = ay;
        position[2] = az;
    } else if (length < t) {
        position[0] = bx;
        position[1] = by;
        position[2] = bz;
    } else {
        dx *= t;
        dy *= t;
        dz *= t;
        dx += ax;
        position[0] = dx;
        dy += ay;
        dz += az;
        position[1] = dy;
        position[2] = dz;
    }
}

