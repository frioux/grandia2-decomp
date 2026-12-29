#include "common.h"
#include "field_obj.h"

/* Sets the node's angles from degrees. */
void ChrObjSetRotationVecMapLoad(FieldObj2 *node, f32 *deg) {
    node->ang[0] = (s32)(deg[0] * 65536.0 / 360.0);
    node->ang[1] = (s32)(deg[1] * 65536.0 / 360.0);
    node->ang[2] = (s32)(deg[2] * 65536.0 / 360.0);
}
