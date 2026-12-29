#include "common.h"
#include "field_obj.h"

/* The same into three values. */
void ChrObjGetRotationXYZVecMapLoad(FieldObj2 *node, f32 *x, f32 *y, f32 *z) {
    *x = node->ang[0] * 360.0 / 65536.0;
    *y = node->ang[1] * 360.0 / 65536.0;
    *z = node->ang[2] * 360.0 / 65536.0;
}
