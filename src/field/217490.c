#include "common.h"
#include "field_node.h"

extern u8 D_0023AF10;
extern s32 (*D_0023AF28[2])(f32 *, f32);

void FieldNodeDrawCulled(FieldNode *node) {
    if (D_0023AF28[D_0023AF10 & 1](node->pos, *(f32 *) &node->angle[0]) != 0) {
        FieldNodeDraw(node->u.link);
    }
}
