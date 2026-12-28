#include "common.h"

typedef struct {
    u8 pad0[0x18];
    s32 angle[3];
} Turned18;


void ObjGetRotationXYZD(Turned18 *object, f32 *x, f32 *y, f32 *z) {
    *x = object->angle[0] * 360.0 / 65536.0;
    *y = object->angle[1] * 360.0 / 65536.0;
    *z = object->angle[2] * 360.0 / 65536.0;
}
