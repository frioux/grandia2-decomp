/* The states of an enemy's turn: approaching, attacking, being hit and dying. */
#include "common.h"
#include "btl_actor.h"
#include "slots.h"
#include "btl_result.h"

#undef ANGLE
#define ANGLE(x, z) ((s32)((double)((f32 (*)(f32, f32)) * (s32 *)atan2fSlot)(x, z) * 65536.0 / 6.283184))
#define SLOT(type, address) ((type)*(s32 *)(address))
#define Random() ((f32)SLOT(s32 (*)(void), 0x101970)() * 0.000030517578125f * 0.5f + 0.5f)
#define SIN(a) (((f32 (*)(s32)) * (s32 *)njSinSlot)(a))
#define COS(a) (((f32 (*)(s32)) * (s32 *)njCosSlot)(a))
#define TURN(x, z) ((s32)((double)((f32 (*)(f32, f32)) * (s32 *)atan2fSlot)(x, z) * 65536.0 / 6.283184))
#define FACE(actor, other)                                                                                             \
    TURN(btlUnits[other].position.x - (actor)->position.x, btlUnits[other].position.z - (actor)->position.z)

typedef struct {
    s32 unk0;
    u32 frames;
} LocalMotion;

typedef struct {
    u8 unk0[0xAC];
    s32 experience;
    s32 coins;
    s32 gold;
    s32 bonus;
} ActorData;

extern Actor btlUnits[];
extern f32 btlAverageSpeed;
extern s32 btlPartyLeft;
extern s32 btlActingUnit;
extern s32 AiPickTarget(Actor *, s32, s32);
extern void BtlMotionSetTime(Actor *, f32);
extern f32 BtlMotionKeyTime(Actor *, s32, s32);
extern s32 BtlUnitMoveToward(Actor *, ActorVec *, s32, f32, f32);
extern s32 BtlUnitMoveDir(Actor *, s32, s32, f32);
extern s32 BtlUnitTurnToTarget(Actor *);
extern void AiEnemyChooseCommand(Actor *, s32);
extern void BtlUnitSetState(Actor *, s32);
extern s32 btlHitStoredDamage;
extern void BtlUnitChangeHp(Actor *, s32, s32);
extern void BtlUnitStateResume(Actor *);
extern void BtlHudComboPopupAdd(s32);
extern s32 btlUnitPendingReflect[];
extern void ShakeOffset(Actor *, f32, f32, f32);
extern f32 btlUnitCounterChance[];
extern s32 BtlMotionEventFind(Actor *, s32, s32 *);
extern s32 btlCameraShot;
extern s32 btlEnemiesLeft;
extern s32 SePlay(s32, ActorVec *);
extern void BtlSchedActStart(Actor *);
extern void CameraStart(s32, s32, Actor *, s32);
extern void SoundSetVolume(s32, s32, s32);
extern void IpGaugeSetShown(s32);
extern void BtlSchedActFinish(s32);
extern void BtlEnemyDrop(u16, f32 *);
extern f32 btlUnitBlend[];
extern s32 gSpecialBattle;
extern void BtlHudLabelMarkShow(Actor *);
extern void FxAfterimageSnapshot(Actor *, s32, f32, f32, f32);
extern void PtclBtlDustSpawn(s32, s32, f32, f32);
extern void BtlFindOpenSpots(ActorVec *, s32);

void BtlEnemyStateNone(void) {
}

