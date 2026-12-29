#include "common.h"
#include "field_obj.h"

void ChrObjSetAlphaMoveCmd(u8 *p, s8 value) {
    *(s8 *)(p + 0x36) = value;
}

void ChrObjGetAlphaMoveCmd(FieldObj2 *node, s32 *value) {
    *value = node->alpha;
}

void ChrObjSetPositionMoveCmd(FieldObj2 *node, f32 *pos) {
    node->pos[0] = pos[0];
    node->pos[1] = pos[1];
    node->pos[2] = pos[2];
}

void ChrObjSetPositionXYZMoveCmd(FieldObj2 *node, f32 x, f32 y, f32 z) {
    node->pos[0] = x;
    node->pos[1] = y;
    node->pos[2] = z;
}

/* Sets the node's angles from degrees. */
void ChrObjSetRotationVecMoveCmd(FieldObj2 *node, f32 *deg) {
    node->ang[0] = (s32)(deg[0] * 65536.0 / 360.0);
    node->ang[1] = (s32)(deg[1] * 65536.0 / 360.0);
    node->ang[2] = (s32)(deg[2] * 65536.0 / 360.0);
}

/* The same from three values. */
void ChrObjSetRotationXYZVecMoveCmd(FieldObj2 *node, f32 x, f32 y, f32 z) {
    node->ang[0] = (s32)(x * 65536.0 / 360.0);
    node->ang[1] = (s32)(y * 65536.0 / 360.0);
    node->ang[2] = (s32)(z * 65536.0 / 360.0);
}
