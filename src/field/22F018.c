#include "common.h"
#include "field_obj.h"

/* Sets the node's angles from degrees. */
void ChrObjSetRotationMiniGameDraw(FieldObj2 *out, f32 *deg) {
    out->ang[0] = (s32)(deg[0] * 65536.0 / 360.0);
    out->ang[1] = (s32)(deg[1] * 65536.0 / 360.0);
    out->ang[2] = (s32)(deg[2] * 65536.0 / 360.0);
}
