#include "common.h"
#include "field_movecmd.h"

s16 FldMoveCmdGlobalAdd41(s32 a, s32 b, s32 e, f32 c, f32 d) {
    FldMoveCmd *cmd = FldMoveCmdAlloc();
    FldMoveCmdK4 *p;

    cmd->kind = 4;
    p = &cmd->u.k4;
    cmd->type = 1;
    cmd->state = 0;
    cmd->flags = 0;
    p->a = a;
    p->c = c;
    p->d = d;
    p->b = b;
    p->e = e;
    FldMoveCmdGlobalAppend(cmd);
    return cmd->id;
}

s16 FldMoveCmdGlobalAdd42(s32 a, s32 b, s32 e, f32 c, f32 d) {
    FldMoveCmd *cmd = FldMoveCmdAlloc();
    FldMoveCmdK4 *p;

    cmd->kind = 4;
    p = &cmd->u.k4;
    cmd->type = 2;
    cmd->state = 0;
    cmd->flags = 0;
    p->a = a;
    p->c = c;
    p->d = d;
    p->b = b;
    p->e = e;
    FldMoveCmdGlobalAppend(cmd);
    return cmd->id;
}
