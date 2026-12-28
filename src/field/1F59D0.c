#include "common.h"
#include "field_obj.h"

void Node2SetFlagsCond(FieldObj2 *node, s32 mask, s32 on) {
    if (on) {
        node->flags |= mask;
    } else {
        node->flags &= ~mask;
    }
}

void Node2SetMotionFlagsCond(FieldObj2 *node, s32 mask, s32 on) {
    if (on) {
        node->motion |= mask;
    } else {
        node->motion &= ~mask;
    }
}

#include "field_movecmd.h"

extern FldMoveCmdPool *func_00208AE0(s32);
extern FldMoveCmdPool *D_002471C0;
extern FldMoveCmd *D_002471C8;

/* Allocates the pool of move commands and empties the global list. */
void FldMoveCmdPoolInit(void) {
    FldMoveCmdPool *pool;
    s32 i;

    D_002471C0 = pool = func_00208AE0(0x2C04);
    D_002471C0->count = 0x100;
    for (i = 0; i < D_002471C0->count; i++) {
        D_002471C0->slots[i].used = 0;
    }
    D_002471C8 = NULL;
}
