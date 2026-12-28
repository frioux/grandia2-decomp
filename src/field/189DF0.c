#include "common.h"

typedef struct {
    u8 pad0[0x18];
    s32 angle[3];
} Turned18;

void ObjSetRotationD(Turned18 *object, f32 *degrees) {
    object->angle[0] = degrees[0] * 65536.0 / 360.0;
    object->angle[1] = degrees[1] * 65536.0 / 360.0;
    object->angle[2] = degrees[2] * 65536.0 / 360.0;
}
