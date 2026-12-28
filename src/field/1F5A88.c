#include "common.h"
#pragma oldas
#include "field_movecmd.h"

extern FldMoveCmdPool *D_002471C0;
extern FldMoveCmd *D_002471C8;
extern s32 gFieldTalkActor;

/* Drops every move command, keeping the pool. */
void FldMoveCmdPoolClear(void) {
    s32 i;

    gFieldTalkActor = 0;
    for (i = 0; i < D_002471C0->count; i++) {
        D_002471C0->slots[i].used = 0;
    }
    D_002471C8 = 0;
}
