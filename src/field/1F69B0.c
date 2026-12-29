#include "common.h"
#include "field_movecmd.h"

/* The command's slot is the word before it. */
void FldMoveCmdFree(FldMoveCmd *cmd) {
    *(s32 *)((u8 *)cmd - 4) = 0;
}

extern FldMoveCmd *fldMoveCmdGlobalList;

/* Cancels the global commands with an id. */
s32 FldMoveCmdGlobalCancel(s16 id) {
    FldMoveCmd *cmd = fldMoveCmdGlobalList;

    if (cmd == NULL) {
        return 0;
    }
    if (cmd->id == id) {
        cmd->state = 2;
    }
    for (; cmd->next != NULL; cmd = cmd->next) {
        if (cmd->next->id == id) {
            cmd->next->state = 2;
            return 1;
        }
    }
    return 0;
}
