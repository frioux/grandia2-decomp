#include "common.h"

typedef struct  {
    u8 pad0[2];
    u16 kind;
    u16 motion;
    u8 pad6[2];
    u16 flags;
    u16 flagsA;
    u8 padC[0x38];
    s8 area;
    u8 pad45[7];
    s32 unk4C;
    void *table[5][5];
    u8 padB4[8];
} Obj1D4E18;
typedef struct  {
    s32 count;
    Obj1D4E18 *objs;
} List1D4E18;
extern List1D4E18 *chrTenants;
extern u8 gDebugDispFlags;
extern u16 gMsgState;
extern s32 EvtScnrFlagGet(s32 flag);
extern void ChrTenantAiUpdateSpecial(Obj1D4E18 *o, void *script);
extern void ChrTenantAiUpdate(Obj1D4E18 *o, void *script);
extern void ChrTenantMoveUpdate(Obj1D4E18 *o);

void ChrTenantUpdate(void) {
    s32 i;
    if (!(gDebugDispFlags & 2)) {
        return;
    }
    for (i = 0; i < chrTenants->count; i++) {
        Obj1D4E18 *o = &chrTenants->objs[i];
        if (!(o->flags & 0x1000)) {
            continue;
        }
        if (!(o->flags & 2)) {
            continue;
        }
        if (o->unk4C != 0) {
            if (EvtScnrFlagGet(0x8C2) != 0) {
                continue;
            }
            if (gMsgState == 0xC000) {
                continue;
            }
        } else {
            if (EvtScnrFlagGet(0x8C3) != 0) {
                continue;
            }
        }
        if (!(o->flags & 0x20)) {
            continue;
        }
        if ((o->flagsA & 1) && !(o->flags & 0x100)) {
            void *script = o->table[o->area][o->motion];

            if (script != 0) {
                do {
                    if ((o->kind & 0xF0) == 0xF0) {
                        ChrTenantAiUpdateSpecial(o, script);
                    } else {
                        ChrTenantAiUpdate(o, script);
                    }
                } while (0);
            }
        }
        if (o->flags & 0x20) {
            ChrTenantMoveUpdate(o);
        }
    }
}
