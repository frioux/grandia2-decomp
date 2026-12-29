#include "common.h"

/* an object with its angle as three binary degrees (0x10000 to a turn) */
typedef struct {
    u8 pad0[0x14];
    s32 angle[3];
} Turned;

void ObjGetRotationVecMapLoad(Turned *object, f32 *degrees) {
    degrees[0] = object->angle[0] * 360.0 / 65536.0;
    degrees[1] = object->angle[1] * 360.0 / 65536.0;
    degrees[2] = object->angle[2] * 360.0 / 65536.0;
}
