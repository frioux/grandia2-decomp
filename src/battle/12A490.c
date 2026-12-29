#include "common.h"

typedef struct {
    f32 x, y, z;
} Vec3f;

typedef struct {
    u8 pad0[0x40];
    s16 reach;
    u8 pad42[2];
    s16 skillReach;
    u8 pad46[0xA];
} ChrParam;

typedef struct {
    u8 pad0[0xFC];
    s16 reach;
    u8 padFE[0x3A];
} EnemyMove;

typedef struct {
    s32 id;
    u8 pad4[0x44];
    s32 state;
    u8 pad4C[0xC];
    s32 target;
    u8 pad5C[0x14];
    f32 radius;
    s32 move;
    u8 pad78[8];
    Vec3f position;
    u8 pad8C[0x94];
    s32 *kind;
    u8 pad124[0x38];
    s32 speed;
    u8 pad160[0xEC];
    f32 scale;
    u8 pad250[4];
} Unit;

typedef struct {
    Vec3f position;
    u8 padC[0x248];
} UnitPlace;

extern Unit btlUnits[];
extern UnitPlace btlUnitPositions[];
extern ChrParam *btlChrParams;
extern s32 btlActingUnit;
extern s32 BtlUnitMoveToward(Unit *, Vec3f *, s32, f32, f32);

/* Walks a unit up to its target, as far as its attack reaches. */
s32 BtlUnitApproachTarget(Unit *unit) {
    s32 target = unit->target;
    UnitPlace *at = &btlUnitPositions[target];
    f32 speed;
    f32 reach;

    speed = (unit->speed * 9.6f) * (btlActingUnit == 12 ? unit->scale : 0.01f);
    reach = unit->radius + btlUnits[target].radius;
    if (unit->id < 4) {
        ChrParam *param = &btlChrParams[*unit->kind - 1];

        if (unit->state == 0x86) {
            reach += param->skillReach;
        } else {
            reach += param->reach;
        }
    } else {
        reach += ((EnemyMove *)(unit->move * 0x3C + (u8 *)unit->kind))->reach;
    }
    return BtlUnitMoveToward(unit, at, 3, speed, reach);
}
