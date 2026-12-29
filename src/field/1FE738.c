#include "common.h"
#include "field_gph.h"

void ChrObjSetRotationXYZVecMapLoad(Turned18 *object, f32 x, f32 y, f32 z) {
    object->angle[0] = x * 65536.0 / 360.0;
    object->angle[1] = y * 65536.0 / 360.0;
    object->angle[2] = z * 65536.0 / 360.0;
}
