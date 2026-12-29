/* PARKED at score 560: the same size and shape; register allocation differs. */
#include "common.h"
#include "slots.h"

typedef struct  {
    f32 x;
    f32 y;
    f32 z;
} Vec;
typedef struct  {
    u8 pad0[0x38];
    Vec from;
    Vec to;
} Track;
extern Vec D_00239DBC;

void SndEmitterTrackPosition(Track *track, Vec *origin) {
    f32 ay;
    f32 ax;
    f32 az;
    f32 bx;
    f32 by;
    f32 bz;
    f32 dx;
    f32 dy;
    f32 dz;
    f32 ex;
    f32 ey;
    f32 ez;
    f32 length;
    f32 inverse;
    f32 t;
    ax = track->from.x;
    ay = track->from.y;
    bx = track->to.x;
    by = track->to.y;
    ax += origin->x;
    ay += origin->y;
    bx += origin->x;
    by += origin->y;
    az = track->from.z;
    az += origin->z;
    {
        f32 *eye = &D_00239DBC.x;
        eye++;
        ey = eye[0] - ay;
        ex = eye[0] - ax;
        ez = eye[1];
        ez = ez - az;
    }
    dx = bx - ax;
    dy = by - ay;
    dz = (track->to.z + origin->z) - az;
    length = sqrtf(((dx * dx) + (dy * dy)) + (dz * dz));
    inverse = 1.0f / length;
    dx *= inverse;
    dy *= inverse;
    dz *= inverse;
    t = ((dx * ex) + (dy * ey)) + (dz * ez);
    if (t < 0.0f) {
        origin->x = ax;
        origin->y = ay;
        origin->z = az;
    } else
        if (length < t) {
        origin->x = bx;
        origin->y = by;
        origin->z = bz;
    } else {
        origin->x = (dx * t) + ax;
        by = dy * t;
        origin->y = ay + by;
        origin->z = (dz * t) + az;
    }
    bz = track->to.z + origin->z;
}
