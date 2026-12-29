#include "common.h"
#include "slots.h"

typedef struct {
    f32 x, y, z;
} Vec0011AA18;

typedef struct {
    s32 kind;
} Model0011AA18;

typedef struct {
    u8 pad0[0xC];
    s32 max;                    /* +0xC */
    s32 hp;
    s32 mp_max;                 /* +0x14 */
    s32 mp;                     /* +0x18 */
    u8 pad1C[0x18];
    s32 agility;                /* +0x34 */
    u8 pad38[0x60];
    s32 immune;                 /* +0x98 */
    s32 status;                 /* +0x9C */
    u8 padA0[0x40];
    s32 resist;                 /* +0xE0 */
    s32 stage[4];               /* +0xE4 */
    u8 padF4[4];
    s32 slow_timer;             /* +0xF8 */
    s32 poison_timer;           /* +0xFC */
    u8 pad100[8];
    s32 regen_timer;            /* +0x108 */
    s32 mp_timer;               /* +0x10C */
    u8 pad110[4];
    s32 poison_period;          /* +0x114 */
    s32 mp_period;              /* +0x118 */
    s32 regen_period;           /* +0x11C */
    u8 pad120[8];
    f32 haste;                  /* +0x128 */
} Vital0011AA18;

typedef struct Unit0011AA18 {
    s32 id;                     /* +0x0 */
    u8 pad4[4];
    s32 flags;                  /* +0x8 */
    u8 pad8C[0x24];
    s32 model;                  /* +0x30 */
    s32 last_model;             /* +0x34 */
    f32 frame;                  /* +0x38 */
    f32 speed;                  /* +0x3C */
    f32 end;                    /* +0x40 */
    f32 loop;                   /* +0x44 */
    s32 state;                  /* +0x48 */
    s32 ticks;                  /* +0x4C */
    u8 pad50[0x10];
    s32 reaction;               /* +0x60 */
    u8 pad64[0x1C];
    Vec0011AA18 pos;            /* +0x80 */
    u8 pad8C2[0x1C];
    s32 yaw;                    /* +0xA8 */
    u8 padAC[0x14];
    s32 knock;                  /* +0xC0 */
    f32 height;                 /* +0xC4 */
    f32 stun;                   /* +0xC8 */
    f32 stun_step;              /* +0xCC */
    f32 push;                   /* +0xD0 */
    f32 push_scale;             /* +0xD4 */
    s32 delay;                  /* +0xD8 */
    u8 padDC[0xC];
    void (*update)(struct Unit0011AA18 *);      /* +0xE8 */
    u8 padEC[4];
    void (*before)(struct Unit0011AA18 *);      /* +0xF0 */
    void (*after)(struct Unit0011AA18 *);       /* +0xF4 */
    u8 padF8[0x28];
    Model0011AA18 *models;      /* +0x120 */
    Vital0011AA18 vital;        /* +0x124 */
} Unit0011AA18;

extern s32 btlPhase;
extern s32 btlActingUnit;
extern s32 btlHitStoredDamage[];
extern f32 btlAverageSpeed;
extern s32 btlPartyLeft;
extern s32 btlRageTimer;
extern f32 btlStunStageRates[];
extern f32 btlSpeedStageRates[];
extern f32 btlUnitHpRegen[];
extern f32 btlUnitMpRegen[];
extern void (*btlUnitCallbacks[])(Unit0011AA18 *);
extern void UnitHitReaction(Unit0011AA18 *, s32, f32, s32);
extern void BtlHudStatChangeShow(Unit0011AA18 *);
extern void BtlUnitChangeHp(Unit0011AA18 *, s32, s32);
extern void UnitStatusApply(Unit0011AA18 *, s32);
extern void *UnitPartPosition(s32, s32);
extern void BtlHudDamageNumSpawn(s32, void *, s32);
extern void SePlay(s32, Vec0011AA18 *);
extern s32 UnitMotionEventsRun(Unit0011AA18 *, s32);
extern void FxAfterimageUpdate(Unit0011AA18 *);
extern void FxUnitUpdate(Unit0011AA18 *);

#define RandF() ((f32) syRand() * 0.000030517578125f)

static inline void Stage0011AA18(Vital0011AA18 *vital, s32 which) {
    vital->stage[which]--;
    if (vital->stage[which] < -5) {
        vital->stage[which] = -5;
    } else if (vital->stage[which] > 5) {
        vital->stage[which] = 5;
    }
}

