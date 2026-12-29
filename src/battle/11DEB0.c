#include "common.h"
#include "slots.h"

typedef struct {
    s32 id;
    u8 pad4[0x54];
    s32 target;             /* +0x58 */
    u8 pad5C[4];
    u32 flags;              /* +0x60 */
    u8 pad64[0x1C];
    f32 x, y, z;            /* +0x80 */
    u8 pad8C[0x1C8];
} Unit0011DEB0;

typedef struct {
    u8 pad0[0x58];
    s32 target;             /* +0x58 */
    u8 pad5C[0x24];
    f32 x, y, z;            /* +0x80 */
    u8 pad8C[0x1C];
    s32 facing;             /* +0xA8 */
} Move0011DEB0;

extern Unit0011DEB0 btlUnits[];
extern s32 btlActingUnit;
extern s32 btlAreaTargetKind;
extern u32 btlUnitMask;
extern void BtlHitResolve(Move0011DEB0 *, Unit0011DEB0 *, s32);
extern void BtlUnitSetReactionHandler(Unit0011DEB0 *, s32);

/* Applies a move to every unit in the fight, each struck from its own side. */
void BtlUnitHitAreaTargets(Move0011DEB0 *move, s32 value) {
    Unit0011DEB0 *unit = btlUnits;
    u32 bit;
    f32 x;
    f32 z;
    s32 target;

    if (btlActingUnit == 12) {
        btlAreaTargetKind = 0;
    }
    switch (btlAreaTargetKind) {
    case 3:
    case 6:
    case 15:
        x = z = 0.0f;
        target = move->target;
        break;
    case 7:
    case 10:
    case 12:
        x = move->x;
        z = move->z;
        target = move->target;
        break;
    default:
        target = move->target;
        x = btlUnits[target].x;
        z = btlUnits[target].z;
        break;
    }
    for (bit = 1; bit < 0x1000; bit <<= 1, unit++) {
        if (btlUnitMask & bit) {
            if (unit->id == target) {
                if (x == 0.0f && z == 0.0f) {
                    BtlHitResolve(move, unit, (s32)(atan2f(-unit->x, -unit->z) * 65536.0 / 6.283184));
                } else {
                    BtlHitResolve(move, unit, move->facing + 0x8000);
                }
            } else {
                BtlHitResolve(move, unit, (s32)(atan2f(x - unit->x, z - unit->z) * 65536.0 / 6.283184));
            }
            if (value != 0 && !(unit->flags & 4)) {
                BtlUnitSetReactionHandler(unit, value);
            }
            target = move->target;
        }
    }
}
