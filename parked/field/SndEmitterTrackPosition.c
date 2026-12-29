/* score 265: only registers. p is given a register as if it were used in more
 * than one block (a1 on the disc), and ax, ay and bz are allocated in another
 * order. */
#include "common.h"
#include "slots.h"
#include "snd_manager.h"

extern f32 gCamFieldEye[3]; /* where the sounds are heard from */

/* The point of a track nearest the listener, relative to `position`. */
void SndEmitterTrackPosition(SndEmitter *emitter, f32 *position) {
    f32 *p;
    f32 px, py, pz;
    f32 ax, ay, az;
    f32 bx, by, bz;
    f32 ex, ey, ez;
    f32 dx, dy, dz;
    f32 length, inverse, t;

    ax = emitter->from[0];
    ay = emitter->from[1];
    az = emitter->from[2];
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
    ex = *p++;
    ey = *p++;
    ez = *p;
    ex -= ax;
    ey -= ay;
    ez -= az;
    dx = bx - ax;
    dy = by - ay;
    dz = bz - az;
    length = sqrtf(dx * dx + dy * dy + dz * dz);
    inverse = 1.0f / length;
    dx *= inverse;
    dy *= inverse;
    dz *= inverse;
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
        dy += ay;
        dz += az;
        position[0] = dx;
        position[1] = dy;
        position[2] = dz;
    }
}
