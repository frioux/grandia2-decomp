#include "common.h"

/* an object with its angle as three binary degrees (0x10000 to a turn) */
typedef struct {
    u8 pad0[0x14];
    s32 angle[3];
} Turned;


void ObjGetRotationXYZVecMapLoad(Turned *object, f32 *x, f32 *y, f32 *z) {
    *x = object->angle[0] * 360.0 / 65536.0;
    *y = object->angle[1] * 360.0 / 65536.0;
    *z = object->angle[2] * 360.0 / 65536.0;
}