/* An enemy between turns: back to its place, wait, choose a target. */
void BtlEnemyStateWait(Actor *actor) {
    EnemyData *data = actor->data;
    Actor *target = &btlUnits[actor->target];

    switch (actor->state) {
    case 0:
        switch (actor->step) {
        case 0:
            actor->rate = actor->sheet.agility / btlAverageSpeed / (btlPartyLeft * 60.0f + 240.0f);
            if (actor->target >= 4 || target->life < 0x40) {
                actor->target = AiPickTarget(actor, 0, 0x1004);
                target = &btlUnits[actor->target];
            }
            if (SQRT((actor->position.x - actor->goal.x) * (actor->position.x - actor->goal.x) +
                     (actor->position.z - actor->goal.z) * (actor->position.z - actor->goal.z)) < 10.0f) {
                actor->skill = 5;
                actor->state++;
                actor->step = 0;
                return;
            }
            SET_MOTION_SHAPE(actor, data->motions[1], data->shapes[1], data->events[1], 0.0f);
            actor->step++;
        case 1:
            actor->timer--;
            if (!(actor->charge <= 0.0f || actor->timer <= 0)) {
                if (!BtlUnitMoveToward(actor, &actor->goal, 3,
                        actor->sheet.moveSpeed * 9.6f * (btlActingUnit == 0xC ? actor->sheet.paceScale : 0.01f), 10.0f)) {
                    return;
                }
            }
            actor->skill = 5;
            actor->angle = ANGLE(target->position.x - actor->position.x, target->position.z - actor->position.z);
            actor->state++;
            actor->step = 0;
            break;
        }
    case 1:
        switch (actor->step) {
        case 0:
            SET_MOTION_SHAPE(actor, data->motions[0], data->shapes[0], data->events[0], 0.0f);
            BtlMotionSetTime(actor, floorf(((f32)actor->motion->frames - 2.0f) * (syRand() / 32768.0f)));
            actor->rate = actor->sheet.agility / btlAverageSpeed / (btlPartyLeft * 60.0f + 240.0f);
            actor->time = 0;
            actor->step++;
        case 1:
            if (actor->time < 0x20) {
                BtlUnitMoveDir(actor, 0, 3, 0.0f);
            }
            if (actor->options & 8) {
                BtlUnitTurnToTarget(actor);
            } else {
                s32 angle = actor->angle;

                BtlUnitTurnToTarget(actor);
                if (actor->angle != angle) {
                    if (actor->motion != data->motions[1]) {
                        SET_MOTION_SHAPE(actor, data->motions[1], data->shapes[1], data->events[1], 0.0f);
                    }
                } else if (actor->motion != data->motions[0]) {
                    SET_MOTION_SHAPE(actor, data->motions[0], data->shapes[0], data->events[0], 0.0f);
                }
            }
            if (actor->charge <= 0.5f) {
                if (actor->skill >= 5) {
                    AiEnemyChooseCommand(actor, 0);
                }
                if (actor->charge <= 0.0f) {
                    EnemySkill *skill;

                    actor->goal = actor->position;
                    actor->timer = actor->sheet.patience;
                    actor->flags &= 0xFFFFFFEF;
                    actor->turnPhase = 2;
                    actor->charge = 1.0f;
                    actor->rate = 0.0f;
                    skill = &data->skills[actor->skill];
                    if ((skill->cost > 0 && (skill->cost > actor->sheet.mp || (actor->sheet.status & 0x20))) ||
                        (skill->cost2 > 0 && (skill->cost2 > actor->sheet.sp || (actor->sheet.status & 0x40)))) {
                        actor->skill = 0;
                        skill = &data->skills[actor->skill];
                        do {
                            actor->target = AiPickTarget(actor, 2, 1);
                        } while (actor->target == actor->index);
                    }
                    if (!(actor->sheet.status & 8)) {
                        switch ((s8)(skill->area - 1)) {
                        case 7:
                        case 9:
                        case 11:
                            actor->target = actor->index;
                            break;
                        case 0:
                        case 1:
                        case 2:
                        case 10:
                            if (actor->target < 4) {
                                actor->target = AiPickTarget(actor, 1, skill->targets);
                            }
                            break;
                        case 3:
                        case 4:
                        case 5:
                        case 6:
                        case 8:
                        default:
                            if (actor->target >= 4) {
                                actor->target = AiPickTarget(actor, 0, skill->targets);
                            }
                            break;
                        }
                    }
                    BtlUnitSetState(actor, 0xA4);
                }
            }
            break;
        }
        break;
    }
}

void BtlEnemyStateHitRecover(Actor *actor) {
    if (actor->state == 0) {
        switch (actor->step) {
        case 0:
            actor->speed = 0.5f;
            if (actor->sheet.status & 6) {
                if (btlActingUnit < 0xC) {
                    actor->flags |= 8;
                }
                BtlUnitSetState(actor, 0x42);
                return;
            }
            actor->step = 1;
            actor->flags &= ~8;
        case 1:
            if (actor->frame == actor->last) {
                if ((&btlHitStoredDamage)[actor->index] > 0) {
                    BtlUnitChangeHp(actor, (s32)((f32)syRand() * 0.000030517578f * 5.0f + 5.5f), 7);
                    BtlHudComboPopupAdd(actor->index);
                    return;
                }
                BtlUnitStateResume(actor);
            }
            break;
        }
    }
}

/* An enemy hit without falling: shake, then hold the last frame. */
void BtlEnemyStateHitBlocked(Actor *actor) {
    EnemyData *data = actor->data;

    switch (actor->state) {
    case 0:
        switch (actor->step) {
        case 0:
            btlUnitPendingReflect[actor->index] = 0;
            actor->time = 1;
            SET_MOTION_SHAPE(actor, data->motions[0], data->shapes[0], data->events[0], 0.0f);
            actor->last = actor->end;
            actor->events = actor->nextEvents = NULL;
            actor->step++;
        case 1:
            ShakeOffset(actor, njSin(actor->angle) * 5.0f, 0.0f, njCos(actor->angle) * 5.0f);
            if (actor->time >= 8) {
                actor->step++;
                actor->shake.x = actor->shake.y = actor->shake.z = 0.0f;
                actor->time = -1;
            }
            break;
        case 2:
            if (actor->frame == actor->last || actor->time >= 50) {
                actor->frame = actor->last;
                actor->speed = 0.0f;
                BtlUnitSetState(actor, 0x40);
            }
            break;
        }
        break;
    }
}

