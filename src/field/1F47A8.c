#include "common.h"
#include "field_msg.h"

f32 func_00214870(f32 x);

/* Snaps a direction to whichever of the four axis directions in the ground
 * plane it is nearest; y is kept. */
void VecSnapToAxisCond(f32 *in, f32 *out) {
    f32 x = *in++;
    f32 y = in[0];
    f32 z = in[1];
    f32 lengthSq = x * x + z * z;
    f32 scale = func_00214870(lengthSq);
    f32 angle;

    z *= scale;
    x *= scale;
    (*(f32 (**)(f32))0x101994)(lengthSq);
    angle = (*(f32 (**)(f32))0x101904)(-z);
    if (angle < 0.7853981f) {
        *out++ = 0;
        out[0] = y;
        out[1] = -1.0f;
    } else if (angle < 2.3561946f) {
        if (x < 0) {
            *out++ = -1.0f;
        } else {
            *out++ = 1.0f;
        }
        out[0] = y;
        out[1] = 0;
    } else {
        *out++ = 0;
        out[0] = y;
        out[1] = 1.0f;
    }
}

extern u8 gFieldMenuOpen;
extern u16 D_00236E0C; /* frames until the noted message is closed */
extern u16 D_00236E0E; /* that message's id */

s32 func_002220D8(void);
void func_00222518(f32 *a, f32 *b);
void MsgClose(void);
void func_00191D40(void);
void func_00191D70(void);

typedef struct {
    f32 x;
    f32 y;
    f32 z;
} Vec;

typedef struct {
    u8 pad0[8];
    Vec position;
    u8 pad14[0x34];
    Vec delta;
} Mover;

static inline void MoveTo(Mover *mover, f32 x, f32 y, f32 z) {
    mover->delta.x = x - mover->position.x;
    mover->delta.y = y - mover->position.y;
    mover->position.x = x;
    mover->delta.z = z - mover->position.z;
    mover->position.y = y;
    mover->position.z = z;
}

void NodeSetPosDeltaCond(Mover *mover, Vec *to) {
    MoveTo(mover, to->x, to->y, to->z);
}
