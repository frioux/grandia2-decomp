#include "common.h"
#include "field_obj.h"

void ChrObjGetPositionOccOp(FieldObj2 *node, f32 *pos) {
    pos[0] = node->pos[0];
    pos[1] = node->pos[1];
    pos[2] = node->pos[2];
}

void ChrObjGetPositionXYZOccOp(FieldObj2 *node, f32 *x, f32 *y, f32 *z) {
    *x = node->pos[0];
    *y = node->pos[1];
    *z = node->pos[2];
}
