#include "common.h"
#include "btl_actor.h"

extern f32 btlCameraShot[];
extern s32 btlActingUnit;
extern s32 BtlUnitMoveToward(Actor *, ActorVec *, s32, f32, f32);

/* An enemy runs to where the camera looks. */
void ActionPartyEscapeFollow(Actor *actor) {
    EnemyData *data = actor->data;

    switch (actor->state) {
    case 0:
        switch (actor->step) {
        case 0:
            SET_MOTION(actor, data->motions[1], data->events[1], 0.0f);
            actor->time = 0;
            actor->goal.x = btlCameraShot[8];
            actor->goal.y = 0.0f;
            actor->goal.z = btlCameraShot[10];
            actor->step++;
        case 1:
            BtlUnitMoveToward(actor, &actor->goal, 2,
                actor->moveSpeed * 9.6f * (btlActingUnit == 0xC ? actor->paceScale : 0.01f), 10.0f);
            break;
        }
        break;
    }
}
