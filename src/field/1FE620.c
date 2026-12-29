#include "common.h"
#include "field_obj.h"

void ChrObjSetAlphaMapLoad(u8 *p, s8 value) {
    *(s8 *)(p + 0x36) = value;
}

void ChrObjGetAlphaMapLoad(FieldObj2 *node, s32 *value) {
    *value = node->unk36;
}

void ChrObjSetPositionMapLoad(FieldObj2 *node, f32 *pos) {
    node->pos[0] = pos[0];
    node->pos[1] = pos[1];
    node->pos[2] = pos[2];
}

void ChrObjSetPositionXYZMapLoad(FieldObj2 *node, f32 x, f32 y, f32 z) {
    node->pos[0] = x;
    node->pos[1] = y;
    node->pos[2] = z;
}
