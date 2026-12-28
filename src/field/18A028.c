#include "common.h"

typedef struct {
    u8 pad0[0x18];
    s32 angle[3];
} Turned18;

void ObjGetRotationD(Turned18 *object, f32 *degrees) {
    degrees[0] = object->angle[0] * 360.0 / 65536.0;
    degrees[1] = object->angle[1] * 360.0 / 65536.0;
    degrees[2] = object->angle[2] * 360.0 / 65536.0;
}
