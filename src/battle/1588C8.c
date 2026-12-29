#include "common.h"
#include "btl_actor.h"

extern void FxCastAuraStart(Actor *);
extern void BtlUnitTurnToTarget(Actor *);
extern void BtlUnitSetState(void *object, s32 command);

void ActionEnemyChargeMove(Actor *actor) {
    EnemyData *data = actor->data;
    EnemySkill *skill;

    switch (actor->step) {
    case 0:
        if (actor->motion != data->motions[0]) {
            SET_MOTION_SHAPE(actor, data->motions[0], data->shapes[0], data->events[0], 0.0f);
        }
        skill = &data->skills[actor->skill];
        actor->rate = 1.0f / skill->time;
        if (skill->keep == 0) {
            SET_MOTION_SHAPE(actor, data->motions[2], data->shapes[2], data->events[2], 0.0f);
            FxCastAuraStart(actor);
        }
        actor->step++;
    case 1:
        BtlUnitTurnToTarget(actor);
        if (actor->charge <= 0.0f) {
            actor->rate = 0.0f;
            actor->charge = 0.0f;
            BtlUnitSetState(actor, 0xA5);
        }
        break;
    }
}
