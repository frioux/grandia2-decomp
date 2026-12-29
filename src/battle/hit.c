/* Blows: what each does to the unit it strikes, from its sheet and the attacker's to the sparks and numbers. */
#include "common.h"
#include "slots.h"
#include "btl_motion.h"
#include "btl_hit.h"
#include "btl_camera.h"
#include "btl_tables.h"
#include "btl_fx.h"
#include "btl_ip.h"

#define CEIL (*(f32 (**)(f32))ceilf_3Slot)

/* keeps a sheet's value between 0 and its limit */
#define RANGE(value, max)           \
    if (value < 0) {                \
        value = 0;                  \
    } else if (max < value) {       \
        value = max;                \
    }
/* one of the target's boosts changed by the hit */
#define BOOST(n, bit)                                        \
    if (hit.boosts[n] != 0 && !(sheet->locks & (bit))) {    \
        sheet->boosts[n] += hit.boosts[n];                    \
        if (sheet->boosts[n] < -5) {                         \
            sheet->boosts[n] = -5;                           \
        } else if (sheet->boosts[n] > 5) {                   \
            sheet->boosts[n] = 5;                            \
        }                                                   \
        changed |= bit;                                     \
    }
#define UNLOWER(n, bit)              \
    if (sheet->boosts[n] < 0) {      \
        sheet->boosts[n] = 0;        \
        changed |= bit;             \
    }
/* the hit is for the good of its target */
#define IS_AID ((hit.flags & HIT_KIND) < HIT_WEAPON || (hit.flags & HIT_KIND) == HIT_AID_ALL)
/* the element of the hit against the target's resistance; a miss angers character 3 */
#define WEAKNESS(element_)                                                                                             \
    {                                                                                                                  \
                                                                                                                       \
        hit->element = element_;                                                                                       \
        if (defence->resist[element_] > 0 && !(hit->flags & HIT_WEAK)) {                                                 \
            hit->flags |= HIT_RESISTED;                                                                                      \
            if (MEMBER(hit->attacker)->character == 3) {                                                                      \
                f32 gain = RANDOM() * 10.0f + 10.0f;                                                                    \
                btlChar3Gauge.level += gain;                                                                                 \
            }                                                                                                          \
        } else if (defence->resist[element_] < 0) {                                                                    \
            hit->flags |= HIT_WEAK;                                                                                      \
        }                                                                                                              \
    }

extern s32 btlVictoryVariant;
extern s32 btlSlowSkip;
extern s32 btlSlowTimer;
extern void BtlHudComboPopupAdd(s32);
extern s32 AiPickTarget(Actor *, s32, s32);
extern void AiEnemyChooseCommand(Actor *, s32);
extern void BtlFadeStart(s32, u32, u32, s32);
extern void BtlHudStatusIconShow(Actor *, s32);
extern s32 btlUnitCryDelay[];
extern void DamageGaugeAdd(s32, Actor *);
extern void BtlHudDamageNumSpawn(s32, NJS_VECTOR *, s32);
extern f32 btlSpeedStageRates[];
extern void BtlHudStatChangeShow(Actor *, s32);
extern s32 btlAreaTargetKind;
extern f32 btlPowerStageRates[];

/* Takes health, and when none is left ends the unit's part in the fight. Otherwise
 * the blow pushes it back on the turn gauge: `ipCancel` where it stops an action
 * being prepared, `ipDamage` elsewhere. */
