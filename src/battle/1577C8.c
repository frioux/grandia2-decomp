#include "common.h"
#include "btl_actor.h"
#include "slots.h"

extern s32 btlUnitPendingReflect[];
extern void ShakeOffset(Actor *, f32, f32, f32);
extern void BtlUnitSetState(Actor *, s32);

/* A party member hit without falling: shake, then hold the last frame. */
void BtlEnemyStateHitBlocked(Actor *actor) {
    MemberData *data = actor->data;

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
