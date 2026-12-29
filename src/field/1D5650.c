#include "common.h"

typedef struct {
    s32 active;
    s16 handle;
    u8 pad6[0xA];
} Slot001D5650;

typedef struct {
    u8 pad0[0x1C];
    Slot001D5650 e[4];
} Slots001D5650;

typedef struct {
    u8 pad0[8];
    u16 flags;
    u8 padA[0x42];
    Slots001D5650 *slots;
} Obj001D5650;

extern void FldMoveCmdGlobalCancel(s16 handle);

void ChrTenantSlotsMoveCancel(Obj001D5650 *o) {
    s32 i;

    if (o->flags & 0x10) {
        Slots001D5650 *s = o->slots;
        for (i = 0; i < 4; i++) {
            if (s->e[i].active != 0) {
                FldMoveCmdGlobalCancel(s->e[i].handle);
            }
        }
    }
}
