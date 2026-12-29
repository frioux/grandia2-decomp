#include "common.h"
#include "field_obj.h"

/* The same into three values. */
void ObjGetRotationXYZB(FieldObj2 *o, f32 *x, f32 *y, f32 *z) {
    *x = o->ang[0] * 360.0 / 65536.0;
    *y = o->ang[1] * 360.0 / 65536.0;
    *z = o->ang[2] * 360.0 / 65536.0;
}
