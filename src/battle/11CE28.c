#include "common.h"
#include "slots.h"

typedef struct {
    s32 id;
} Kind0011CE28;

typedef struct {
    u8 pad0[0xC];
    s32 hp_max;                 /* +0xC */
    s32 hp;
    s32 mp_max;                 /* +0x14 */
    s32 mp;
    s32 sp_max;                 /* +0x1C */
    s32 sp;
    u8 pad24[0x78];
    s32 status;                 /* +0x9C */
    u8 padA0[0x34];
    s32 guard;                  /* +0xD4 */
    s32 guard_alt;              /* +0xD8 */
    u8 padDC[4];
    s32 locked;                 /* +0xE0 */
    s32 buffs[4];               /* +0xE4 */
    u8 padF4[0x34];
    f32 speed;                  /* +0x128 */
} Vital0011CE28;

typedef struct {
    s32 id;                     /* +0x0 */
    s32 owner;                  /* +0x4 */
    u8 pad8[0x40];
    s32 state;                  /* +0x48 */
    u8 pad4C[4];
    s32 step;                   /* +0x50 */
    u8 pad54[8];
    s32 attacker;               /* +0x5C */
    s32 flags60;                /* +0x60 */
    s32 flags64;                /* +0x64 */
    u8 pad68[0xC];
    s32 rank;                   /* +0x74 */
    u8 pad78[8];
    f32 pos[3];                 /* +0x80 */
    u8 pad8C[0x34];
    s32 knock;                  /* +0xC0 */
    u8 padC4[4];
    f32 stun;                   /* +0xC8 */
    u8 padCC[0x10];
    s32 next_state;             /* +0xDC */
    s32 next_step;              /* +0xE0 */
    u8 padE4[0x3C];
    Kind0011CE28 *models;       /* +0x120 */
    Vital0011CE28 vital;        /* +0x124 */
} Unit0011CE28;

typedef struct {
    Unit0011CE28 *attacker;
    Unit0011CE28 *target;       /* +0x4 */
    s32 facing;                 /* +0x8 */
    s32 damage;                 /* +0xC */
    s32 kind;                   /* +0x10 */
    s32 push;                   /* +0x14 */
    s32 stun;                   /* +0x18 */
    f32 power;                  /* +0x1C */
    s32 flags;                  /* +0x20 */
    s32 stats[4];               /* +0x24 */
    s32 pad34;
    s32 effects;                /* +0x38 */
    s32 pad3C[2];
    s32 type;                   /* +0x44 */
    s32 pad48[2];
} Hit0011CE28;

typedef struct {
    u8 pad0[0x2C];
    u8 sp_take;                 /* +0x2C */
    u8 sp_other;
    u8 sp_big;
    u8 pad2F[0x21];
} Move0011CE28;

extern s32 btlPhase;
extern s32 btlActingUnit;
extern Move0011CE28 *btlChrParams;
extern s32 btlUnitSpTakeBonus[];
extern f32 btlUnitHpDrainRate[];
extern f32 btlUnitMpDrainRate[];
extern s32 btlUnitDamageIgnore[];
extern f32 btlUnitMpAbsorb[];
extern f32 btlSpeedStageRates[];
extern f32 btlChar3Gauge[];
extern s32 btlUnitPendingReflect[];
extern void BtlUnitSetState(Unit0011CE28 *, s32);
extern void BtlUnitApplyDamage(Unit0011CE28 *, s32, s32, s32);
extern s32 UnitStatusApply(Unit0011CE28 *, s32);
extern void BtlUnitHitReact(Unit0011CE28 *, f32, s32, s32);
extern void BtlHitShowEffect(Hit0011CE28 *);
extern void BtlHitStoreActionDamage(Unit0011CE28 *, Unit0011CE28 *);
extern void BtlHitCalc(Hit0011CE28 *);
extern void FxHitSpawn(s32, s32, f32 *, s32);
extern void DamageGaugeAdd(s32, Unit0011CE28 *);
extern void BtlHudDamageNumSpawn(s32, f32 *, s32);
extern void BtlHudStatChangeShow(Unit0011CE28 *, s32);
extern f32 *UnitPartPosition(s32, s32);
extern s32 SePlay(s32, f32 *);

