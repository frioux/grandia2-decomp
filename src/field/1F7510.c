#include "common.h"
#include "field_movecmd.h"

extern void FldMoveCmdUpdateGlobal1(FldMoveCmd *);
extern void FldMoveCmdUpdateGlobal2(FldMoveCmd *);
extern void FldMoveCmdUpdateGlobal3(FldMoveCmd *);
extern void FldMoveCmdUpdateGlobal4(FldMoveCmd *);
extern u8 gFieldMenuOpen;
extern FldMoveCmd *fldMoveCmdGlobalList;

/* Runs the global commands and frees the finished ones. */
void FldMoveCmdGlobalUpdate(void) {
    FldMoveCmd *cmd;
    FldMoveCmd *prev = NULL;

    for (cmd = fldMoveCmdGlobalList; cmd != NULL; cmd = cmd->next) {
        switch (cmd->kind) {
        case 1:
            FldMoveCmdUpdateGlobal1(cmd);
            break;
        case 2:
            if (gFieldMenuOpen == 0) {
                FldMoveCmdUpdateGlobal2(cmd);
            }
            break;
        case 3:
            if (gFieldMenuOpen == 0) {
                FldMoveCmdUpdateGlobal3(cmd);
            }
            break;
        case 4:
            if (gFieldMenuOpen == 0) {
                FldMoveCmdUpdateGlobal4(cmd);
            }
            break;
        }
        if (cmd->state == 3) {
            if (prev == NULL) {
                fldMoveCmdGlobalList = cmd->next;
            } else {
                prev->next = cmd->next;
            }
            FldMoveCmdFree(cmd);
        } else {
            prev = cmd;
        }
    }
}

void FldMoveCmdGlobalFreeAll(void) {
    FldMoveCmd *first = fldMoveCmdGlobalList;
    FldMoveCmd *cmd;

    if (first != NULL) {
        cmd = first->next;
        FldMoveCmdFree(first);
        fldMoveCmdGlobalList = NULL;
        for (; cmd != NULL; cmd = cmd->next) {
            FldMoveCmdFree(cmd);
        }
    }
}

void FldObjMoveCmdAppend(FldMoveCmdOwner *owner, FldMoveCmd *cmd) {
    FldMoveCmd **head = owner->type == 0x14 ? &owner->moveCmds : &owner->otherMoveCmds;
    FldMoveCmd *last;

    if (*head == NULL) {
        *head = cmd;
        cmd->next = NULL;
        return;
    }
    last = *head;
    while (last->next != NULL) {
        last = last->next;
    }
    last->next = cmd;
    cmd->next = NULL;
}

/* The same for an object whose list is always the one at 0x2C. */
void FldObjMoveCmdAppendDirect(FldMoveCmdOwner *owner, FldMoveCmd *cmd) {
    FldMoveCmd *last;

    if (owner->moveCmds == NULL) {
        owner->moveCmds = cmd;
        return;
    }
    last = owner->moveCmds;
    while (last->next != NULL) {
        last = last->next;
    }
    last->next = cmd;
    cmd->next = NULL;
}
