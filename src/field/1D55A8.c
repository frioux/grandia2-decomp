#include "common.h"

typedef struct {
    s32 active;
    s16 handle;
    u8 pad6[0xA];
} Slot001D55A8;

typedef struct {
    u8 pad0[0x1C];
    Slot001D55A8 e[4];
} Slots001D55A8;

typedef struct {
    u8 pad0[8];
    u16 flags;
    u8 padA[0x42];
    Slots001D55A8 *slots;
} Obj001D55A8;

extern s32 FldMoveCmdGlobalAdd42(s32 handle, f32 x, f32 y, s32 arg1, s32 arg2);

void ChrTenantSlotsMoveAdd42(Obj001D55A8 *o, s32 a, s32 b, f32 x, f32 y) {
    s32 i;

    if (o->flags & 0x10) {
        Slots001D55A8 *s = o->slots;
        for (i = 0; i < 4; i++) {
            if (s->e[i].active != 0) {
                s->e[i].handle = FldMoveCmdGlobalAdd42(s->e[i].active, x, y, a, b);
            }
        }
    }
}
