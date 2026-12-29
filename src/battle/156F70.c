#include "common.h"
#include "btl_actor.h"
#include "slots.h"

#undef ANGLE
#define ANGLE(x, z) ((s32)((double)((f32 (*)(f32, f32)) * (s32 *)atan2fSlot)(x, z) * 65536.0 / 6.283184))

extern Actor btlUnits[];
extern f32 btlAverageSpeed;
extern s32 btlPartyLeft;
extern s32 btlActingUnit;
extern s32 AiPickTarget(Actor *, s32, s32);
extern void BtlMotionSetTime(Actor *, f32);
extern f32 BtlMotionKeyTime(Actor *, s32, s32);
extern s32 BtlUnitMoveToward(Actor *, ActorVec *, s32, f32, f32);
extern void BtlUnitMoveDir(Actor *, s32, s32, f32);
extern s32 BtlUnitTurnToTarget(Actor *);
extern void AiEnemyChooseCommand(Actor *, s32);
extern void BtlUnitSetState(Actor *, s32);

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
