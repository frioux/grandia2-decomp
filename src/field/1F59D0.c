#include "common.h"
#include "field_obj.h"

void ChrObjSetFlagsMoveCmd(FieldObj2 *node, s32 mask, s32 on) {
    if (on) {
        node->flags |= mask;
    } else {
        node->flags &= ~mask;
    }
}

void ChrObjSetFlags2MoveCmd(FieldObj2 *node, s32 mask, s32 on) {
    if (on) {
        node->motion |= mask;
    } else {
        node->motion &= ~mask;
    }
}

#include "field_movecmd.h"

extern FldMoveCmdPool *FieldStaticAlloc32(s32);
extern FldMoveCmdPool *fldMoveCmdPool;
extern FldMoveCmd *fldMoveCmdGlobalList;

/* Allocates the pool of move commands and empties the global list. */
void FldMoveCmdPoolInit(void) {
    FldMoveCmdPool *pool;
    s32 i;

    fldMoveCmdPool = pool = FieldStaticAlloc32(0x2C04);
    fldMoveCmdPool->count = 0x100;
    for (i = 0; i < fldMoveCmdPool->count; i++) {
        fldMoveCmdPool->slots[i].used = 0;
    }
    fldMoveCmdGlobalList = NULL;
}
