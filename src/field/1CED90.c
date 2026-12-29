#include "common.h"

typedef struct CmdCED90 {
    u8 pad0[0x24];
    struct CmdCED90 *next;
} CmdCED90;

typedef struct {
    u8 pad0[0x2C];
    CmdCED90 *cmds;
} OwnerCED90;

extern void FldMoveCmdFree(void *);

void PartyMoveCmdRemove(OwnerCED90 *o, CmdCED90 *n) {
    CmdCED90 *cur;
    CmdCED90 *prev;

    if (o->cmds == n) {
        o->cmds = n->next;
        FldMoveCmdFree(n);
        return;
    }
    prev = 0;
    cur = o->cmds;
    goto loop;
found:
    prev->next = cur->next;
    ((s32 (*)(CmdCED90 *))FldMoveCmdFree)(cur);
    return;
loop:
    if (cur == 0) return;
    if (cur == n) goto found;
    prev = cur;
    cur = cur->next;
    goto loop;
}
