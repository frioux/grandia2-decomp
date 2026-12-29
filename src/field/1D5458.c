#include "common.h"

typedef struct Cmd001D5458 {
    u8 pad0[0x24];
    struct Cmd001D5458 *next;
} Cmd001D5458;

typedef struct {
    u8 pad0[0x18];
    f32 unk18, unk1C, unk20;
    u8 pad24[0x90];
    s32 unkB4;
    Cmd001D5458 *cmds;
} Obj001D5458;

extern struct {
    s32 count;
} *chrTenants;
extern Obj001D5458 *ChrTenantGetChecked(s32 index);
extern void FldMoveCmdFree(Cmd001D5458 *cmd);

void ChrTenantMoveCmdClearAll(void) {
    s32 n = chrTenants->count;
    s32 i;

    for (i = 0; i < n; i++) {
        Obj001D5458 *o = ChrTenantGetChecked(i);
        Cmd001D5458 *cmd;

        if (o == 0) {
            break;
        }
        o->unk18 = 0;
        o->unk1C = -20.0f;
        o->unk20 = 0;
        o->unkB4 = 0;
        if (o->cmds != 0) {
            cmd = o->cmds;
            o->cmds = 0;
            do {
                Cmd001D5458 *next = cmd->next;
                FldMoveCmdFree(cmd);
                cmd = next;
            } while (cmd != 0);
        }
    }
}
