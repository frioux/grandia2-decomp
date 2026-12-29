/* Parked: score 20. Only the 1 and the 0x80 of the stun's next state and step have each other's registers. */
#include "common.h"
#include "slots.h"
#include "btl_motion.h"

/* Parked: score 5055. The damage routine as real C: two saved registers are swapped and the motion setup is scheduled
 * differently. */

typedef struct {
    f32 x, y, z;
} Vec;

typedef struct {
    u8 pad0[0x38];
    Motion *fall; /* +0x38 */
    u8 pad3C[0x10];
    Motion *fallShape; /* +0x4C */
    u8 pad50[0xC];
    Motion *down;     /* +0x5C */
    void *fallEvents; /* +0x60 */
    u8 pad64[0x30];
    void *downEvents; /* +0x94 */
} Model;

typedef struct {
    u8 pad0[0xC];
    s32 max; /* +0xC */
    s32 hp;  /* +0x10 */
    u8 pad14[0x20];
    s32 agility; /* +0x34 */
    u8 pad38[0x64];
    s32 status; /* +0x9C */
    u8 padA0[0x2C];
    s32 wait;      /* +0xCC */
    s32 wait_cast; /* +0xD0 */
    u8 padD4[0x10];
    s32 effects[4]; /* +0xE4 */
} Vital;

typedef struct {
    s32 id;    /* +0x0 */
    s32 owner; /* +0x4 */
    u8 pad8[0x20];
    Motion *motion;   /* +0x28 */
    Motion *shape;    /* +0x2C */
    void *events;     /* +0x30 */
    void *nextEvents; /* +0x34 */
    f32 frame;        /* +0x38 */
    f32 speed;        /* +0x3C */
    f32 last;         /* +0x40 */
    f32 end;          /* +0x44 */
    s32 state;        /* +0x48 */
    u8 pad4C[0xC];
    s32 target;   /* +0x58 */
    s32 attacker; /* +0x5C */
    s32 reaction; /* +0x60 */
    s32 flags;    /* +0x64 */
    u8 pad68[0xC];
    s32 rank; /* +0x74 */
    s32 move; /* +0x78 */
    s32 unk7C;
    Vec pos; /* +0x80 */
    s32 unk8C;
    u8 pad90[0x30];
    s32 knock; /* +0xC0 */
    u8 padC4[4];
    f32 stun;       /* +0xC8 */
    f32 stun_step;  /* +0xCC */
    f32 push;       /* +0xD0 */
    f32 push_scale; /* +0xD4 */
    s32 delay;      /* +0xD8 */
    s32 next_state; /* +0xDC */
    s32 next_step;  /* +0xE0 */
    u8 padE4[0x3C];
    Model *models; /* +0x120 */
    Vital vital;   /* +0x124 */
    u8 pad218[0x254 - 0x218];
} Unit;

typedef struct {
    u8 pad0[0x48];
    s32 data; /* +0x48 */
    u8 pad4C[4];
} Item;

typedef struct {
    u8 pad0[0x16];
    s8 target; /* +0x16 */
    u8 pad17[0x19];
    u8 flags; /* +0x30 */
    u8 pad31[0x3B];
} Move;

typedef struct {
    s8 kind;
    u8 pad1[0x15];
    s8 flags; /* +0x16 */
} Effect;

typedef struct {
    u8 pad0[0xC];
    f32 x;
    u8 pad10[4];
    f32 z;
} View;

extern Unit btlUnits[];
extern s32 btlIpPanelShake[];
extern s32 btlHitStoredDamage[];
extern f32 btlUnitKnockbackScale[];
extern s32 btlFlags;
extern s32 btlActingUnit;
extern s32 btlPendingFocusUnit;
extern s32 btlVictoryVariant;
extern s32 btlPartyLeft;
extern s32 btlEnemiesLeft;
extern f32 btlAverageSpeed;
extern s32 btlCameraFacingYaw;
extern s32 btlPhase;
extern s32 btlSlowSkip;
extern s32 btlSlowTimer;
extern Item *gItems;
extern u8 *gPartyMoves;
extern View btlCameraView;
extern void BtlSchedActStart(Unit *);
extern void BtlUnitSetState(Unit *, s32);
extern void BtlHudComboPopupAdd(s32);
extern s32 AiPickTarget(Unit *, s32, s32);
extern void AiEnemyChooseCommand(Unit *, s32);
extern void BtlFadeStart(s32, u32, u32, s32);
extern s32 SePlay(s32, Vec *);

