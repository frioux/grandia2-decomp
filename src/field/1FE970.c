#include "common.h"
#include "field_gph.h"

void ChrObjGetRotationXYZVecMapLoad(Turned18 *object, f32 *x, f32 *y, f32 *z) {
    *x = object->angle[0] * 360.0 / 65536.0;
    *y = object->angle[1] * 360.0 / 65536.0;
    *z = object->angle[2] * 360.0 / 65536.0;
}