void UnitTurnTick(Unit0011AA18 *unit) {
    Vital0011AA18 *vital;
    f32 goal;
    f32 h;
    f32 k;
    f32 roll;
    s32 bits;
    s32 n;
    s32 max;

    if (btlPhase == 0x80 && btlActingUnit == 12) {
        if (btlHitStoredDamage[unit->id] > 0) {
            btlHitStoredDamage[unit->id]--;
        } else if (unit->delay > 0) {
            unit->delay--;
        } else if (unit->push > 0.0f) {
            unit->push -= (f32) unit->vital.agility / btlAverageSpeed / ((f32) btlPartyLeft * 60.0f + 240.0f);
            if (unit->push < 0.0f) {
                unit->push = 0.0f;
            }
        } else {
            if (unit->knock == 2) {
                unit->stun -= unit->stun_step;
            } else {
                k = 1.0f;
                if (btlRageTimer > 0 && unit->models->kind == 3) {
                    k = 2.0f;
                }
                if (unit->vital.status & 0x10) {
                    k *= 0.5f;
                } else if (unit->vital.status & 9) {
                    k *= 0.75f;
                }
                unit->stun -= unit->stun_step * btlStunStageRates[unit->vital.stage[2] + 5] * k;
            }
            if (unit->stun <= 0.0f) {
                unit->stun = 0.0f;
                unit->push_scale = 1.0f;
            }
        }
        vital = &unit->vital;
        if ((vital->status & 0x11) && (unit->state >= 0x80 || (vital->status & 6))) {
            if (--vital->poison_timer <= 0) {
                vital->poison_timer = vital->poison_period;
                if (vital->status & 0x10) {
                    roll = RandF();
                    if (!(vital->status & 6)) {
                        UnitHitReaction(unit, unit->yaw, 0.0f, 0);
                    }
                    if (roll < 0.2f) {
                        if (roll < 0.05f) {
                            bits = 1;
                        } else if (roll < 0.1f) {
                            bits = 2;
                        } else if (roll < 0.15f) {
                            bits = 4;
                        } else {
                            bits = 8;
                        }
                        switch (bits & ~vital->resist) {
                        case 1:
                            Stage0011AA18(vital, 0);
                            BtlHudStatChangeShow(unit);
                            break;
                        case 2:
                            Stage0011AA18(vital, 1);
                            BtlHudStatChangeShow(unit);
                            break;
                        case 4:
                            Stage0011AA18(vital, 2);
                            BtlHudStatChangeShow(unit);
                            break;
                        case 8:
                            Stage0011AA18(vital, 3);
                            vital->haste = btlSpeedStageRates[vital->stage[3] + 5];
                            BtlHudStatChangeShow(unit);
                            break;
                        default:
                            BtlUnitChangeHp(unit, (s32) ((f32) vital->max * 0.05f), 1);
                            break;
                        }
                    } else {
                        bits = 0;
                        if (roll < 0.25f) {
                            bits = 2;
                        } else if (roll < 0.3f) {
                            bits = 4;
                        } else if (roll < 0.35f) {
                            bits = 8;
                        } else if (roll < 0.4f) {
                            bits = 0x20;
                        } else if (roll < 0.45f) {
                            bits = 0x40;
                        }
                        bits &= ~vital->immune;
                        if (bits == 0) {
                            BtlUnitChangeHp(unit, (s32) ((f32) vital->max * 0.05f), 1);
                        } else {
                            UnitStatusApply(unit, bits);
                        }
                    }
                } else {
                    BtlUnitChangeHp(unit, (s32) ((f32) vital->max * 0.01f), 1);
                }
            }
        }
        if (vital->status & 8) {
            if (--vital->slow_timer <= 0) {
                vital->status &= ~8;
            }
        }
        if (btlUnitHpRegen[unit->id] > 0.0f) {
            if (--vital->regen_timer <= 0) {
                vital->regen_timer = vital->regen_period;
                BtlUnitChangeHp(unit, (s32) ((f32) -vital->max * btlUnitHpRegen[unit->id]), 1);
            }
        }
        if (btlUnitMpRegen[unit->id] > 0.0f) {
            if (--vital->mp_timer <= 0) {
                vital->mp_timer = vital->mp_period;
                vital->mp += (s32) ((f32) vital->mp_max * btlUnitMpRegen[unit->id]);
                if (vital->mp < 0) {
                    vital->mp = 0;
                } else if (vital->mp_max < vital->mp) {
                    vital->mp = vital->mp_max;
                }
                BtlHudDamageNumSpawn((s32) ((f32) vital->mp_max * btlUnitMpRegen[unit->id]), UnitPartPosition(unit->id, 1), 2);
                SePlay(10, &unit->pos);
            }
        }
    }
    if (unit->knock == 1) {
        h = unit->height;
        if (h < 0.0f) {
            unit->height = h + 4.0f;
            if (0.0f <= h + 4.0f) {
                unit->knock = 0;
            }
        } else {
            h += 4.0f;
            unit->height = h;
            if (364.0f <= h) {
                unit->height = h - 428.0f;
            }
        }
    } else {
        switch (unit->knock) {
        case 0:
            goal = 200.0f - (unit->stun + unit->push) * 200.0f;
            break;
        case 2:
            goal = 300.0f - unit->stun * 100.0f - unit->push * 200.0f;
            break;
        }
        if (goal - unit->height > 4.0f) {
            unit->height += 4.0f;
        } else if (goal - unit->height < -4.0f) {
            unit->height -= 4.0f;
        } else {
            unit->height = goal;
        }
    }
    if (btlActingUnit == 12 || (unit->reaction & 8)) {
        if (unit->before != NULL) {
            unit->before(unit);
        }
        n = 0;
        unit->frame += unit->speed;
        if (unit->loop < unit->frame) {
            n = UnitMotionEventsRun(unit, 0);
            unit->frame = unit->end;
            unit->model = unit->last_model;
        }
        UnitMotionEventsRun(unit, n);
        unit->update(unit);
        unit->ticks++;
        if (unit->flags & 2) {
            FxAfterimageUpdate(unit);
        }
        if (unit->after != NULL) {
            unit->after(unit);
        }
    }
    if (btlUnitCallbacks[unit->id] != NULL) {
        btlUnitCallbacks[unit->id](unit);
    }
    FxUnitUpdate(unit);
}
