#include "common.h"
#include "field_obj.h"

void ChrObjGetPositionMoveCmd(FieldObj2 *node, f32 *pos) {
    pos[0] = node->pos[0];
    pos[1] = node->pos[1];
    pos[2] = node->pos[2];
}

void ChrObjGetPositionXYZMoveCmd(FieldObj2 *node, f32 *x, f32 *y, f32 *z) {
    *x = node->pos[0];
    *y = node->pos[1];
    *z = node->pos[2];
}

/* The node's angles in degrees. */
void ChrObjGetRotationVecMoveCmd(FieldObj2 *node, f32 *deg) {
    deg[0] = node->ang[0] * 360.0 / 65536.0;
    deg[1] = node->ang[1] * 360.0 / 65536.0;
    deg[2] = node->ang[2] * 360.0 / 65536.0;
}

/* The same into three values. */
void ChrObjGetRotationXYZVecMoveCmd(FieldObj2 *node, f32 *x, f32 *y, f32 *z) {
    *x = node->ang[0] * 360.0 / 65536.0;
    *y = node->ang[1] * 360.0 / 65536.0;
    *z = node->ang[2] * 360.0 / 65536.0;
}
