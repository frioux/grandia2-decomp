#include "common.h"

typedef struct CmdD52E0 {
    u8 pad0[0x24];
    struct CmdD52E0 *next;
} CmdD52E0;

typedef struct {
    u8 pad0[0xB8];
    CmdD52E0 *cmds;
} OwnerD52E0;

extern void FldMoveCmdFree(void *);

void ChrTenantMoveCmdRemove(OwnerD52E0 *o, CmdD52E0 *n) {
    CmdD52E0 *cur;
    CmdD52E0 *prev;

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
    ((s32 (*)(CmdD52E0 *))FldMoveCmdFree)(cur);
    return;
loop:
    if (cur == 0) return;
    if (cur == n) goto found;
    prev = cur;
    cur = cur->next;
    goto loop;
}
