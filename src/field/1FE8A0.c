#include "common.h"
#include "field_obj.h"

/* The node's angles in degrees. */
void ChrObjGetRotationVecMapLoad(FieldObj2 *node, f32 *deg) {
    deg[0] = node->ang[0] * 360.0 / 65536.0;
    deg[1] = node->ang[1] * 360.0 / 65536.0;
    deg[2] = node->ang[2] * 360.0 / 65536.0;
}
