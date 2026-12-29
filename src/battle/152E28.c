#include "common.h"
#include "btl_actor.h"
#include "btl_motion.h"

#define SLOT(type, address) ((type) * (s32 *)(address))

typedef struct {
    s32 record;
    u8 unk4[0x4C];
    Motion *motion;
    Motion *unk54;
    u8 unk58[0x30];
    void *events;
} ActorData;
typedef struct {
    u8 unk0[0x20];
    s16 time;
    u8 unk22[0x2E];
} Record;

extern Actor btlUnits[];
extern Record *btlChrParams;
extern f32 btlAverageSpeed;
extern s32 btlPartyLeft;
extern s32 btlPhase;
extern s32 AiPickTarget(Actor *, s32, s32);
extern f32 BtlMotionKeyTime(Actor *, s32, s32);
extern void BtlMotionSetTime(Actor *, f32);
extern void BtlUnitTurnToTarget(Actor *);
extern void BtlUnitSetState(Actor *, s32);

void BtlChrStateDefend(Actor *actor) {
    ActorData *data = ((ActorData *)actor->data);

    switch (actor->state) {
    case 0:
        actor->unkC0 = 1;
        actor->charge = btlChrParams[data->record - 1].time * 0.0001f;
        actor->rate = actor->agility / btlAverageSpeed / (btlPartyLeft * 60.0f + 240.0f);
        if (actor->target < 4 || btlUnits[actor->target].life < 0x40) {
            actor->target = AiPickTarget(actor, 0, 0x1004);
        }
        actor->step = 0;
        actor->state++;
    case 1:
        switch (actor->step) {
        case 0:
            actor->flags |= 4;
            if (actor->motion == data->unk54) {
                SET_MOTION(actor, data->motion, data->events, 0.0f);
                BtlMotionSetTime(actor, BtlMotionKeyTime(actor, 0x401, 0) - 0.5f);
            } else {
                SET_MOTION(actor, data->motion, data->events, 0.0f);
                actor->nextEvents = 0;
                actor->last = actor->end;
            }
            actor->step++;
        case 1:
            BtlUnitTurnToTarget(actor);
            if (actor->charge <= 0.0f || btlPhase != 0x80) {
                actor->step = 0;
                actor->state++;
            }
            break;
        }
        break;
    case 2:
        switch (actor->step) {
        case 0:
            actor->flags |= 4;
            SET_MOTION(actor, data->motion, data->events, 0.0f);
            BtlMotionSetTime(actor, BtlMotionKeyTime(actor, 0x401, 0));
            actor->last = actor->end = (f32)actor->motion->frames - 1.0f;
            actor->events = actor->nextEvents = 0;
            actor->step++;
        case 1:
            if (actor->frame == actor->last) {
                actor->flags &= 0xFFFFFFFB;
                BtlUnitSetState(actor, 0x80);
            }
            break;
        }
        break;
    }
}
