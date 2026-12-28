#include "common.h"
#include "field_movecmd.h"

/* Moves an object at a velocity, on the list at 0x2C. */
s16 FldObjMoveVelocityDirect(FldMoveCmdOwner *owner, f32 *v, s32 flags, f32 speed) {
    FldMoveCmd *cmd;

    cmd = FldMoveCmdAlloc();
    cmd->flags = 0;
    cmd->type = 3;
    cmd->state = 0;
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
    FldObjMoveCmdAppendDirect(owner, cmd);
    return cmd->id;
}

s16 FldMoveCmdGlobalAdd11(s32 a, s32 c) {
    FldMoveCmd *cmd = FldMoveCmdAlloc();

    cmd->u.i.a = a;
    cmd->u.i.c = c;
    cmd->state = 0;
    cmd->flags = 0;
    cmd->u.i.d = 0;
    cmd->kind = 1;
    cmd->type = 1;
    FldMoveCmdGlobalAppend(cmd);
    return cmd->id;
}

s16 FldMoveCmdGlobalAdd12(s32 c, f32 b) {
    FldMoveCmd *cmd = FldMoveCmdAlloc();

    cmd->u.f.b = b;
    cmd->u.f.c = c;
    cmd->state = 0;
    cmd->flags = 0;
    cmd->u.f.d = 0;
    cmd->kind = 1;
    cmd->type = 2;
    FldMoveCmdGlobalAppend(cmd);
    return cmd->id;
}
