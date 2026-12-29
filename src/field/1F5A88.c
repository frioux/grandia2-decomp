#include "common.h"
#pragma oldas
#include "field_movecmd.h"

extern FldMoveCmdPool *fldMoveCmdPool;
extern FldMoveCmd *fldMoveCmdGlobalList;
extern s32 gFieldTalkActor;

/* Drops every move command, keeping the pool. */
void FldMoveCmdPoolClear(void) {
    s32 i;

    gFieldTalkActor = 0;
    for (i = 0; i < fldMoveCmdPool->count; i++) {
        fldMoveCmdPool->slots[i].used = 0;
    }
    fldMoveCmdGlobalList = 0;
}
