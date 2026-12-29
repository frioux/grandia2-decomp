#include "common.h"
#include "field_movecmd.h"

extern FldMoveCmdPool *fldMoveCmdPool;
extern u16 fldMoveCmdNextId;

/* Takes a free slot of the pool and gives the command the next id. */
FldMoveCmd *FldMoveCmdAlloc(void) {
    s32 i;

    for (i = 0; i < fldMoveCmdPool->count; i++) {
        FldMoveCmdSlot *slot = &fldMoveCmdPool->slots[i];

        if (slot->used == 0) {
            FldMoveCmd *cmd;

            slot->cmd.next = NULL;
            slot->used = 1;
            cmd = &slot->cmd;
            cmd->id = fldMoveCmdNextId++;
            return &slot->cmd;
        }
    }
    return NULL;
}
