#include "common.h"
#include "field_obj.h"

/* The node's angles in degrees. */
void ChrObjGetRotationMiniGameDraw(FieldObj2 *in, f32 *deg) {
    deg[0] = in->ang[0] * 360.0 / 65536.0;
    deg[1] = in->ang[1] * 360.0 / 65536.0;
    deg[2] = in->ang[2] * 360.0 / 65536.0;
}
