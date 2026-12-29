#include "common.h"
#include "btl_actor.h"
#include "slots.h"

#undef ANGLE
#define ANGLE(x, z) ((s32)((double)((f32 (*)(f32, f32)) * (s32 *)atan2fSlot)(x, z) * 65536.0 / 6.283184))

extern Actor btlUnits[];
extern f32 btlAverageSpeed;
extern s32 D_00164AC8;
extern s32 btlActingUnit;
extern s32 func_00159610(Actor *, s32, s32);
extern void func_0010C908(Actor *, f32);
extern f32 func_0010C130(Actor *, s32, s32);
extern s32 BtlUnitMoveToward(Actor *, ActorVec *, s32, f32, f32);
extern void func_0012A5B0(Actor *, s32, s32, f32);
extern s32 func_0010C1B0(Actor *);
extern void func_00156CA8(Actor *, s32);
extern void func_0011A2C8(Actor *, s32);

/* A party member between turns: back to its place, wait, choose a target. */
void func_00156F70(Actor *actor) {
    MemberData *data = actor->data;
    Actor *target = &btlUnits[actor->target];

    switch (actor->state) {
    case 0:
        switch (actor->step) {
        case 0:
            actor->rate = actor->agility / btlAverageSpeed / (D_00164AC8 * 60.0f + 240.0f);
            if (actor->target >= 4 || target->life < 0x40) {
                actor->target = func_00159610(actor, 0, 0x1004);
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
                        actor->moveSpeed * 9.6f * (btlActingUnit == 0xC ? actor->paceScale : 0.01f), 10.0f)) {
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
            func_0010C908(actor, floorf(((f32)actor->motion->frames - 2.0f) * (syRand() / 32768.0f)));
            actor->rate = actor->agility / btlAverageSpeed / (D_00164AC8 * 60.0f + 240.0f);
            actor->time = 0;
            actor->step++;
        case 1:
            if (actor->time < 0x20) {
                func_0012A5B0(actor, 0, 3, 0.0f);
            }
            if (actor->options & 8) {
                func_0010C1B0(actor);
            } else {
                s32 angle = actor->angle;

                func_0010C1B0(actor);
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
                    func_00156CA8(actor, 0);
                }
                if (actor->charge <= 0.0f) {
                    Skill *skill;

                    actor->goal = actor->position;
                    actor->timer = actor->patience;
                    actor->flags &= 0xFFFFFFEF;
                    actor->unkC0 = 2;
                    actor->charge = 1.0f;
                    actor->rate = 0.0f;
                    skill = &data->skills[actor->skill];
                    if ((skill->cost > 0 && (skill->cost > actor->points || (actor->status & 0x20))) ||
                        (skill->cost2 > 0 && (skill->cost2 > actor->points2 || (actor->status & 0x40)))) {
                        actor->skill = 0;
                        skill = &data->skills[actor->skill];
                        do {
                            actor->target = func_00159610(actor, 2, 1);
                        } while (actor->target == actor->index);
                    }
                    if (!(actor->status & 8)) {
                        switch ((s8)(skill->kind - 1)) {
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
                                actor->target = func_00159610(actor, 1, skill->targets);
                            }
                            break;
                        case 3:
                        case 4:
                        case 5:
                        case 6:
                        case 8:
                        default:
                            if (actor->target >= 4) {
                                actor->target = func_00159610(actor, 0, skill->targets);
                            }
                            break;
                        }
                    }
                    func_0011A2C8(actor, 0xA4);
                }
            }
            break;
        }
        break;
    }
}
