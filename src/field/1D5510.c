#include "common.h"

typedef struct {
    s32 active;
    s16 handle;
    u8 pad6[0xA];
} Slot001D5510;

typedef struct {
    u8 pad0[0x1C];
    Slot001D5510 e[4];
} Slots001D5510;

typedef struct {
    u8 pad0[8];
    u16 flags;
    u8 padA[0x42];
    Slots001D5510 *slots;
} Obj001D5510;

extern void FldMoveCmdGlobalAdd41(s32 handle, f32 x, f32 y, s32 arg1, s32 arg2);

void ChrTenantSlotsMoveAdd41(Obj001D5510 *o, s32 a, s32 b, f32 x, f32 y) {
    s32 i;

    if (o->flags & 0x10) {
        Slot001D5510 *s = o->slots->e;
        for (i = 0; i < 4; i++) {
            if (s[i].active != 0) {
                FldMoveCmdGlobalAdd41(s[i].active, x, y, a, b);
            }
        }
    }
}
