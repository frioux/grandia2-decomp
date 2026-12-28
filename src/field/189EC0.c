#include "common.h"

typedef struct {
    u8 pad0[0x18];
    s32 angle[3];
} Turned18;


void ObjSetRotationXYZD(Turned18 *object, f32 x, f32 y, f32 z) {
    object->angle[0] = x * 65536.0 / 360.0;
    object->angle[1] = y * 65536.0 / 360.0;
    object->angle[2] = z * 65536.0 / 360.0;
}
