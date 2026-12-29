#include "common.h"
#include "field_movecmd.h"

extern FldMoveCmd *fldMoveCmdGlobalList;

/* Cancels every global command of a kind and type. */
s32 FldMoveCmdGlobalCancelKind(s32 kind, s32 type) {
    FldMoveCmd *cmd;

    for (cmd = fldMoveCmdGlobalList; cmd != NULL; cmd = cmd->next) {
        if (cmd->kind == kind && cmd->type == type) {
            cmd->state = 2;
        }
    }
    return 1;
}

/* Takes the command with `id` out of the owner's list and frees it. */
s32 FldObjMoveCmdRemoveById(FldMoveCmdOwner *owner, s16 id) {
    FldMoveCmd **head = owner->type == 0x14 ? &owner->moveCmds : &owner->otherMoveCmds;
    FldMoveCmd *last = *head;
    FldMoveCmd *cmd;

    if (last == NULL) {
        return 0;
    }
    if (last->id == id) {
        *head = last->next;
        last = last->next;
    }
    /* `last` never advances: an id further down the list is never reached */
    while (last->next != NULL) {
        if (last->next->id == id) {
            cmd = last->next;
            last->next = cmd->next;
            FldMoveCmdFree(cmd);
            return 1;
        }
    }
    return 0;
}

/* Adds to the end of the global list. */
void FldMoveCmdGlobalAppend(FldMoveCmd *cmd) {
    FldMoveCmd *last = fldMoveCmdGlobalList;

    if (last == NULL) {
        fldMoveCmdGlobalList = cmd;
        return;
    }
    while (last->next != NULL) {
        last = last->next;
    }
    last->next = cmd;
    cmd->next = NULL;
}
