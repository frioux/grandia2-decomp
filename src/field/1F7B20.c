#include "common.h"
#include "field_movecmd.h"

s16 FldMoveCmdGlobalAdd21(s32 a) {
    FldMoveCmd *cmd = FldMoveCmdAlloc();

    cmd->u.i.a = a;
    cmd->state = 0;
    cmd->flags = 0;
    cmd->kind = 2;
    cmd->type = 1;
    FldMoveCmdGlobalAppend(cmd);
    return cmd->id;
}

s16 FldMoveCmdGlobalAdd22(s32 b, s32 a) {
    FldMoveCmd *cmd = FldMoveCmdAlloc();

    cmd->u.i.a = a;
    cmd->u.i.b = b;
    cmd->state = 0;
    cmd->flags = 0;
    cmd->kind = 2;
    cmd->type = 2;
    FldMoveCmdGlobalAppend(cmd);
    return cmd->id;
}
