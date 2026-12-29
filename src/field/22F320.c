#include "common.h"
#include "field_obj.h"

/* The same into three values. */
void ChrObjGetRotationXYZMiniGameDraw(FieldObj2 *in, f32 *x, f32 *y, f32 *z) {
    *x = in->ang[0] * 360.0 / 65536.0;
    *y = in->ang[1] * 360.0 / 65536.0;
    *z = in->ang[2] * 360.0 / 65536.0;
}
