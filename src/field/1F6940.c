#include "common.h"
#include "field_movecmd.h"

extern FldMoveCmdPool *D_002471C0;
extern u16 D_0023935C;

/* Takes a free slot of the pool and gives the command the next id. */
FldMoveCmd *FldMoveCmdAlloc(void) {
    s32 i;

    for (i = 0; i < D_002471C0->count; i++) {
        FldMoveCmdSlot *slot = &D_002471C0->slots[i];

        if (slot->used == 0) {
            FldMoveCmd *cmd;

            slot->cmd.next = NULL;
            slot->used = 1;
            cmd = &slot->cmd;
            cmd->id = D_0023935C++;
            return &slot->cmd;
        }
    }
    return NULL;
}
