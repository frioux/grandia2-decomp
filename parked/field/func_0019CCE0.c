/* PARKED at score 265: only registers. The disc keeps the pointer to the
 * listener in a1 (allocated after its neighbours, as if it were used in more
 * than one block) and swaps the registers of ax, ay and bz. */
#include "common.h"

typedef struct {
    f32 x;
    f32 y;
    f32 z;
} Vec;

typedef struct {
    u8 pad0[0x38];
    Vec from;
    Vec to;
} Track;

extern Vec D_00239DBC;

#define sqrtf (*(f32 (**)(f32))0x101994)

void func_0019CCE0(Track *track, Vec *origin) {
    f32 *eye = &D_00239DBC.x;
    f32 ex, ey, ez;
    f32 ax, ay, az;
    f32 bx, by, bz;
    f32 dx, dy, dz;
    f32 length, inverse, t;

    ax = track->from.x;
    ax += origin->x;
    ay = track->from.y;
    ay += origin->y;
    az = track->from.z;
    az += origin->z;
    bx = track->to.x;
    bx += origin->x;
    by = track->to.y;
    by += origin->y;
    bz = track->to.z;
    bz += origin->z;
    ex = *eye++;
    ey = *eye++;
    ez = *eye;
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
        origin->x = ax;
        origin->y = ay;
        origin->z = az;
    } else if (t > length) {
        origin->x = bx;
        origin->y = by;
        origin->z = bz;
    } else {
        dx *= t;
        dy *= t;
        dz *= t;
        dx += ax;
        dy += ay;
        dz += az;
        origin->x = dx;
        origin->y = dy;
        origin->z = dz;
    }
}
