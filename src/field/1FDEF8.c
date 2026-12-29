#include "common.h"

/* an object with its angle as three binary degrees (0x10000 to a turn) */
typedef struct {
    u8 pad0[0x14];
    s32 angle[3];
} Turned;

void ObjSetRotationVecMapLoad(Turned *object, f32 *degrees) {
    object->angle[0] = degrees[0] * 65536.0 / 360.0;
    object->angle[1] = degrees[1] * 65536.0 / 360.0;
    object->angle[2] = degrees[2] * 65536.0 / 360.0;
}
