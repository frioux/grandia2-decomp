#include "common.h"

typedef struct {
    s32 kind;
} Info0011A400;

typedef struct {
    u8 pad0[0x48];
    s32 state;
    u8 pad4C[0x14];
    u32 flags;
    u8 pad64[0xBC];
    Info0011A400 *info;
    u8 pad124[0x14];
    s32 unk138;
    s32 unk13C;
    s32 unk140;
    s32 unk144;
    u8 pad148[0x10C];
} Unit0011A400;

extern s32 btlActingUnit;
extern s32 btlRageTimer;
extern s32 btlPendingFocusUnit;
extern u32 btlFlags;
extern Unit0011A400 btlUnits[];
extern void BtlUnitSetState(Unit0011A400 *, s32);
extern void BtlSchedActStart(Unit0011A400 *);
extern void MessageClose(void);

void BtlSchedActFinish(s32 unit) {
    s32 i;

    if (btlActingUnit != unit) {
        return;
    }
    if (btlRageTimer == 1 && unit < 4 && btlUnits[unit].info->kind == 3 && btlUnits[unit].state == 0x80) {
        BtlUnitSetState(&btlUnits[unit], 0xA7);
        return;
    }
    btlActingUnit = 12;
    for (i = 0; i < 12; i++) {
        btlUnits[i].flags &= ~8;
    }
    if (btlFlags & 0x800000) {
        btlUnits[unit].unk13C = btlUnits[unit].unk138;
        btlUnits[unit].unk144 = btlUnits[unit].unk140;
    }
    MessageClose();
    if (btlPendingFocusUnit >= 0) {
        BtlSchedActStart(&btlUnits[btlPendingFocusUnit]);
        btlPendingFocusUnit = -1;
    }
}
