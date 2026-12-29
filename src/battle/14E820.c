#include "common.h"
#include "btl_actor.h"
#include "btl_motion.h"
#include "slots.h"

void BtlChrStateNone(void) {
}

typedef struct {
    f32 x;
    f32 y;
    f32 z;
} Vec3;

typedef struct {
    s32 character;
    u8 unk4[0x34];
    Motion *motion;
    Motion *approach;
    u8 unk40[0x30];
    void *motionEvents;
    void *approachEvents;
} ActorData;

typedef struct {
    f32 wait;
    f32 chance;
    s32 cooldown;
} Surprise;

extern Actor btlUnits[];
extern s32 btlEnemiesLeft;
extern s32 btlPartyLeft;
extern s32 btlRageDisabled;
extern s32 btlActingUnit;
extern Surprise btlChar3Gauge;
extern f32 btlAverageSpeed;

extern void BtlUnitSetState(Actor *actor, s32 command);
extern void BtlSchedActStart(Actor *actor);
extern s32 AiPickTarget(Actor *actor, s32 kind, s32 flags);
extern s32 BtlUnitMoveToward(Actor *actor, Vec3 *goal, s32 flags, f32 step, f32 near);
extern void BtlUnitMoveDir(Actor *actor, s32 model, s32 flags, f32 timer);
extern void BtlUnitTurnToTarget(Actor *actor);
extern void AiPartyChooseCommand(Actor *actor);

/* Closes on the target, then readies the blow. */
void ActionApproach(Actor *actor) {
    Actor *target = &btlUnits[actor->target];
    ActorData *data = ((ActorData *)actor->data);
    f32 dx;
    f32 dz;

    if (btlEnemiesLeft <= 0) {
        actor->goal = actor->position;
        BtlUnitSetState(actor, 0x83);
        return;
    }
    if (btlRageDisabled == 0 && data->character == 3 && btlChar3Gauge.chance > 0.0f) {
        if (btlChar3Gauge.cooldown <= 0 && syRand() * (1.0f / 32768.0f) <= btlChar3Gauge.chance) {
            BtlSchedActStart(actor);
            actor->halted = 0;
            btlChar3Gauge.cooldown = 0x4B0;
            actor->charge = 0.0f;
            actor->unkD0 = 0.0f;
            actor->points2 = actor->maxPoints2;
            BtlUnitSetState(actor, 0xA6);
            return;
        }
        btlChar3Gauge.chance = 0.0f;
    }
    switch (actor->state) {
    case 0:
        switch (actor->step) {
        case 0:
            actor->rate = ((f32)actor->agility / btlAverageSpeed) / ((f32)btlPartyLeft * 60.0f + 240.0f);
            if (actor->target < 4 || target->life < 0x40) {
                actor->target = AiPickTarget(actor, 0, 0x1004);
                target = &btlUnits[actor->target];
            }
            dx = actor->position.x - actor->goal.x;
            dz = actor->position.z - actor->goal.z;
            if (njSqrt(dx * dx + dz * dz) < 10.0f) {
                actor->step = 0;
                actor->state++;
                return;
            }
            SET_MOTION(actor, data->approach, data->approachEvents, 0.0f);
            actor->step++;
        case 1:
            actor->timer--;
            if (!(actor->charge <= 0.0f) && actor->timer > 0) {
                if (!BtlUnitMoveToward(actor, &actor->goal, 3, actor->moveSpeed * 9.6f * (btlActingUnit == 0xC ? actor->paceScale : 0.01f), 10.0f)) {
                    return;
                }
            }
            if (actor->target != actor->index) {
                actor->angle = (s32)(atan2f(target->position.x - actor->position.x, target->position.z - actor->position.z) * 65536.0 / 6.283184);
            }
            actor->step = 0;
            actor->state++;
            break;
        }
    case 1:
        switch (actor->step) {
        case 0:
            SET_MOTION(actor, data->motion, data->motionEvents, 0.0f);
            actor->rate = ((f32)actor->agility / btlAverageSpeed) / ((f32)btlPartyLeft * 60.0f + 240.0f);
            actor->step++;
            actor->time = 0;
        case 1:
            if (actor->time < 0x20) {
                BtlUnitMoveDir(actor, 0, 3, 0.0f);
            }
            BtlUnitTurnToTarget(actor);
            if (actor->charge <= 0.0f) {
                actor->goal = actor->position;
                actor->charge = 1.0f;
                actor->timer = actor->patience;
                actor->unkC0 = 2;
                actor->rate = 0.0f;
                actor->flags &= ~0x10;
                AiPartyChooseCommand(actor);
                if (data->character == 3) {
                    switch (actor->life) {
                    case 0x84:
                        btlChar3Gauge.wait += syRand() * (1.0f / 32768.0f) * 3.0f + 2.0f;
                        break;
                    case 0x85:
                    case 0x86:
                        btlChar3Gauge.wait += syRand() * (1.0f / 32768.0f) * 2.0f + 1.0f;
                        break;
                    }
                }
            }
            break;
        }
        break;
    }
}
