#include "common.h"
#include "field_obj.h"

void NodeSetPosDeltaXYZPath(FieldObjMoved *node, f32 x, f32 y, f32 z) {
    node->delta[0] = x - node->pos[0];
    node->delta[1] = y - node->pos[1];
    node->delta[2] = z - node->pos[2];
    node->pos[0] = x;
    node->pos[1] = y;
    node->pos[2] = z;
}
