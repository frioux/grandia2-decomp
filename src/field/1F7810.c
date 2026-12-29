#include "common.h"
#include "field_movecmd.h"

/* Moves an object at a velocity. */
s16 FldObjMoveVelocity(FldMoveCmdOwner *owner, f32 *v, s32 flags, f32 speed) {
    FldMoveCmd *cmd;

    cmd = FldMoveCmdAlloc();
    cmd->state = 0;
    cmd->type = 3;
    cmd->flags = 0;
    cmd->kind = 0;
    cmd->u.move.pos[0] = v[0];
    cmd->u.move.pos[1] = v[1];
    cmd->u.move.pos[2] = v[2];
    if (flags & 1) {
        cmd->flags = 0x10;
    }
    if (flags & 2) {
        cmd->flags |= 0x20;
    }
    cmd->u.move.speed = speed;
    FldObjMoveCmdAppend(owner, cmd);
    return cmd->id;
}

/* Moves an object to a place, on the list at 0x2C. */
s16 FldObjMoveToDirect(FldMoveCmdOwner *owner, f32 *v, s32 flags, f32 speed) {
    FldMoveCmd *cmd;

    cmd = FldMoveCmdAlloc();
    cmd->flags = 0;
    cmd->type = 2;
    cmd->state = 0;
    cmd->kind = 0;
    cmd->u.move.pos[0] = v[0];
    cmd->u.move.pos[1] = v[1];
    cmd->u.move.pos[2] = v[2];
    cmd->u.move.speed = speed;
    if (flags & 1) {
        cmd->flags = 0x10;
    }
    if (flags & 2) {
        cmd->flags |= 0x20;
    }
    FldObjMoveCmdAppendDirect(owner, cmd);
    return cmd->id;
}
