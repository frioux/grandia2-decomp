#include "common.h"

/* an object with its angle as three binary degrees (0x10000 to a turn) */
typedef struct {
    u8 pad0[0x14];
    s32 angle[3];
} Turned;


void ObjSetRotationXYZVecMapLoad(Turned *object, f32 x, f32 y, f32 z) {
    object->angle[0] = x * 65536.0 / 360.0;
    object->angle[1] = y * 65536.0 / 360.0;
    object->angle[2] = z * 65536.0 / 360.0;
}