#define RAND() syRand()
#define ROUND (*(f32 (**)(f32))ceilf_3Slot)

#define RANGE(value, max)           \
    if (value < 0) {                \
        value = 0;                  \
    } else if (max < value) {       \
        value = max;                \
    }

#define BUFF(n, bit)                                        \
    if (hit.stats[n] != 0 && !(vital->locked & (bit))) {    \
        vital->buffs[n] += hit.stats[n];                    \
        if (vital->buffs[n] < -5) {                         \
            vital->buffs[n] = -5;                           \
        } else if (vital->buffs[n] > 5) {                   \
            vital->buffs[n] = 5;                            \
        }                                                   \
        changed |= bit;                                     \
    }

#define UNBUFF(n, bit)              \
    if (vital->buffs[n] < 0) {      \
        vital->buffs[n] = 0;        \
        changed |= bit;             \
    }

#define IS_HARM ((hit.flags & 0xF) < 5 || (hit.flags & 0xF) == 8)

/* Applies one hit of an action to its target. */
void BtlHitResolve(Unit0011CE28 *attacker, Unit0011CE28 *target, s32 facing) {
    Hit0011CE28 hit;
    Vital0011CE28 *vital = &target->vital;
    s32 value;
    s32 changed;
    f32 chance;
    f32 r;
    s32 move;

    if (btlPhase != 0x80) {
        return;
    }
    hit.attacker = attacker;
    hit.target = target;
    hit.facing = facing;
    BtlHitCalc(&hit);
    if (vital->hp <= 0 && !((hit.effects & 0x80) && IS_HARM)) {
        return;
    }
    if (hit.type == 0xE) {
        BtlHitStoreActionDamage(attacker, target);
        return;
    }
    if (!IS_HARM) {
        if (attacker == target) {
            return;
        }
        if (target->owner != 0 && (target->owner == attacker->id || target->owner == attacker->owner)) {
            return;
        }
        target->attacker = attacker->id;
        if (btlActingUnit == 0xC) {
            if (target->state == 0x44) {
                return;
            }
            if (target->state == 0x80) {
                chance = (f32) (target->flags60 & 0x10 ? vital->guard_alt : vital->guard) * 0.01f;
                if (chance > 0.0f) {
                    if (vital->buffs[3] > 0) {
                        chance += (1.0f - chance) * ((f32) vital->buffs[3] * 0.2f);
                    } else {
                        chance *= (f32) (vital->buffs[3] + 5) * 0.2f;
                    }
                    if ((f32) RAND() * 0.000030517578125f < chance) {
                        target->next_state = target->state;
                        target->next_step = target->step;
                        BtlUnitSetState(target, 0x44);
                        return;
                    }
                }
            }
        }
    }
    if (hit.effects != 0) {
        hit.effects &= 0xFF;
        if (IS_HARM) {
            hit.effects += 0x10000;
            if (hit.type != 0xD && (hit.effects & 0x80) && !(vital->status & 0x80)) {
                hit.type = 0;
                hit.stats[3] = 0;
                hit.stats[2] = 0;
                hit.stats[1] = 0;
                hit.stats[0] = 0;
            }
        }
        hit.effects = UnitStatusApply(target, hit.effects);
        if ((hit.effects & 8) && !IS_HARM) {
            hit.stun = 0;
        }
    }
    if (!(vital->status & 0x80)) {
        value = vital->buffs[0];
        value += vital->buffs[1];
        value += vital->buffs[2];
        value += vital->buffs[3];
        changed = 0;
        if (hit.type == 0x17) {
            r = (f32) RAND() * 0.000030517578125f;
            if (r < 0.25f) {
                hit.stats[0]--;
            } else if (r < 0.5f) {
                hit.stats[1]--;
            } else if (r < 0.75f) {
                hit.stats[2]--;
            } else {
                hit.stats[3]--;
            }
        }
        BUFF(0, 1)
        BUFF(1, 2)
        BUFF(2, 4)
        BUFF(3, 8)
        if (hit.type == 0xD) {
            UNBUFF(0, 1)
            UNBUFF(1, 2)
            UNBUFF(2, 4)
            UNBUFF(3, 8)
        }
        if (hit.type == 0x16) {
            vital->buffs[3] = 0;
            changed = 0xF;
            vital->buffs[2] = 0;
            vital->buffs[1] = 0;
            vital->buffs[0] = 0;
        }
        if (changed > 0) {
            if (changed & 8) {
                vital->speed = btlSpeedStageRates[vital->buffs[3] + 5];
            }
            BtlHudStatChangeShow(target, changed);
            value -= vital->buffs[0];
            value -= vital->buffs[1];
            value -= vital->buffs[2];
            value -= vital->buffs[3];
            if (value < 0) {
                SePlay(0x1F, 0);
            } else {
                SePlay(0x20, 0);
            }
        }
        if ((hit.flags & 0xF) < 4) {
            switch (hit.flags & 0xF) {
            case 1:
                DamageGaugeAdd(-1, target);
                vital->hp += hit.damage;
                RANGE(vital->hp, vital->hp_max)
                if (hit.damage >= 1000) {
                    FxHitSpawn(2, target->id, UnitPartPosition(target->id, 1), (facing - 0x8000) & 0xFFFF);
                } else {
                    FxHitSpawn(4, target->id, UnitPartPosition(target->id, 1), (facing - 0x8000) & 0xFFFF);
                }
                break;
            case 2:
                vital->mp += hit.damage;
                RANGE(vital->mp, vital->mp_max)
                if (hit.damage >= 100) {
                    FxHitSpawn(5, target->id, UnitPartPosition(target->id, 1), (facing - 0x8000) & 0xFFFF);
                } else {
                    FxHitSpawn(6, target->id, UnitPartPosition(target->id, 1), (facing - 0x8000) & 0xFFFF);
                }
                break;
            case 3:
                vital->sp += hit.damage;
                RANGE(vital->sp, vital->sp_max)
                if (hit.damage >= 100) {
                    FxHitSpawn(7, target->id, UnitPartPosition(target->id, 1), (facing - 0x8000) & 0xFFFF);
                } else {
                    FxHitSpawn(8, target->id, UnitPartPosition(target->id, 1), (facing - 0x8000) & 0xFFFF);
                }
                break;
            }
            BtlHudDamageNumSpawn(hit.damage, UnitPartPosition(target->id, 1), hit.flags & 0xF);
            SePlay(0xA, target->pos);
            return;
        }
        if (hit.type == 0x15) {
            target->stun -= (f32) hit.damage / 10000.0f;
            if (target->stun < 0.0f) {
                target->stun = 0.0f;
            }
        }
        if ((hit.flags & 0xF) == 4 || (hit.flags & 0xF) == 7 || (hit.flags & 0xF) == 8) {
            return;
        }
        if ((u32) (hit.type - 0x29) < 10) {
            hit.stun = 0;
            hit.flags |= 0x4000;
        } else if (hit.stun > 0 && target->knock == 2) {
            if (vital->locked & 0x10) {
                hit.stun = 0;
                hit.flags |= 0x800;
            } else {
                hit.flags |= 0x100;
            }
        } else {
            hit.stun = 0;
        }
    }
    if (btlUnitDamageIgnore[target->id] >= hit.damage) {
        hit.damage = 0;
    }
    if (hit.damage <= 0 && (hit.flags & 0xF) != 0xF && hit.kind != 0x43) {
        hit.kind = 0x45;
    }
    if (target->flags64 & 0x400) {
        if (hit.kind != 0x43) {
            hit.kind = 0x45;
        }
        hit.push = 0;
    }
    BtlHitShowEffect(&hit);
    if (!(hit.effects & 6) || IS_HARM) {
        vital->status &= ~2;
        if (hit.stun > 0 && target->id >= 4) {
            target->rank = 5;
        }
        BtlUnitHitReact(target, hit.power, facing, hit.kind);
    }
    if (target->id < 4) {
        if (btlUnitMpAbsorb[target->id] > 0.0f && (hit.flags & 0xF) == 6) {
            vital->mp = (f32) vital->mp + ROUND((f32) hit.damage * btlUnitMpAbsorb[target->id]);
            RANGE(vital->mp, vital->mp_max)
        }
        move = target->models->id - 1;
        switch (target->state) {
        case 0x42:
            vital->sp += btlChrParams[move].sp_take + btlUnitSpTakeBonus[target->id];
            RANGE(vital->sp, vital->sp_max)
            break;
        case 0x43:
            vital->sp += btlChrParams[move].sp_big + btlUnitSpTakeBonus[target->id];
            RANGE(vital->sp, vital->sp_max)
            break;
        default:
            vital->sp += btlChrParams[move].sp_other + btlUnitSpTakeBonus[target->id];
            RANGE(vital->sp, vital->sp_max)
            break;
        }
    }
    if (btlActingUnit == 0xC && (hit.flags & 0xF) == 5) {
        if (btlUnitHpDrainRate[attacker->id] > 0.0f) {
            value = ROUND((f32) hit.damage * btlUnitHpDrainRate[attacker->id]);
            if (vital->hp < value) {
                value = vital->hp;
            }
            attacker->vital.hp += value;
            RANGE(attacker->vital.hp, attacker->vital.hp_max)
            BtlHudDamageNumSpawn(value, UnitPartPosition(attacker->id, 1), 1);
            SePlay(0xA, target->pos);
        }
        if (btlUnitMpDrainRate[attacker->id] > 0.0f) {
            value = ROUND((f32) hit.damage * btlUnitMpDrainRate[attacker->id]);
            if (vital->mp < value) {
                value = vital->mp;
            }
            vital->mp -= value;
            RANGE(vital->mp, vital->mp_max)
            attacker->vital.mp += value;
            RANGE(attacker->vital.mp, attacker->vital.mp_max)
            BtlHudDamageNumSpawn(value, UnitPartPosition(attacker->id, 1), 2);
            SePlay(0xA, target->pos);
        }
        if (attacker->id >= 4 || attacker->models->id != 3) {
            btlUnitPendingReflect[target->id] = (hit.damage & 0xFFFF) + (attacker->id << 16);
        }
    }
    if (hit.type >= 0x1F) {
        if (hit.type < 0x29) {
            value = ROUND((f32) hit.damage * ((f32) (hit.type - 0x1E) * 0.1f));
            if (vital->hp < value) {
                value = vital->hp;
            }
            attacker->vital.hp += value;
            RANGE(attacker->vital.hp, attacker->vital.hp_max)
            BtlHudDamageNumSpawn(value, UnitPartPosition(attacker->id, 1), 1);
            SePlay(0xA, target->pos);
        } else if (hit.type < 0x33) {
            value = ROUND((f32) hit.damage * ((f32) (hit.type - 0x28) * 0.1f));
            if (vital->mp < value) {
                value = vital->mp;
            }
            vital->mp -= value;
            RANGE(vital->mp, vital->mp_max)
            attacker->vital.mp += value;
            RANGE(attacker->vital.mp, attacker->vital.mp_max)
            BtlHudDamageNumSpawn(value, UnitPartPosition(attacker->id, 1), 2);
            SePlay(0xA, target->pos);
            return;
        }
    }
    BtlUnitApplyDamage(target, hit.damage, hit.push, hit.stun);
    if (target->id < 4 && target->models->id == 3) {
        switch (target->state) {
        case 0x41:
            btlChar3Gauge[0] += (f32) RAND() * 0.000030517578125f * 3.0f + 2.0f;
            if (100.0f <= btlChar3Gauge[0]) {
                btlChar3Gauge[1] = 0.33f;
            }
            break;
        case 0x42:
            btlChar3Gauge[0] += (f32) RAND() * 0.000030517578125f * 4.0f + 3.0f;
            if (100.0f <= btlChar3Gauge[0]) {
                btlChar3Gauge[1] = 0.5f;
            }
            break;
        case 0x43:
            btlChar3Gauge[0] += (f32) RAND() * 0.000030517578125f * 4.0f + 3.0f;
            break;
        }
    }
}
