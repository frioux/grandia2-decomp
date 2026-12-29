#include "common.h"
#include "field_obj.h"

/* The same from three values. */
void ChrObjSetRotationXYZMiniGameDraw(FieldObj2 *out, f32 x, f32 y, f32 z) {
    out->ang[0] = (s32)(x * 65536.0 / 360.0);
    out->ang[1] = (s32)(y * 65536.0 / 360.0);
    out->ang[2] = (s32)(z * 65536.0 / 360.0);
}
