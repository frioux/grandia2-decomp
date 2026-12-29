#include "common.h"
#include "slots.h"

extern f32 gChrLadderMotionPos[];
extern s32 gChrLadderAngle;
extern void ChrModelGetPartXform(void *arg0, s32 arg1, void *arg2, f32 *out, f32 arg4);

/* the direction between two points of a figure, turned by the camera's heading */
void ChrLadderMotionDelta(void *figure, void *from, void *to, f32 *out, f32 fromArg, f32 toArg) {
    f32 *p = gChrLadderMotionPos;
    f32 angle = gChrLadderAngle * 6.283184 * 0.0000152587890625;
    f32 s = sinf(angle);
    f32 c = cosf(angle);
    f32 x;
    f32 y;
    f32 z;
    f32 dx;
    f32 dy;
    f32 dz;

    ChrModelGetPartXform(figure, 1, from, p, fromArg);
    x = p[0];
    y = p[1];
    z = p[2];
    ChrModelGetPartXform(figure, 1, to, p, toArg);
    dx = p[0] - x;
    dz = p[2] - z;
    dy = p[1] - y;
    out[1] = dy;
    out[0] = -(dx * c + dz * s);
    out[2] = -(-dx * s + dz * c);
}
