#include "common.h"
#include "field_node.h"

extern u8 gFieldNodeScaleDepth;
extern s32 (*gFieldNodeCullFuncs[2])(f32 *, f32);

void FieldNodeDrawCulled(FieldNode *node) {
    if (gFieldNodeCullFuncs[gFieldNodeScaleDepth & 1](node->pos, *(f32 *) &node->angle[0]) != 0) {
        FieldNodeDraw(node->u.link);
    }
}