/* An enemy knocked down: fall, lie, and get up unless out of it. */
void BtlEnemyStateHit(Actor *actor) {
    EnemyData *data = actor->data;

    switch (actor->state) {
    case 0:
        switch (actor->step) {
        case 0:
            if (btlUnitPendingReflect[actor->index] > 0) {
                if (btlUnitCounterChance[actor->index] > 0.0f) {
                    if (btlUnitCounterChance[actor->index] >= syRand() / 32768.0f && btlActingUnit == 0xC) {
                        BtlUnitChangeHp(
                            &btlUnits[btlUnitPendingReflect[actor->index] >> 16], (btlUnitPendingReflect[actor->index] & 0xFFFF) * 0.1f, 1);
                    }
                }
                btlUnitPendingReflect[actor->index] = 0;
            }
            actor->time = 1;
            SET_MOTION_SHAPE(actor, data->motions[4], data->shapes[4], data->events[4], 0.0f);
            actor->last = actor->end;
            actor->nextEvents = NULL;
            actor->step++;
        case 1:
            ShakeOffset(actor, njSin(actor->angle) * 5.0f, 0.0f, njCos(actor->angle) * 5.0f);
            if (actor->time >= 8) {
                actor->step++;
                actor->shake.x = actor->shake.y = actor->shake.z = 0.0f;
                actor->time = -1;
            }
            break;
        case 2:
        case 3:
            if (actor->push > 0.0f) {
                BtlUnitMoveDir(actor, actor->angle + 0x8000, 3, actor->push);
                actor->push -= 1.0f;
            }
            if (actor->step == 2) {
                if (BtlMotionEventFind(actor, 2, 0)) {
                    actor->speed = 0.0f;
                    actor->time = 0;
                    actor->step++;
                }
            } else if (actor->time + actor->end * 2.0f >= 68.0f) {
                if (actor->sheet.status & 6) {
                    actor->state++;
                    actor->step = 0;
                } else {
                    BtlUnitSetState(actor, 0x40);
                }
            }
            break;
        }
        break;
    case 1:
        switch (actor->step) {
        case 0:
            actor->vars[0] = 0.0f;
            actor->step++;
        case 1:
            if (actor->push > 0.0f) {
                BtlUnitMoveDir(actor, actor->angle + 0x8000, 3, actor->push);
                actor->push -= 1.0f;
            }
            if (btlActingUnit == 0xC) {
                if (actor->vars[0] >= 0.0f) {
                    if (actor->vars[0] >= 68.0f) {
                        BtlHudComboPopupAdd(actor->index);
                        actor->vars[0] = -1.0f;
                    }
                    actor->vars[0] += 1.0f;
                }
                actor->sheet.ailmentTimer--;
                if (actor->sheet.ailmentTimer <= 0) {
                    actor->sheet.status &= ~6;
                }
            }
            if (!(actor->sheet.status & 6)) {
                BtlUnitSetState(actor, 0x40);
            }
            break;
        }
        break;
    }
}

void BtlEnemyStateDie(Actor *actor) {
    ActorData *data = ((ActorData *)actor->data);

    if (actor->state == 0) {
        switch (actor->step) {
        case 0:
            SePlay(0x15, &actor->position);
            BtlSchedActStart(actor);
            if (btlActingUnit == actor->index) {
                if ((btlCameraShot & 0xFFF) == 1) {
                    CameraStart(2, 0x40, actor, 0);
                }
                if (btlEnemiesLeft <= 0) {
                    SoundSetVolume(0x7E, 0x80, 0xF0);
                    IpGaugeSetShown(0);
                }
            }
            actor->time = 0;
            actor->step++;
        case 1:
            if (actor->time >= 0x21) {
                BtlSchedActFinish(actor->index);
                actor->time = 0;
                actor->step++;
            }
            break;
        case 2: {
            f32 x = SLOT(f32 (*)(s32), 0x100A44)(actor->angle) * 5.0f;

            ShakeOffset(actor, x, 0.0f, SLOT(f32 (*)(s32), 0x100598)(actor->angle) * 5.0f);
            if (actor->time >= 8) {
                actor->shake.z = 0.0f;
                actor->shake.y = 0.0f;
                actor->step++;
                actor->shake.x = 0.0f;
                actor->time = -1;
            }
            break;
        }
        case 3:
            if (actor->push > 0.0f) {
                BtlUnitMoveDir(actor, actor->angle + 0x8000, 3, actor->push);
                actor->push -= 1.0f;
            }
            actor->angle += 0x1C00;
            actor->scale[0] = Random() * SLOT(f32 (*)(s32), 0x100598)(actor->time << 9);
            actor->scale[1] = Random() * SLOT(f32 (*)(s32), 0x100598)(actor->time << 9);
            actor->scale[2] = Random() * SLOT(f32 (*)(s32), 0x100598)(actor->time << 9);
            if (actor->time >= 0x20) {
                if (btlEnemiesLeft > 0 && btlActingUnit == 0xC) {
                    CameraStart(1, 0x80, 0, 0);
                }
                BtlUnitSetState(actor, 1);
                BtlEnemyDrop(actor->sheet.unk12C, &actor->position.x);
                {
                    s32 voice = (u16)actor->sheet.unk12C;

                    if (voice < 3) {
                        btlReward.money += data->bonus;
                    }
                }
                actor->sheet.unk12C = 3;
                btlReward.experience += data->experience;
                btlReward.skill += data->coins;
                btlReward.magic += data->gold;
            }
            break;
        }
    }
    if (BtlMotionEventFind(actor, 2, 0) != 0) {
        actor->speed = 0.0f;
    }
}

