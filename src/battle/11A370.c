#include "common.h"

typedef struct {
    s32 id;
    u8 pad4[0x44];
    s32 state;
    u8 pad4C[0x14];
    u32 flags;
    u8 pad64[0xD0];
    s32 timer;
    u8 pad138[0x11C];
} Unit0011A370;

extern s32 btlActingUnit;
extern Unit0011A370 btlUnits[];
extern void BtlHudReleaseHeld(void);

void BtlSchedActStart(Unit0011A370 *unit) {
    s32 i;
    Unit0011A370 *other;

    if (btlActingUnit == 0xC) {
        unit->flags |= 8;
        btlActingUnit = unit->id;
        BtlHudReleaseHeld();
        other = btlUnits;
        for (i = 11; i >= 0; i--) {
            if (other->timer <= 0 && other->state >= 2) {
                other->flags |= 8;
            }
            other++;
        }
    } else {
        unit->flags |= 8;
    }
}
