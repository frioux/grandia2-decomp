#include "common.h"
#include "field_obj.h"

void func_001E6EA0(u8 *p, s8 value) {
    *(s8 *)(p + 0x36) = value;
}

void func_001E6EA8(void *arg0, s32 *arg1) {
    *arg1 = (s32) *(u8 *)((u8 *)(arg0) + 0x36);
}

void Node2SetPosPath(FieldObj2 *node, f32 *pos) {
    node->pos[0] = pos[0];
    node->pos[1] = pos[1];
    node->pos[2] = pos[2];
}

void Node2SetPosXYZPath(FieldObj2 *node, f32 x, f32 y, f32 z) {
    node->pos[0] = x;
    node->pos[1] = y;
    node->pos[2] = z;
}
