#include "common.h"
#include "battle.h"
#include "slots.h"

typedef struct {
    u8 pad0[0x40];
    s16 reach;              /* +0x40 */
    s16 radius;
    s16 reach2;
    s16 radius2;
} Skill0010C748;

typedef struct {
    s16 pad0[0x10];
    s16 reach;              /* +0x20 */
    s16 radius;
} Move0010C748;

typedef struct {
    s32 id;
    u8 pad4[0x44];
    s32 state;              /* +0x48 */
    u8 pad4C[0xC];
    u32 target;             /* +0x58 */
    u8 pad5C[0x14];
    f32 size;               /* +0x70 */
    s32 move;               /* +0x74 */
    u8 pad78[8];
    f32 x, y, z;            /* +0x80 */
    u8 pad8C[0x1C];
    s32 facing;             /* +0xA8 */
    u8 padAC[0x74];
    u8 *stats;              /* +0x120 */
    u8 pad124[0x130];
} Unit0010C748;

extern s32 btlPhase;
extern u8 *btlChrParams;
extern Unit0010C748 D_00161B18_[] asm("btlUnits");
extern void TimedPointPush(f32, f32, f32);
extern void BtlHudMissMarkerSet(Unit0010C748 *, s32);

/* While attacking, tests whether the blow reaches the target. */
s32 BtlUnitAttackReaches(Unit0010C748 *unit) {
    f32 reach;
    f32 radius;
    f32 x;
    f32 z;
    Unit0010C748 *target;

    if (btlPhase != 0x80) {
        return 0;
    }
    if (unit->id < 4) {
        Skill0010C748 *skill = (Skill0010C748 *)(btlChrParams + (*(s32 *)unit->stats * 0x50 - 0x50));

        if (unit->state == 0x85) {
            reach = skill->reach;
            radius = skill->radius;
        } else {
            reach = skill->reach2;
            radius = skill->radius2;
        }
    } else {
        Move0010C748 *move = (Move0010C748 *)(unit->stats + (unit->move * 0x3C + 0xDC));

        reach = move->reach;
        radius = move->radius;
    }
    x = (unit->size + reach) * njSin(unit->facing) + unit->x;
    z = (unit->size + reach) * njCos(unit->facing) + unit->z;
    TimedPointPush(x, z, radius);
    target = &D_00161B18_[unit->target];
    if (njSqrt((x - target->x) * (x - target->x) + (z - target->z) * (z - target->z)) <= target->size + radius) {
        BtlHudMissMarkerSet(unit, 0);
        return 1;
    }
    BtlHudMissMarkerSet(unit, 1);
    return 0;
}
