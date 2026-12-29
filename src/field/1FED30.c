#include "common.h"
#include "field_obj.h"

void ChrObjScaleByMapLoad(FieldObj2 *node, f32 *scl) {
    node->scl[0] *= scl[0];
    node->scl[1] *= scl[1];
    node->scl[2] *= scl[2];
}

void ChrObjScaleByXYZMapLoad(FieldObj2 *node, f32 x, f32 y, f32 z) {
    node->scl[0] *= x;
    node->scl[1] *= y;
    node->scl[2] *= z;
}

void ChrObjSetMotionMapLoad(FieldObj2 *node, s16 motion, f32 frame) {
    node->motion = motion;
    node->frame = frame;
}
