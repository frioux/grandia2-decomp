#include "common.h"
#include "field_obj.h"

void ChrObjSetAngleMapLoad(FieldObj2 *node, s32 *ang) {
    node->ang[0] = ang[0];
    node->ang[1] = ang[1];
    node->ang[2] = ang[2];
}

void ChrObjSetScaleMapLoad(FieldObj2 *node, f32 *scl) {
    node->scl[0] = scl[0];
    node->scl[1] = scl[1];
    node->scl[2] = scl[2];
}

void ChrObjSetScaleXYZMapLoad(FieldObj2 *node, f32 x, f32 y, f32 z) {
    node->scl[0] = x;
    node->scl[1] = y;
    node->scl[2] = z;
}
