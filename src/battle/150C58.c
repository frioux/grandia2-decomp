#include "common.h"
#include "btl_actor.h"
#include "btl_motion.h"
#include "slots.h"

struct ActorData {
    u8 unk0[0x50];
    Motion *motion;
    u8 unk54[0x34];
    void *events;
};
extern s32 btlUnitPendingReflect[];
extern void ShakeOffset(Actor *actor, f32 x, f32 y, f32 z);
extern void BtlUnitSetState(void *object, s32 command);

void BtlChrStateHitBlocked(Actor *actor) {
    struct ActorData *data = ((struct ActorData *)actor->data);

    if (actor->state == 0) {
        switch (actor->step) {
        case 0:
            btlUnitPendingReflect[actor->index] = 0;
            SET_MOTION(actor, data->motion, data->events, 0.0f);
            actor->last = actor->end;
            actor->speed = 1.0f;
            actor->events = actor->nextEvents = NULL;
            actor->step++;
            actor->position.y = 0;
            actor->time = 0;
        case 1: {
            f32 x = njSin(actor->angle) * 5.0f;
            ShakeOffset(actor, x, 0.0f, njCos(actor->angle) * 5.0f);
            if (actor->time >= 7) {
                actor->time = -1;
                actor->shake.z = 0.0f;
                actor->shake.y = 0.0f;
                actor->step++;
                actor->shake.x = 0.0f;
            }
            break;
        }
        case 2:
            if (actor->frame == actor->last) {
                actor->speed = 0;
                BtlUnitSetState(actor, 0x40);
            }
            break;
        }
    }
}
