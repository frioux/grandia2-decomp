#include "common.h"
#include "field_obj.h"

void ObjScaleByMapLoad(FieldObj *node, f32 *scl) {
    node->scl[0] *= scl[0];
    node->scl[1] *= scl[1];
    node->scl[2] *= scl[2];
}

void ObjScaleByXYZMapLoad(FieldObj *node, f32 x, f32 y, f32 z) {
    node->scl[0] *= x;
    node->scl[1] *= y;
    node->scl[2] *= z;
}
