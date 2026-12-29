#include "common.h"
#include "field_movecmd.h"

s16 FldMoveCmdGlobalAdd23(void) {
    FldMoveCmd *cmd = FldMoveCmdAlloc();

    cmd->state = 0;
    cmd->flags = 0;
    cmd->frame = 0;
    cmd->kind = 2;
    cmd->type = 3;
    FldMoveCmdGlobalAppend(cmd);
    return cmd->id;
}

s16 FldMoveCmdGlobalAdd31(f32 *v, f32 speed) {
    FldMoveCmd *cmd = FldMoveCmdAlloc();

    cmd->kind = 3;
    cmd->state = 0;
    cmd->type = 1;
    cmd->flags = 0;
    cmd->u.move.pos[0] = *(v++);
    cmd->u.move.pos[1] = *v;
    cmd->u.move.pos[2] = v[1];
    cmd->u.move.speed = speed;
    FldMoveCmdGlobalAppend(cmd);
    return cmd->id;
}
