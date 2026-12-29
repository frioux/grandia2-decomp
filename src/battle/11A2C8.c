#include "common.h"

typedef struct Unit0011A2C8 Unit0011A2C8;

typedef struct {
    u8 pad0[0x14];
    void (*change)(Unit0011A2C8 *, s32);
} Funcs0011A2C8;

struct Unit0011A2C8 {
    s32 id;
    u8 pad4[0x44];
    s32 state;
    u8 pad4C[4];
    s32 unk50;
    s32 unk54;
    u8 pad58[8];
    u32 flags;
    u8 pad64[0x9C];
    s32 unk100;
    s32 unk104;
    u8 pad108[0x18];
    Funcs0011A2C8 *ai;
};

extern void BtlUnitPartDispClear(s32);
extern void FxTraceStopAll(s32);

void BtlUnitSetState(Unit0011A2C8 *unit, s32 state) {
    unit->state = state;
    unit->unk54 = 0;
    unit->unk50 = 0;
    unit->unk100 = 0;
    unit->unk104 = 0;
    if (unit->id < 4) {
        unit->ai->change(unit, state);
    } else {
        unit->ai->change(unit, state);
    }
    if (state != 0x40) {
        BtlUnitPartDispClear(unit->id);
    }
    unit->flags &= ~2;
    FxTraceStopAll(unit->id);
}