/* An enemy dodging: a side step, or with option 0x100 a warp away. */
void BtlEnemyStateEvade(Actor *actor) {
    EnemyData *data = actor->data;
    f32 z;
    f32 left;
    f32 right;
    ActorVec point;

    switch (actor->state) {
    case 0:
        switch (actor->step) {
        case 0:
            actor->angle = FACE(actor, actor->attacker);
            left = SIN(actor->angle + 0x4000) * 100.0f + actor->position.x;
            left *= left;
            z = COS(actor->angle + 0x4000) * 100.0f + actor->position.z;
            left += z * z;
            right = SIN(actor->angle - 0x4000) * 100.0f + actor->position.x;
            right *= right;
            z = COS(actor->angle - 0x4000) * 100.0f + actor->position.z;
            right += z * z;
            if (left < right) {
                actor->vars[3] = 20.0f;
            } else {
                actor->vars[3] = -20.0f;
            }
            BtlHudLabelMarkShow(actor);
            SET_MOTION_SHAPE(actor, data->motions[0], data->shapes[0], data->events[0], 0.0f);
            *(ActorVec *)actor->vars = actor->position;
            actor->time = 0;
            if (actor->options & 0x100) {
                FxAfterimageSnapshot(actor, 0, 1.0f, 1.0f, 1.0f);
                SePlay(0x1B, &actor->position);
                actor->fade = 0.0f;
                actor->state++;
                actor->step = 0;
                return;
            }
            SePlay(0x1A, &actor->position);
            actor->step++;
        case 1:
            if (actor->time < 6 && !(actor->time & 1)) {
                PtclBtlDustSpawn(2, 0, actor->position.x, actor->position.z);
            }
            actor->angle = FACE(actor, actor->attacker);
            BtlUnitMoveDir(actor, actor->angle + 0x4000, 3, actor->vars[3] * (1.0f - SIN(actor->time * 0x400)));
            if (actor->time < 4) {
                btlUnitBlend[actor->index] = (4 - actor->time) * 0.25f;
                if (actor->time == 1) {
                    point = actor->position;
                    actor->position = *(ActorVec *)actor->vars;
                    FxAfterimageSnapshot(actor, 0, 0.0f, 0.2f, 0.5f);
                    actor->position = point;
                }
            } else if (actor->time >= 15) {
                actor->time = 0;
                actor->step++;
            }
            break;
        case 2:
            if (actor->time >= 16) {
                BtlUnitStateResume(actor);
            }
            break;
        }
        break;
    case 1:
        switch (actor->step) {
        case 0:
            if (actor->time >= 15) {
                actor->step++;
            }
            break;
        case 1:
            if (gSpecialBattle <= 100) {
                BtlFindOpenSpots(&point, 1);
                actor->goal.x = point.x;
                actor->goal.z = point.y;
            }
            actor->position.x = actor->goal.x;
            actor->position.z = actor->goal.z;
            actor->angle = FACE(actor, actor->attacker);
            actor->time = 0;
            actor->step++;
        case 2:
            if (actor->time >= 2) {
                FxAfterimageSnapshot(actor, 0, 1.0f, 1.0f, 1.0f);
                actor->time = 0;
                actor->step++;
            }
            break;
        case 3:
            BtlUnitMoveDir(actor, 0, 3, 0.0f);
            actor->angle = FACE(actor, actor->attacker);
            actor->fade += 0.0625f;
            if (actor->fade > 1.0f) {
                actor->fade = 1.0f;
                BtlUnitStateResume(actor);
            }
            break;
        }
        break;
    }
}
