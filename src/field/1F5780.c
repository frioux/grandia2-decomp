#include "common.h"
#include "field_obj.h"

void Node2MulScaleCond(FieldObj2 *node, f32 *scl) {
    node->scl[0] *= scl[0];
    node->scl[1] *= scl[1];
    node->scl[2] *= scl[2];
}

void Node2MulScaleXYZCond(FieldObj2 *node, f32 x, f32 y, f32 z) {
    node->scl[0] *= x;
    node->scl[1] *= y;
    node->scl[2] *= z;
}

void func_001F57E0(void *arg0, s16 arg1, f32 fparg0) {
    *((s16 *) (((u8 *) arg0) + 0x38)) = arg1;
    *((f32 *) (((u8 *) arg0) + 0x40)) = fparg0;
}
