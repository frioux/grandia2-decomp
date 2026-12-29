#include "common.h"
#include "field_movecmd.h"

/* A zero vector cancels the commands of this kind instead. */
s16 FldMoveCmdGlobalAdd32(f32 *v, f32 speed, f32 speed2) {
    FldMoveCmd *cmd;
    FldMoveCmdMove *p;

    if (v[0] == 0.0f && v[1] == 0.0f && v[2] == 0.0f) {
        FldMoveCmdGlobalCancelKind(3, 2);
        return 0;
    }
    cmd = FldMoveCmdAlloc();
    cmd->kind = 3;
    cmd->type = 2;
    cmd->state = 0;
    cmd->flags = 0;
    cmd->frame = 0;
    p = &cmd->u.move;
    cmd->u.move.pos[0] = *v++;
    cmd->u.move.pos[1] = v[0];
    cmd->u.move.pos[2] = v[1];
    p->speed = speed;
    p->speed2 = speed2;
    FldMoveCmdGlobalAppend(cmd);
    return cmd->id;
}