void BtlUnitApplyDamage(Unit *unit, s32 damage, s32 push, s32 stun) {
    Vital *vital = &unit->vital;
    s32 action;
    s32 wait;

    if (damage > 0 && unit->id < 4) {
        btlIpPanelShake[unit->id] = 0x20;
    }
    vital->hp -= damage;
    if (vital->hp <= 0) {
        if (btlFlags & 0x400000) {
            vital->hp = vital->max;
            vital->status = 0;
            vital->effects[3] = 0;
            vital->effects[2] = 0;
            vital->effects[1] = 0;
            vital->effects[0] = 0;
        } else {
            vital->hp = 0;
            vital->effects[3] = 0;
            vital->effects[2] = 0;
            vital->effects[1] = 0;
            vital->effects[0] = 0;
            vital->status = 0x80;
            unit->reaction = 0;
            if (unit->owner != 0 && btlUnits[unit->owner].state < 0x40) {
                if (btlActingUnit == unit->owner) {
                    unit->reaction = 8;
                }
            } else if (btlActingUnit == 12) {
                BtlSchedActStart(unit);
            } else if (btlPendingFocusUnit < 0) {
                btlPendingFocusUnit = unit->id;
            }
            BtlUnitSetState(unit, 2);
            unit->next_state = 0x80;
            unit->next_step = 1;
            BtlHudComboPopupAdd(unit->id);
            unit->knock = 0;
            btlHitStoredDamage[unit->id] = 0;
            unit->stun = 1.0f;
            if (unit->id < 4) {
                SET_MOTION(unit, unit->models->down, unit->models->downEvents, 0.0f);
                unit->speed = 0.5f;
                unit->frame = 3.0f;
                btlVictoryVariant = 2;
                unit->last = unit->end;
                btlPartyLeft--;
                unit->nextEvents = 0;
                unit->pos.y = 0.0f;
                if (btlPartyLeft <= 0) {
                    return;
                }
                {
                    Unit *other;
                    s32 i;

                    for (i = 0, other = btlUnits; i < 12; i++, other++) {
                        if (other->state >= 0x40 && other->target == unit->id) {
                            if (i < 4) {
                                action = other->state < 0x80 ? other->next_state : other->state;
                                if (action == 0xA3) {
                                    Effect *effect = (Effect *)((u8 *)gItems + gItems[other->move].data);

                                    if (effect->kind < 5 || effect->kind == 8) {
                                        if (effect->flags & 0x80) {
                                            continue;
                                        }
                                    }
                                } else if (action == 0xA0) {
                                    Move *move = (Move *)(gPartyMoves + other->move * 0x6C);

                                    if (move->target < 5 || move->target == 8) {
                                        if (move->flags & 0x80) {
                                            continue;
                                        }
                                    }
                                }
                                other->target = AiPickTarget(other, 1, 0x1004);
                            } else {
                                other->target = AiPickTarget(other, 0, 0x1004);
                            }
                        }
                    }
                }
                return;
            } else {
                s32 i;
                for (i = 4; i < 12; i++) {
                    if (btlUnits[i].state >= 0x40 && btlUnits[i].owner == unit->id) {
                        BtlUnitApplyDamage(&btlUnits[i], 9999999, 0, 0);
                    }
                }
                SET_MOTION_SHAPE(unit, unit->models->fall, unit->models->fallShape, unit->models->fallEvents, 0.0f);
                unit->nextEvents = 0;
                btlEnemiesLeft--;
                unit->pos.y = 0.0f;
                unit->last = unit->end;
                if (btlEnemiesLeft > 0) {
                    {
                        Unit *other;
                        s32 i;

                        for (i = 0, other = btlUnits; i < 12; i++, other++) {
                            if (other->state >= 0x40 && other->target == unit->id) {
                                if (i < 4) {
                                    other->target = AiPickTarget(other, 0, 0x1004);
                                } else {
                                    other->target = AiPickTarget(other, 1, 0x1004);
                                }
                            }
                        }
                    }
                    return;
                }
                {
                    Unit *other;
                    s32 i;
                    s32 leader;

                    btlCameraFacingYaw =
                        ((s32)(atan2f(btlCameraView.x, btlCameraView.z) * 65536.0 / 6.283184) - 0x8000) & 0xFFFF;
                    other = btlUnits;
                    if (btlUnits[unit->attacker].state >= 0x40) {
                        leader = unit->attacker;
                    } else {
                        for (i = 0; i < 4; i++, other++) {
                            if (other->state >= 0x40) {
                                break;
                            }
                        }
                        leader = i;
                    }
                    for (i = 0, other = btlUnits; i < 4; i++, other++) {
                        if (other->state >= 0x40) {
                            other->stun_step = 0.0f;
                            other->vital.status &= ~6;
                            if (i != leader) {
                                if (other->state >= 0x80) {
                                    other->nextEvents = 0;
                                    other->events = 0;
                                    BtlUnitSetState(other, 0x82);
                                } else {
                                    other->next_state = 0x82;
                                    other->next_step = 0;
                                }
                                other->target = leader;
                            }
                        }
                    }
                    btlPhase = 0x81;
                    return;
                }
            }
        }
    }
    if (stun > 0) {
        SePlay(0x14, &unit->pos);
        unit->stun = (f32)stun * 0.0001f;
        unit->stun_step = (f32)unit->vital.agility / btlAverageSpeed / ((f32)btlPartyLeft * 60.0f + 240.0f);
        unit->next_state = 0x80;
        unit->next_step = 1;
        unit->knock = 0;
        if (unit->id >= 4 && unit->rank >= 5) {
            AiEnemyChooseCommand(unit, 1);
        }
        BtlFadeStart(1, 0xC0FFFFFF, 0xFFFFFF, 0x10);
        if (btlActingUnit == 12) {
            btlSlowSkip = 2;
            btlSlowTimer = 0x30;
        }
    } else if (push > 0) {
        if (unit->stun > 0.0f) {
            SePlay(0x13, &unit->pos);
            if (unit->knock < 2) {
                unit->push += (f32)push * 0.0001f * unit->push_scale * btlUnitKnockbackScale[unit->id];
            } else {
                unit->push += (f32)push * 0.0002f * unit->push_scale * btlUnitKnockbackScale[unit->id];
            }
            unit->push_scale -= 0.25f;
            if (unit->push_scale < 0.25f) {
                unit->push_scale = 0.25f;
            }
        }
    }
    if (!(unit->flags & 0x400)) {
        if (unit->state == 0x42) {
            wait = vital->wait_cast;
        } else {
            wait = vital->wait;
        }
        if (unit->delay < wait) {
            unit->delay = wait;
        }
    }
    if (btlVictoryVariant == 0 && unit->id < 4) {
        btlVictoryVariant = 1;
    }
}