void BtlUnitApplyDamage(Actor *unit, s32 damage, s32 ipDamage, s32 ipCancel) {
    UnitSheet *sheet = &unit->sheet;
    s32 action;
    s32 wait;

    if (damage > 0 && unit->index < 4) {
        btlIpPanelShake[unit->index] = 0x20;
    }
    sheet->hp -= damage;
    if (sheet->hp <= 0) {
        if (btlFlags & BTL_NO_DEATH) {
            sheet->hp = sheet->maxHp;
            sheet->status = 0;
            sheet->boosts[3] = 0;
            sheet->boosts[2] = 0;
            sheet->boosts[1] = 0;
            sheet->boosts[0] = 0;
        } else {
            sheet->hp = 0;
            sheet->boosts[3] = 0;
            sheet->boosts[2] = 0;
            sheet->boosts[1] = 0;
            sheet->boosts[0] = 0;
            sheet->status = AIL_DOWN;
            unit->flags = 0;
            if (unit->owner != 0 && btlUnits[unit->owner].life < UNIT_IN_FIGHT) {
                if (btlActingUnit == unit->owner) {
                    unit->flags = UNIT_ACTIVE;
                }
            } else if (btlActingUnit == NO_UNIT) {
                BtlSchedActStart(unit);
            } else if (btlPendingFocusUnit < 0) {
                btlPendingFocusUnit = unit->index;
            }
            BtlUnitSetState(unit, UNIT_DOWN);
            unit->queued = UNIT_WAIT;
            unit->nextStep = 1;
            BtlHudComboPopupAdd(unit->index);
            unit->turnPhase = TURN_WAITING;
            btlHitStoredDamage[unit->index] = 0;
            unit->charge = 1.0f;
            if (unit->index < 4) {
                SET_MOTION(unit, MEMBER(unit)->motions[9], MEMBER(unit)->events[9], 0.0f);
                unit->speed = 0.5f;
                unit->frame = 3.0f;
                btlVictoryVariant = 2;
                unit->last = unit->end;
                btlPartyLeft--;
                unit->nextEvents = 0;
                unit->position.y = 0.0f;
                if (btlPartyLeft <= 0) {
                    return;
                }
                {
                    Actor *other;
                    s32 i;

                    for (i = 0, other = btlUnits; i < 12; i++, other++) {
                        if (other->life >= UNIT_IN_FIGHT && other->target == unit->index) {
                            if (i < 4) {
                                action = other->life < UNIT_WAIT ? other->queued : other->life;
                                if (action == UNIT_ITEM) {
                                    ItemUseData *effect = ITEM_USE(other->command);

                                    if (effect->type < HIT_WEAPON || effect->type == HIT_AID_ALL) {
                                        if (effect->status & AIL_DOWN) {
                                            continue;
                                        }
                                    }
                                } else if (action == UNIT_CAST) {
                                    PartyMove *move = &gPartyMoves[other->command];

                                    if (move->kind < HIT_WEAPON || move->kind == HIT_AID_ALL) {
                                        if (move->ailments & AIL_DOWN) {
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
                    if (btlUnits[i].life >= UNIT_IN_FIGHT && btlUnits[i].owner == unit->index) {
                        BtlUnitApplyDamage(&btlUnits[i], 9999999, 0, 0);
                    }
                }
                SET_MOTION_SHAPE(unit, ENEMY(unit)->motions[4], ENEMY(unit)->shapes[4], ENEMY(unit)->events[4], 0.0f);
                unit->nextEvents = 0;
                btlEnemiesLeft--;
                unit->position.y = 0.0f;
                unit->last = unit->end;
                if (btlEnemiesLeft > 0) {
                    {
                        Actor *other;
                        s32 i;

                        for (i = 0, other = btlUnits; i < 12; i++, other++) {
                            if (other->life >= UNIT_IN_FIGHT && other->target == unit->index) {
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
                    Actor *other;
                    s32 i;
                    s32 leader;

                    btlCameraFacingYaw =
                        ((s32)(atan2f(btlCameraView.v.x, btlCameraView.v.z) * 65536.0 / 6.283184) - 0x8000) & 0xFFFF;
                    other = btlUnits;
                    if (btlUnits[unit->attacker].life >= UNIT_IN_FIGHT) {
                        leader = unit->attacker;
                    } else {
                        for (i = 0; i < 4; i++, other++) {
                            if (other->life >= UNIT_IN_FIGHT) {
                                break;
                            }
                        }
                        leader = i;
                    }
                    for (i = 0, other = btlUnits; i < 4; i++, other++) {
                        if (other->life >= UNIT_IN_FIGHT) {
                            other->rate = 0.0f;
                            other->sheet.status &= ~(AIL_SLEEP | AIL_PARALYSIS);
                            if (i != leader) {
                                if (other->life >= UNIT_WAIT) {
                                    other->nextEvents = 0;
                                    other->events = 0;
                                    BtlUnitSetState(other, UNIT_GATHER);
                                } else {
                                    other->queued = UNIT_GATHER;
                                    other->nextStep = 0;
                                }
                                other->target = leader;
                            }
                        }
                    }
                    btlPhase = PHASE_WON;
                    return;
                }
            }
        }
    }
    if (ipCancel > 0) {
        s32 step = 1;

        SePlay(0x14, &unit->position);
        unit->charge = (f32)ipCancel * 0.0001f;
        unit->rate = TURN_RATE(unit);
        unit->queued = UNIT_WAIT;
        unit->nextStep = step;
        unit->turnPhase = TURN_WAITING;
        if (unit->index >= 4 && unit->skill >= NO_SKILL) {
            AiEnemyChooseCommand(unit, step);
        }
        BtlFadeStart(1, 0xC0FFFFFF, 0xFFFFFF, 0x10);
        if (btlActingUnit == NO_UNIT) {
            btlSlowSkip = 2;
            btlSlowTimer = 0x30;
        }
    } else if (ipDamage > 0) {
        if (unit->charge > 0.0f) {
            SePlay(0x13, &unit->position);
            if (unit->turnPhase < TURN_PREPARING) {
                unit->delay += (f32)ipDamage * 0.0001f * unit->delayScale * btlUnitKnockbackScale[unit->index];
            } else {
                unit->delay += (f32)ipDamage * 0.0002f * unit->delayScale * btlUnitKnockbackScale[unit->index];
            }
            unit->delayScale -= 0.25f;
            if (unit->delayScale < 0.25f) {
                unit->delayScale = 0.25f;
            }
        }
    }
    if (!(unit->options & OPTION_STEADY)) {
        if (unit->life == UNIT_KNOCKED_DOWN) {
            wait = sheet->castHitDelay;
        } else {
            wait = sheet->hitDelay;
        }
        if (unit->halted < wait) {
            unit->halted = wait;
        }
    }
    if (btlVictoryVariant == 0 && unit->index < 4) {
        btlVictoryVariant = 1;
    }
}

/* matching quirk: RANDOM with its slot read as a number, which orders the read
 * after the stores before it */
#define RANDOM_AFTER() (syRand() * (1.0f / 32768.0f))

/* Gives the ailments, each by its own rules, or with AIL_CURES ends them; the
 * ones that took. */
s32 UnitStatusApply(Actor *unit, s32 ailments) {
    UnitSheet *sheet = &unit->sheet;
    if (ailments < AIL_CURES) {
        ailments &= ~sheet->immunity;
        if (ailments & AIL_DOWN) {
            ailments = AIL_DOWN;
            sheet->status = ailments;
            sheet->boosts[3] = 0;
            sheet->boosts[2] = 0;
            sheet->boosts[1] = 0;
            sheet->boosts[0] = 0;
            sheet->hp = 0;
            SePlay(0x18, &unit->position);
        } else {
            sheet->status |= ailments;
            if (sheet->status & AIL_PLAGUE) {
                sheet->status &= ~AIL_POISON;
                ailments &= ~AIL_POISON;
            }
            if (sheet->status & AIL_PARALYSIS) {
                sheet->status &= ~AIL_SLEEP;
                ailments &= ~AIL_SLEEP;
            }
            if (ailments != 0) {
                SePlay(0x11, &unit->position);
            }
            if (ailments & (AIL_POISON | AIL_PLAGUE)) {
                sheet->poisonTimer = sheet->poisonPeriod;
            }
            if (ailments & (AIL_SLEEP | AIL_PARALYSIS)) {
                if (unit->index >= 4) {
                    unit->skill = NO_SKILL;
                }
                BtlUnitHitReact(unit, unit->angle, 0.0f, UNIT_KNOCKED_DOWN);
                unit->queued = UNIT_WAIT;
                unit->nextStep = 1;
                unit->flags &= ~UNIT_GUARDING;
                unit->turnPhase = TURN_WAITING;
                unit->charge = 1.0f;
                unit->rate = 0.0f;
                unit->delayScale = 1.0f;
                unit->halted = 0;
                unit->delay = 0.0f;
                if (ailments & AIL_SLEEP) {
                    sheet->ailmentTimer = (s32)((sheet->ailmentTime * (RANDOM_AFTER() * 0.5f + 0.75f)) * 1.5f);
                } else {
                    sheet->ailmentTimer = (s32)(sheet->ailmentTime * (RANDOM_AFTER() * 0.5f + 0.75f));
                }
            }
            if (ailments & AIL_CONFUSION) {
                if (unit->index >= 4) {
                    unit->skill = NO_SKILL;
                }
                BtlUnitHitReact(unit, unit->angle, 0.0f, UNIT_HIT);
                unit->queued = UNIT_WAIT;
                unit->nextStep = 1;
                unit->flags &= ~UNIT_GUARDING;
                unit->charge = 1.0f;
                unit->turnPhase = TURN_WAITING;
                unit->rate = 0.0f;
                unit->delayScale = 1.0f;
                unit->halted = 0;
                unit->delay = 0.0f;
                sheet->confusionTimer = (s32)((sheet->ailmentTime * (RANDOM_AFTER() * 0.5f + 0.75f)) * 2.0f);
            }
        }
        BtlHudStatusIconShow(unit, ailments);
        return ailments;
    } else {
        ailments &= sheet->status;
        sheet->status &= ~ailments;
        if (ailments & AIL_DOWN) {
            if (unit->index < 4) {
                btlPartyLeft++;
                sheet->hp = sheet->maxHp;
                sheet->status = 0;
                unit->flags = 0;
                unit->nextStep = 0;
                unit->queued = UNIT_WAIT;
                BtlUnitSetState(unit, UNIT_IN_FIGHT);
                unit->flags |= UNIT_ACTIVE;
                unit->step = 1;
                unit->turnPhase = TURN_PUSHED;
                unit->speed = 0.5f;
                unit->gaugePlace = -64.0f;
                unit->charge = 1.0f;
                if (MEMBER(unit)->character == 3) {
                    btlChar3Gauge.level += RANDOM_AFTER() * 20.0f + 30.0f;
                    if (100.0f <= btlChar3Gauge.level) {
                        btlChar3Gauge.chance = 0.25f;
                    }
                }
            }
        }
    }
    return ailments;
}

/* The unit takes a blow: its motion and what it was doing end, and it goes into
 * the state of being hit. */
void BtlUnitHitReact(Actor *unit, s32 angle, f32 power, s32 state) {
    f32 push;

    if (!(unit->options & OPTION_NO_TURN)) {
        unit->angle = angle;
    }
    /* the first speed of a slide that slows by 1 a frame and goes that far */
    push = 1.0f;
    while (power > 0.0f) {
        power -= push;
        push += 1.0f;
    }
    unit->push = push;
    if (btlActingUnit < NO_UNIT) {
        unit->flags |= UNIT_ACTIVE;
    }
    FxTraceStop(unit->index);
    unit->flags &= ~UNIT_OPEN;
    unit->fade = 1.0f;
    if (unit->index < 4) {
        btlUnitCryDelay[unit->index] = 0;
    }
    if ((unit->sheet.status & AIL_PARALYSIS) && unit->life == UNIT_KNOCKED_DOWN) {
        if (unit->state > 0) {
            unit->step = 0;
        }
        return;
    }
    unit->nextEvents = NULL;
    unit->speed = 0.5f;
    unit->events = NULL;
    if (unit->life >= UNIT_WAIT) {
        unit->queued = unit->life;
        unit->nextStep = unit->state;
    }
    BtlUnitSetState(unit, state);
}

/* The sparks, number and sound of a blow. */
void BtlHitShowEffect(Hit *hit) {
    Actor *unit = hit->target;
    NJS_VECTOR at;

    at.x = unit->position.x + unit->radius * 0.5f * njSin(hit->angle);
    at.y = UnitPartPosition(unit->index, 1)->p.y;
    at.z = unit->position.z + unit->radius * 0.5f * njCos(hit->angle);
    if (hit->flags & HIT_GUARDED) {
        FxHitSpawn(3, unit->index, &at, hit->angle);
        SparkSpawn(8, &at, hit->angle);
        if (hit->damage >= 0) {
            BtlFadeStart(1, 0xC00080FF, 0x80FF, 0x10);
        }
    } else {
        if (hit->damage >= 0) {
            DamageGaugeAdd(hit->damage, unit);
        } else if (hit->damage == HIT_GAUGE_ONLY) {
            DamageGaugeAdd(0, unit);
        }
        if (hit->state != HIT_NO_DAMAGE) {
            FxHitSpawn(1, unit->index, &at, hit->angle);
            if (!(unit->visible & UNIT_NO_SNAPSHOT)) {
                FxAfterimageSnapshot(unit, 0, 1.0f, 0.0f, 0.0f);
            }
        }
        if (hit->element >= 0) {
            SparkSpawn(hit->element + 2, &at, hit->angle);
        } else {
            SparkSpawn(1, &at, hit->angle);
        }
        if (hit->flags & HIT_COUNTER) {
            SePlay(0x19, &unit->position);
            BtlFadeStart(1, 0xC0FF0000, 0xFF0000, 0x10);
        }
    }
    if (hit->damage >= 0) {
        BtlHudDamageNumSpawn(hit->damage, &at, hit->flags);
        if (hit->damage == 0) {
            SePlay(0x16, &unit->position);
            return;
        }
    }
    SePlay(0x17, &unit->position);
}

/* Notes the damage an attacker's action does to a target, then makes it react. */
void BtlHitStoreActionDamage(Actor *attacker, Actor *target) {
    if (attacker->index < 4) {
        if (attacker->life < UNIT_ITEM) {
            if (attacker->life >= UNIT_CAST) {
            PartyMove *move = &gPartyMoves[attacker->command];
            f32 power = move->power;

            btlHitStoredDamage[target->index] = (s32)((f32)(move->growth * attacker->level) * 0.01f * power + power);
            }
        }
    } else {
        btlHitStoredDamage[target->index] = (ENEMY(attacker)->skills + attacker->skill)->base;
    }
    target->flags &= ~UNIT_GUARDING;
    BtlUnitHitReact(target, target->angle, 0.0f, UNIT_HIT);
}

/* Applies one hit of an action to its target. */
void BtlHitResolve(Actor *attacker, Actor *target, s32 facing) {
    Hit hit;
    UnitSheet *sheet = &target->sheet;
    s32 value;
    s32 changed;
    f32 chance;
    f32 r;
    s32 move;

    if (btlPhase != PHASE_FIGHT) {
        return;
    }
    hit.attacker = attacker;
    hit.target = target;
    hit.angle = facing;
    BtlHitCalc(&hit);
    if (sheet->hp <= 0 && !((hit.ailments & AIL_DOWN) && IS_AID)) {
        return;
    }
    if (hit.useEffect == USE_DELAYED) {
        BtlHitStoreActionDamage(attacker, target);
        return;
    }
    if (!IS_AID) {
        if (attacker == target) {
            return;
        }
        if (target->owner != 0 && (target->owner == attacker->index || target->owner == attacker->owner)) {
            return;
        }
        target->attacker = attacker->index;
        if (btlActingUnit == NO_UNIT) {
            if (target->life == UNIT_EVADE) {
                return;
            }
            if (target->life == UNIT_WAIT) {
                chance = (f32)(target->flags & UNIT_ON_THE_WAY ? sheet->evadeRateMoving : sheet->evadeRate) * 0.01f;
                if (chance > 0.0f) {
                    if (sheet->boosts[3] > 0) {
                        chance += (1.0f - chance) * ((f32)sheet->boosts[3] * 0.2f);
                    } else {
                        chance *= (f32)(sheet->boosts[3] + 5) * 0.2f;
                    }
                    if (RANDOM() < chance) {
                        target->queued = target->life;
                        target->nextStep = target->state;
                        BtlUnitSetState(target, UNIT_EVADE);
                        return;
                    }
                }
            }
        }
    }
    if (hit.ailments != 0) {
        hit.ailments &= 0xFF;
        if (IS_AID) {
            hit.ailments += AIL_CURES;
            if (hit.useEffect != USE_RESTORE && (hit.ailments & AIL_DOWN) && !(sheet->status & AIL_DOWN)) {
                hit.useEffect = 0;
                hit.boosts[3] = 0;
                hit.boosts[2] = 0;
                hit.boosts[1] = 0;
                hit.boosts[0] = 0;
            }
        }
        hit.ailments = UnitStatusApply(target, hit.ailments);
        if ((hit.ailments & AIL_CONFUSION) && !IS_AID) {
            hit.ipCancel = 0;
        }
    }
    if (!(sheet->status & AIL_DOWN)) {
        value = sheet->boosts[0];
        value += sheet->boosts[1];
        value += sheet->boosts[2];
        value += sheet->boosts[3];
        changed = 0;
        if (hit.useEffect == USE_LOWER_ONE) {
            r = RANDOM();
            if (r < 0.25f) {
                hit.boosts[0]--;
            } else if (r < 0.5f) {
                hit.boosts[1]--;
            } else if (r < 0.75f) {
                hit.boosts[2]--;
            } else {
                hit.boosts[3]--;
            }
        }
        BOOST(0, 1)
        BOOST(1, 2)
        BOOST(2, 4)
        BOOST(3, 8)
        if (hit.useEffect == USE_RESTORE) {
            UNLOWER(0, 1)
            UNLOWER(1, 2)
            UNLOWER(2, 4)
            UNLOWER(3, 8)
        }
        if (hit.useEffect == USE_CLEAR) {
            sheet->boosts[3] = 0;
            changed = 0xF;
            sheet->boosts[2] = 0;
            sheet->boosts[1] = 0;
            sheet->boosts[0] = 0;
        }
        if (changed > 0) {
            if (changed & 8) {
                sheet->paceScale = btlSpeedStageRates[sheet->boosts[3] + 5];
            }
            BtlHudStatChangeShow(target, changed);
            value -= sheet->boosts[0];
            value -= sheet->boosts[1];
            value -= sheet->boosts[2];
            value -= sheet->boosts[3];
            if (value < 0) {
                SePlay(0x1F, 0);
            } else {
                SePlay(0x20, 0);
            }
        }
        if ((hit.flags & HIT_KIND) < HIT_AID) {
            switch (hit.flags & HIT_KIND) {
            case HIT_HP:
                DamageGaugeAdd(-1, target);
                sheet->hp += hit.damage;
                RANGE(sheet->hp, sheet->maxHp)
                if (hit.damage >= 1000) {
                    FxHitSpawn(2, target->index, &UnitPartPosition(target->index, 1)->p, (facing - 0x8000) & 0xFFFF);
                } else {
                    FxHitSpawn(4, target->index, &UnitPartPosition(target->index, 1)->p, (facing - 0x8000) & 0xFFFF);
                }
                break;
            case HIT_MP:
                sheet->mp += hit.damage;
                RANGE(sheet->mp, sheet->maxMp)
                if (hit.damage >= 100) {
                    FxHitSpawn(5, target->index, &UnitPartPosition(target->index, 1)->p, (facing - 0x8000) & 0xFFFF);
                } else {
                    FxHitSpawn(6, target->index, &UnitPartPosition(target->index, 1)->p, (facing - 0x8000) & 0xFFFF);
                }
                break;
            case HIT_SP:
                sheet->sp += hit.damage;
                RANGE(sheet->sp, sheet->maxSp)
                if (hit.damage >= 100) {
                    FxHitSpawn(7, target->index, &UnitPartPosition(target->index, 1)->p, (facing - 0x8000) & 0xFFFF);
                } else {
                    FxHitSpawn(8, target->index, &UnitPartPosition(target->index, 1)->p, (facing - 0x8000) & 0xFFFF);
                }
                break;
            }
            BtlHudDamageNumSpawn(hit.damage, &UnitPartPosition(target->index, 1)->p, hit.flags & HIT_KIND);
            SePlay(0xA, &target->position);
            return;
        }
        if (hit.useEffect == USE_HASTEN) {
            target->charge -= (f32)hit.damage / 10000.0f;
            if (target->charge < 0.0f) {
                target->charge = 0.0f;
            }
        }
        if ((hit.flags & HIT_KIND) == HIT_AID || (hit.flags & HIT_KIND) == HIT_AILMENT || (hit.flags & HIT_KIND) == HIT_AID_ALL) {
            return;
        }
        if ((u32) (hit.useEffect - USE_DRAIN_MP) < 10) {
            hit.ipCancel = 0;
            hit.flags |= HIT_ABSORBS;
        } else if (hit.ipCancel > 0 && target->turnPhase == TURN_PREPARING) {
            if (sheet->locks & 0x10) {
                hit.ipCancel = 0;
                hit.flags |= HIT_CANCEL_FAILED;
            } else {
                hit.flags |= HIT_CANCEL;
            }
        } else {
            hit.ipCancel = 0;
        }
    }
    if (btlUnitDamageIgnore[target->index] >= hit.damage) {
        hit.damage = 0;
    }
    if (hit.damage <= 0 && (hit.flags & HIT_KIND) != 0xF && hit.state != UNIT_GUARDED) {
        hit.state = HIT_NO_DAMAGE;
    }
    if (target->options & OPTION_STEADY) {
        if (hit.state != UNIT_GUARDED) {
            hit.state = HIT_NO_DAMAGE;
        }
        hit.ipDamage = 0;
    }
    BtlHitShowEffect(&hit);
    if (!(hit.ailments & (AIL_SLEEP | AIL_PARALYSIS)) || IS_AID) {
        sheet->status &= ~AIL_SLEEP;
        if (hit.ipCancel > 0 && target->index >= 4) {
            target->skill = NO_SKILL;
        }
        BtlUnitHitReact(target, facing, hit.knockBack, hit.state);
    }
    if (target->index < 4) {
        if (btlUnitMpAbsorb[target->index] > 0.0f && (hit.flags & HIT_KIND) == HIT_MAGIC) {
            sheet->mp = (f32)sheet->mp + CEIL((f32)hit.damage * btlUnitMpAbsorb[target->index]);
            RANGE(sheet->mp, sheet->maxMp)
        }
        move = MEMBER(target)->character - 1;
        switch (target->life) {
        case UNIT_KNOCKED_DOWN:
            sheet->sp += btlChrParams[move].hitSp + btlUnitSpTakeBonus[target->index];
            RANGE(sheet->sp, sheet->maxSp)
            break;
        case UNIT_GUARDED:
            sheet->sp += btlChrParams[move].hitSpActing + btlUnitSpTakeBonus[target->index];
            RANGE(sheet->sp, sheet->maxSp)
            break;
        default:
            sheet->sp += btlChrParams[move].hitSpOther + btlUnitSpTakeBonus[target->index];
            RANGE(sheet->sp, sheet->maxSp)
            break;
        }
    }
    if (btlActingUnit == NO_UNIT && (hit.flags & HIT_KIND) == HIT_WEAPON) {
        if (btlUnitHpDrainRate[attacker->index] > 0.0f) {
            value = CEIL((f32)hit.damage * btlUnitHpDrainRate[attacker->index]);
            if (sheet->hp < value) {
                value = sheet->hp;
            }
            attacker->sheet.hp += value;
            RANGE(attacker->sheet.hp, attacker->sheet.maxHp)
            BtlHudDamageNumSpawn(value, &UnitPartPosition(attacker->index, 1)->p, 1);
            SePlay(0xA, &target->position);
        }
        if (btlUnitMpDrainRate[attacker->index] > 0.0f) {
            value = CEIL((f32)hit.damage * btlUnitMpDrainRate[attacker->index]);
            if (sheet->mp < value) {
                value = sheet->mp;
            }
            sheet->mp -= value;
            RANGE(sheet->mp, sheet->maxMp)
            attacker->sheet.mp += value;
            RANGE(attacker->sheet.mp, attacker->sheet.maxMp)
            BtlHudDamageNumSpawn(value, &UnitPartPosition(attacker->index, 1)->p, 2);
            SePlay(0xA, &target->position);
        }
        if (attacker->index >= 4 || MEMBER(attacker)->character != 3) {
            btlUnitPendingReflect[target->index] = (hit.damage & 0xFFFF) + (attacker->index << 16);
        }
    }
    if (hit.useEffect >= USE_DRAIN_HP) {
        if (hit.useEffect < USE_DRAIN_MP) {
            value = CEIL((f32)hit.damage * ((f32)(hit.useEffect - (USE_DRAIN_HP - 1)) * 0.1f));
            if (sheet->hp < value) {
                value = sheet->hp;
            }
            attacker->sheet.hp += value;
            RANGE(attacker->sheet.hp, attacker->sheet.maxHp)
            BtlHudDamageNumSpawn(value, &UnitPartPosition(attacker->index, 1)->p, 1);
            SePlay(0xA, &target->position);
        } else if (hit.useEffect < USE_DRAIN_MP + 10) {
            value = CEIL((f32)hit.damage * ((f32)(hit.useEffect - (USE_DRAIN_MP - 1)) * 0.1f));
            if (sheet->mp < value) {
                value = sheet->mp;
            }
            sheet->mp -= value;
            RANGE(sheet->mp, sheet->maxMp)
            attacker->sheet.mp += value;
            RANGE(attacker->sheet.mp, attacker->sheet.maxMp)
            BtlHudDamageNumSpawn(value, &UnitPartPosition(attacker->index, 1)->p, 2);
            SePlay(0xA, &target->position);
            return;
        }
    }
    BtlUnitApplyDamage(target, hit.damage, hit.ipDamage, hit.ipCancel);
    if (target->index < 4 && MEMBER(target)->character == 3) {
        switch (target->life) {
        case UNIT_HIT:
            btlChar3Gauge.level += RANDOM() * 3.0f + 2.0f;
            if (100.0f <= btlChar3Gauge.level) {
                btlChar3Gauge.chance = 0.33f;
            }
            break;
        case UNIT_KNOCKED_DOWN:
            btlChar3Gauge.level += RANDOM() * 4.0f + 3.0f;
            if (100.0f <= btlChar3Gauge.level) {
                btlChar3Gauge.chance = 0.5f;
            }
            break;
        case UNIT_GUARDED:
            btlChar3Gauge.level += RANDOM() * 4.0f + 3.0f;
            break;
        }
    }
}

/* Applies a move to every unit in the fight, each struck from its own side. */
void BtlUnitHitAreaTargets(Actor *move, void (*value)()) {
    Actor *unit = btlUnits;
    u32 bit;
    f32 x;
    f32 z;
    s32 target;

    if (btlActingUnit == NO_UNIT) {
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
        x = move->position.x;
        z = move->position.z;
        target = move->target;
        break;
    default:
        target = move->target;
        x = btlUnits[target].position.x;
        z = btlUnits[target].position.z;
        break;
    }
    for (bit = 1; bit < 0x1000; bit <<= 1, unit++) {
        if (btlUnitMask & bit) {
            if (unit->index == target) {
                if (x == 0.0f && z == 0.0f) {
                    BtlHitResolve(move, unit, (s32)(atan2f(-unit->position.x, -unit->position.z) * 65536.0 / 6.283184));
                } else {
                    BtlHitResolve(move, unit, move->angle + 0x8000);
                }
            } else {
                BtlHitResolve(move, unit, (s32)(atan2f(x - unit->position.x, z - unit->position.z) * 65536.0 / 6.283184));
            }
            if (value != 0 && !(unit->flags & UNIT_GUARDING)) {
                BtlUnitSetReactionHandler(unit, value);
            }
            target = move->target;
        }
    }
}

/* The unit runs a function of the action that hit it until that lets it go. */
void BtlUnitSetReactionHandler(Actor *unit, void (*reaction)()) {
    if (unit->sheet.hp > 0) {
        unit->speed = 0.5f;
        unit->reaction = reaction;
        BtlUnitSetState(unit, UNIT_REACTION);
    }
}

/* Makes a living unit react as to a blow of some strength from a direction,
 * without harm (REACT_...). */
void UnitHitReaction(Actor *unit, s32 angle, f32 power, s32 flags) {
    UnitSheet *sheet = &unit->sheet;
    Hit guarded;
    Hit hit;

    if (sheet->hp <= 0) {
        return;
    }
    if (unit->index == btlActingUnit) {
        return;
    }
    if (!(flags & REACT_ANY_WEIGHT)) {
        power *= sheet->pushScale;
    }
    if (unit->flags & UNIT_GUARDING) {
        if (flags & REACT_SHOW) {
            guarded.damage = HIT_SILENT;
            guarded.flags = HIT_GUARDED;
            guarded.target = unit;
            guarded.angle = angle;
            if (flags & 0xFF00) {
                guarded.element = ((flags & 0xFF00) >> 8) - 1;
            } else {
                guarded.element = -1;
            }
            guarded.state = UNIT_HIT;
            BtlHitShowEffect(&guarded);
        }
        BtlUnitHitReact(unit, angle, power, UNIT_GUARDED);
    } else {
        if (flags & REACT_SHOW) {
            hit.target = unit;
            hit.angle = angle;
            if (flags & REACT_GAUGE) {
                hit.damage = HIT_GAUGE_ONLY;
            } else {
                hit.damage = HIT_SILENT;
            }
            hit.flags = 0;
            if (flags & 0xFF00) {
                hit.element = ((flags & 0xFF00) >> 8) - 1;
            } else {
                hit.element = -1;
            }
            hit.state = UNIT_HIT;
            BtlHitShowEffect(&hit);
        } else if (flags & REACT_GAUGE) {
            DamageGaugeAdd(0, unit);
        }
        BtlUnitHitReact(unit, angle, power, UNIT_HIT);
    }
}

/* Takes a unit's health away, or gives it back for a negative amount (HP_...). */
void BtlUnitChangeHp(Actor *unit, s32 damage, s32 flags) {
    UnitSheet *sheet = &unit->sheet;
    NJS_VECTOR at;

    if (btlPhase != PHASE_FIGHT && damage >= 0) {
        return;
    }
    if (sheet->hp <= 0) {
        return;
    }
    at = UnitPartPosition(unit->index, 1)->p;
    if (damage >= 0) {
        if (!(flags & HP_NO_SPARK)) {
            SparkSpawn(1, &at, unit->angle);
            if (!(unit->visible & UNIT_NO_SNAPSHOT)) {
                FxAfterimageSnapshot(unit, 0, 1.0f, 0.0f, 0.0f);
            }
        }
        if (flags & HP_BURST) {
            FxStoredDamageMarkBurst(unit);
        }
        if (flags & HP_SHOW_NUMBER) {
            BtlHudDamageNumSpawn(damage, &at, HIT_WEAPON);
        }
        SePlay(0x17, &unit->position);
        if (!(sheet->status & (AIL_SLEEP | AIL_PARALYSIS))) {
            BtlUnitHitReact(unit, unit->angle, 0.0f, UNIT_HIT);
        }
    } else {
        sheet->hp -= damage;
        if (sheet->hp < 0) {
            sheet->hp = 0;
        } else if (sheet->hp > sheet->maxHp) {
            sheet->hp = sheet->maxHp;
        }
        if (flags & HP_SHOW_NUMBER) {
            BtlHudDamageNumSpawn(-damage, &at, HIT_HP);
        }
        SePlay(0xA, &unit->position);
        return;
    }
    BtlUnitApplyDamage(unit, damage, 0, 0);
}

void BtlUnitStateResume(Actor *p) {
    BtlHudComboPopupAdd(p->index);
    BtlUnitSetState(p, p->queued);
    p->state = p->nextStep;
    p->goal = p->position;
    p->step = 0;
    p->flags &= ~UNIT_ACTIVE;
}

/* Works out what one hit of an action does. */
void BtlHitCalc(Hit *hit) {
    UnitSheet *offence;
    UnitSheet *defence;
    f32 damage;
    f32 guard;
    f32 rate;
    s32 bonus;
    s32 bit;

    hit->state = UNIT_HIT;
    hit->element = -1;
    hit->exact = (btlFlags & BTL_FIXED_DAMAGE) != 0;
    offence = &hit->attacker->sheet;
    hit->ipCancel = 0;
    hit->ipDamage = 0;
    hit->boosts[3] = 0;
    hit->boosts[2] = 0;
    hit->boosts[1] = 0;
    hit->boosts[0] = 0;
    hit->ailments = 0;
    hit->useEffect = 0;
    damage = 0.0f;
    defence = &hit->target->sheet;
    hit->knockBack = 0.0f;
    hit->ailmentRate = 0.0f;
    if (hit->attacker->index < 4) {
        if ((u32)(hit->attacker->life - UNIT_COMBO) < 2) {
            ChrParam *move;

            hit->flags = HIT_WEAPON;
            guard = (f32)defence->defense * btlPowerStageRates[defence->boosts[1] + 5];
            if (offence->equip[0] > 0) {
                ItemEquipData *gear = ITEM_EQUIP(offence->equip[0]);

                if (gear->resistFire != 0) {
                    damage = gear->resistFire * defence->resist[ELEMENT_FIRE];
                    hit->element = ELEMENT_FIRE;
                } else if (gear->resistWind != 0) {
                    damage = gear->resistWind * defence->resist[ELEMENT_WIND];
                    hit->element = ELEMENT_WIND;
                } else if (gear->resistEarth != 0) {
                    damage = gear->resistEarth * defence->resist[ELEMENT_EARTH];
                    hit->element = ELEMENT_EARTH;
                } else if (gear->resistThunder != 0) {
                    damage = gear->resistThunder * defence->resist[ELEMENT_THUNDER];
                    hit->element = ELEMENT_THUNDER;
                } else if (gear->resistIce != 0) {
                    damage = gear->resistIce * defence->resist[ELEMENT_ICE];
                    hit->element = ELEMENT_ICE;
                }
                /* A member can be the target here too (of one who is confused): then
                 * this reads another field of its MemberData as a kind. It looks
                 * unintended, as for items and skills below. */
                if (gear->antiKind == ENEMY(hit->target)->template.kind) {
                    guard = 0.0f;
                    hit->flags |= HIT_WEAK;
                }
                hit->ailmentRate = gear->statusRate;
                hit->ailments = gear->status;
            }
            if (0.0f < damage && !(hit->flags & HIT_WEAK)) {
                hit->flags |= HIT_RESISTED;
                if (MEMBER(hit->attacker)->character == 3) {
                    f32 gain = RANDOM() * 5.0f + 5.0f;
                    btlChar3Gauge.level += gain;
                }
            } else if (damage < 0.0f) {
                hit->flags |= HIT_WEAK;
            }
            damage =
                ((f32)offence->level * 5.0f + (f32)offence->attack * btlPowerStageRates[offence->boosts[0] + 5] - guard) *
                ((100.0f - damage) * 0.01f);
            hit->boosts[0] = -btlUnitHitAttackDown[hit->attacker->index];
            hit->boosts[1] = -btlUnitHitDefenseDown[hit->attacker->index];
            move = &btlChrParams[MEMBER(hit->attacker)->character - 1];
            if (hit->attacker->life == UNIT_CRITICAL) {
                damage *= 1.5f;
                hit->ipDamage = move->criticalIpDamage + btlUnitHeavyHitBonus[hit->attacker->index];
                hit->ipCancel = move->criticalIpCancel + btlUnitHeavyHitBonus[hit->attacker->index];
                hit->knockBack = (f32)move->criticalKnockBack * defence->pushScale;
                hit->state = UNIT_KNOCKED_DOWN;
            } else {
                hit->ipDamage = move->ipDamage;
                if (offence->comboLeft == 0) {
                    hit->knockBack = (f32)move->comboKnockBack * defence->pushScale;
                } else {
                    hit->knockBack = (f32)move->knockBack * defence->pushScale;
                }
                if (hit->attacker->sheet.comboLeft > 0) {
                    hit->ailmentRate = 0.0f;
                    hit->boosts[1] = 0;
                    hit->boosts[0] = 0;
                }
            }
        } else if (hit->attacker->life == UNIT_ITEM) {
            ItemUseData *use = ITEM_USE(hit->attacker->command);
            f32 counted = 0.0f; /* of the defence: none against the kind it is made for */

            if (use->antiKind != ENEMY(hit->target)->template.kind) {
                counted = 1.0f;
            } else {
                hit->flags |= HIT_WEAK;
            }
            /* This drops the HIT_WEAK just set. It looks unintended: against the
             * kind it is made for, the item skips the defence but is not shown as
             * a hit on a weakness. Skills do the same below. */
            hit->flags = use->type;
            switch (use->type) {
            case HIT_WEAPON:
                damage = ((f32)use->power - (f32)defence->defense * btlPowerStageRates[defence->boosts[1] + 5] * counted) *
                         ((f32)(100 - use->attackPower * defence->resist[use->attackType]) * 0.01f);
                break;
            case HIT_MAGIC:
                damage = ((f32)use->power - (f32)defence->magicDefense * counted) *
                         ((f32)(100 - use->attackPower * defence->resist[use->attackType]) * 0.01f);
                break;
            default:
                hit->exact = 1;
                damage = use->power;
                break;
            }
            if (use->attackPower > 0) {
                WEAKNESS(use->attackType)
            }
            hit->boosts[0] = use->attack;
            hit->boosts[1] = use->defence;
            hit->boosts[2] = use->action;
            hit->boosts[3] = use->move;
            hit->ailmentRate = use->statusRate;
            hit->ailments = use->status;
            if (use->down != 0) {
                hit->state = UNIT_KNOCKED_DOWN;
            }
            hit->ipDamage = use->ipDamage;
            hit->ipCancel = use->ipCancel;
            hit->knockBack = (f32)use->knockBack * defence->pushScale;
            hit->useEffect = use->useEffect;
        } else {
            PartyMove *skill = &gPartyMoves[hit->attacker->command];
            f32 counted = 0.0f; /* of the defence: none against the kind it is made for */

            if (skill->antiKind != ENEMY(hit->target)->template.kind) {
                counted = 1.0f;
            } else {
                hit->flags |= HIT_WEAK;
            }
            hit->flags = skill->kind;
            if (hit->attacker->command < MOVE_SPELLS && (hit->target->options & OPTION_NO_MAGIC)) {
                goto done;
            }
            bonus = 0;
            if (hit->attacker->command < MOVE_SPELLS) {
                if (hit->attacker->command < 5) {
                    rate = (f32)(skill->rate + skill->growth * hit->attacker->sheet.elementLevels[0]) * 0.01f;
                } else if (hit->attacker->command < 10) {
                    rate = (f32)(skill->rate + skill->growth * hit->attacker->sheet.elementLevels[1]) * 0.01f;
                } else if (hit->attacker->command < 16) {
                    rate = (f32)(skill->rate + skill->growth * hit->attacker->sheet.elementLevels[5]) * 0.01f;
                } else if (hit->attacker->command < 21) {
                    rate = (f32)(skill->rate + skill->growth * hit->attacker->sheet.elementLevels[2]) * 0.01f;
                } else if (hit->attacker->command < 25) {
                    rate = (f32)(skill->rate + skill->growth * hit->attacker->sheet.elementLevels[6]) * 0.01f;
                } else if (hit->attacker->command < 30) {
                    rate = (f32)(skill->rate + skill->growth * hit->attacker->sheet.elementLevels[3]) * 0.01f;
                } else if (hit->attacker->command < 36) {
                    rate = (f32)(skill->rate + skill->growth * hit->attacker->sheet.elementLevels[7]) * 0.01f;
                } else {
                    rate = (f32)(skill->rate + skill->growth * hit->attacker->sheet.elementLevels[4]) * 0.01f;
                }
            } else {
                rate = (f32)(skill->rate + skill->growth * hit->attacker->level) * 0.01f;
                bonus = btlUnitSpecialPowerBonus[hit->attacker->index];
            }
            switch (skill->kind) {
            case HIT_HP:
            case HIT_MP:
            case HIT_SP:
                damage = (f32)(offence->magicDefense + skill->power) * rate;
                break;
            case HIT_WEAPON:
                damage = ((f32)offence->level * 5.0f +
                             (f32)(offence->attack + skill->power + bonus) * btlPowerStageRates[offence->boosts[0] + 5] -
                             (f32)defence->defense * btlPowerStageRates[defence->boosts[1] + 5] * counted) *
                         rate * ((f32)(100 - skill->attackPower * defence->resist[skill->attackType]) * 0.01f);
                break;
            case HIT_MAGIC:
                damage = ((f32)offence->level * 5.0f + (f32)(offence->magic + skill->power + bonus) -
                             (f32)defence->magicDefense * counted) *
                         rate * ((f32)(100 - skill->attackPower * defence->resist[skill->attackType]) * 0.01f);
                break;
            default:
                hit->exact = 1;
                damage = skill->power;
                break;
            }
            if (skill->attackPower > 0) {
                WEAKNESS(skill->attackType)
            }
            hit->boosts[0] = skill->boosts[0];
            hit->boosts[1] = skill->boosts[1];
            hit->boosts[2] = skill->boosts[2];
            hit->boosts[3] = skill->boosts[3];
            hit->ailmentRate = skill->ailmentRate;
            hit->ailments = skill->ailments;
            if (skill->down != 0) {
                hit->state = UNIT_KNOCKED_DOWN;
            }
            hit->ipDamage = skill->ipDamage;
            hit->ipCancel = skill->ipCancel;
            if (hit->attacker->command < MOVE_SPELLS && skill->area == 4) {
                hit->ipCancel += btlUnitSchool4StunBonus[hit->attacker->index];
            }
            hit->knockBack = (f32)skill->knockBack * defence->pushScale;
            hit->useEffect = skill->useEffect;
        }
    } else {
        EnemySkill *attack = &ENEMY(hit->attacker)->skills[hit->attacker->skill];

        hit->flags = attack->kind;
        if (attack->cost > 0 && (hit->target->options & OPTION_NO_MAGIC)) {
            goto done;
        }
        switch (attack->kind) {
        case HIT_HP:
        case HIT_MP:
        case HIT_SP:
            damage = attack->base;
            break;
        case HIT_WEAPON:
            damage = ((f32)attack->power + (f32)attack->base * btlPowerStageRates[offence->boosts[0] + 5] -
                         (f32)defence->defense * btlPowerStageRates[defence->boosts[1] + 5]) *
                     ((f32)(100 - attack->attackPower * hit->target->sheet.resist[attack->attackType]) * 0.01f) *
                     ((f32)attack->rate * 0.01f);
            break;
        case HIT_MAGIC:
            damage = ((f32)attack->power + (f32)attack->base - (f32)defence->magicDefense) *
                     ((f32)(100 - attack->attackPower * hit->target->sheet.resist[attack->attackType]) * 0.01f) *
                     ((f32)attack->rate * 0.01f);
            break;
        default:
            hit->exact = 1;
            damage = attack->base;
            break;
        }
        if (attack->attackPower > 0) {
            hit->element = attack->attackType;
            if (defence->resist[attack->attackType] > 0) {
                hit->flags |= HIT_RESISTED;
            } else if (defence->resist[attack->attackType] < 0) {
                hit->flags |= HIT_WEAK;
            }
        }
        hit->boosts[0] = attack->boosts[0];
        hit->boosts[1] = attack->boosts[1];
        hit->boosts[2] = attack->boosts[2];
        hit->boosts[3] = attack->boosts[3];
        hit->ailmentRate = attack->ailmentRate;
        hit->ailments = attack->ailments;
        if (attack->down != 0) {
            hit->state = UNIT_KNOCKED_DOWN;
        }
        hit->ipDamage = attack->ipDamage;
        hit->ipCancel = attack->ipCancel;
        hit->knockBack = (f32)attack->knockBack * defence->pushScale;
        hit->useEffect = attack->useEffect;
    }
done:
    if (!hit->exact) {
        if (btlActingUnit == NO_UNIT) {
            damage *= RANDOM() * 0.2f + 0.9f;
        } else {
            damage *= RANDOM() * 0.1f + 0.95f;
        }
    }
    if (hit->flags >= HIT_WEAPON && hit->flags != HIT_AID_ALL) {
        if (hit->target->flags & UNIT_GUARDING) {
            damage *= (1.0f / 3);
            hit->state = UNIT_GUARDED;
            hit->flags |= HIT_GUARDED;
            hit->ipDamage = 0;
            hit->knockBack *= (1.0f / 3);
            hit->ailmentRate *= (1.0f / 3);
            hit->ipCancel = 0;
        } else if (hit->target->flags & UNIT_OPEN) {
            hit->flags |= HIT_COUNTER;
            damage *= 1.3f;
        }
        if (hit->attacker->index < 4 && hit->target->index < 4) {
            damage *= (1.0f / 3);
        }
    }
    if (hit->ailmentRate <= 0.0f) {
        hit->ailments = 0;
    } else {
        hit->ailmentRate *= 0.01f;
        for (bit = 1; bit < 0x100; bit <<= 1) {
            if (hit->ailments & bit) {
                if (hit->ailmentRate < RANDOM()) {
                    hit->ailments &= ~bit;
                }
            }
        }
    }
    if (damage < 0.0f) {
        hit->damage = 0;
    } else {
        hit->damage = damage;
    }
}
