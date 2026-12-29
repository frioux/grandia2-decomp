#include "common.h"
#include "field_movecmd.h"

s16 FldMoveCmdGlobalAdd24(void) {
    FldMoveCmd *cmd = FldMoveCmdAlloc();

    cmd->state = 0;
    cmd->flags = 0;
    cmd->kind = 2;
    cmd->type = 4;
    FldMoveCmdGlobalAppend(cmd);
    return cmd->id;
}
