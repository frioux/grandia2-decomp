#include "common.h"
#include "battle.h"

extern void func_0011A2C8(u8 *, s32);

void func_0011E0F0(u8 *p, s32 value) {
    if (*(s32 *)(p + 0x134) > 0) {
        *(f32 *)(p + 0x3C) = 0.5f;
        *(s32 *)(p + 0xEC) = value;
        func_0011A2C8(p, 0x7F);
    }
}

typedef struct {
    s32 unk0;
    BattleUnit *unit;
    s32 facing;
    s32 unkC;
    s32 action;
    u8 pad14[0xC];
    s32 unk20;
    u8 pad24[0x18];
    s32 unk3C;
    u8 pad40[0x10];
} Reaction11E120;

typedef struct {
    u8 pad0[0x10];
    s32 hp;
    u8 pad14[0xB4];
    f32 weight;
} Stats11E120;

typedef struct {
    u8 pad0[0x60];
    u32 flags;
    u8 pad64[0xC0];
    Stats11E120 stats;
} Unit11E120;

extern s32 btlActingUnit;
extern void func_0011CB08(Reaction11E120 *);
extern void func_0011C9A8(BattleUnit *, s32, s32, f32);
extern void func_00137438(s32, BattleUnit *);

/* Makes a living unit react to a hit of some strength from a direction. */
void UnitHitReaction(BattleUnit *unit, s32 facing, s32 flags, f32 power) {
    Stats11E120 *stats = &((Unit11E120 *)unit)->stats;
    Reaction11E120 first;
    Reaction11E120 second;

    if (stats->hp <= 0) {
        return;
    }
    if (unit->id == btlActingUnit) {
        return;
    }
    if (!(flags & 4)) {
        power *= stats->weight;
    }
    if (((Unit11E120 *)unit)->flags & 4) {
        if (flags & 1) {
            first.unkC = -2;
            first.unk20 = 0x400;
            first.unit = unit;
            first.facing = facing;
            if (flags & 0xFF00) {
                first.unk3C = ((flags & 0xFF00) >> 8) - 1;
            } else {
                first.unk3C = -1;
            }
            first.action = 0x41;
            func_0011CB08(&first);
        }
        func_0011C9A8(unit, facing, 0x43, power);
    } else {
        if (flags & 1) {
            second.unit = unit;
            second.facing = facing;
            if (flags & 2) {
                second.unkC = -1;
            } else {
                second.unkC = -2;
            }
            second.unk20 = 0;
            if (flags & 0xFF00) {
                second.unk3C = ((flags & 0xFF00) >> 8) - 1;
            } else {
                second.unk3C = -1;
            }
            second.action = 0x41;
            func_0011CB08(&second);
        } else if (flags & 2) {
            func_00137438(0, unit);
        }
        func_0011C9A8(unit, facing, 0x41, power);
    }
}

typedef struct {
    u8 pad0[0xC];
    s32 max_hp;
    s32 hp;
    u8 pad14[0x88];
    s32 status;
} Stats11E278;

typedef struct {
    u8 pad0[0x124];
    Stats11E278 stats;
} Unit11E278;

extern s32 D_00165640;
extern Vec3f *UnitPartPosition(s32, s32);
extern void func_001205C0(s32, Vec3f *, s32);
extern void func_001206A8(BattleUnit *, s32, f32, f32, f32);
extern void func_0012E4A0(BattleUnit *);
extern void BtlHudDamageNumSpawn(s32, Vec3f *, s32);
extern u32 SePlay(s32, f32 *);
extern void func_0011BD68(BattleUnit *, s32, s32, s32);

/* Takes a unit's hit points away, or gives them back for a negative amount. */
void func_0011E278(BattleUnit *unit, s32 damage, s32 flags) {
    Stats11E278 *stats = &((Unit11E278 *) unit)->stats;
    Vec3f pos;
    if ((D_00165640 != 0x80) && (damage >= 0)) {
        return;
    }
    if (stats->hp <= 0) {
        return;
    }
    pos = *UnitPartPosition(unit->id, 1);
    if (damage >= 0) {
        if (!(flags & 2)) {
            func_001205C0(1, &pos, unit->facing);
            if (!((*((s32 *) (&unit->pad8[0]))) & 0x20)) {
                func_001206A8(unit, 0, 1.0f, 0.0f, 0.0f);
            }
        }
        if (flags & 4) {
            func_0012E4A0(unit);
        }
        if (flags & 1) {
            BtlHudDamageNumSpawn(damage, &pos, 5);
        }
        SePlay(0x17, unit->position);
        if (!(stats->status & 6)) {
            func_0011C9A8(unit, unit->facing, 0x41, 0.0f);
        }
    } else {
        stats->hp -= damage;
        if (stats->hp < 0) {
            stats->hp = 0;
        } else
            if (stats->hp > stats->max_hp) {
            stats->hp = stats->max_hp;
        }
        if (flags & 1) {
            BtlHudDamageNumSpawn(-damage, &pos, 1);
        }
        SePlay(0xA, unit->position);
        return;
    }
    func_0011BD68(unit, damage, 0, 0);
}
