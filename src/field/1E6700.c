#include "common.h"
#include "field_obj.h"

/* Sets the position and keeps the step it took. */
void NodeSetPosDeltaPath(FieldObjMoved *node, f32 *pos) {
    f32 x = pos[0];
    f32 y = pos[1];
    f32 z = pos[2];

    node->delta[0] = x - node->pos[0];
    node->delta[1] = y - node->pos[1];
    node->delta[2] = z - node->pos[2];
    node->pos[0] = x;
    node->pos[1] = y;
    node->pos[2] = z;
}
