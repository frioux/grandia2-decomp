#include "common.h"
#include "btl_actor.h"
#include "btl_motion.h"

typedef struct {
    f32 x;
    f32 y;
    f32 z;
} Vec;
typedef struct {
    s32 record;
    u8 unk4[0x34];
    Motion *start;
    Motion *charge;
    u8 unk40[0x30];
    void *startArg;
    void *chargeArg;
} ActorData;

extern Actor btlUnits[];
extern s32 btlActingUnit;
extern s32 btlCameraFacingYaw;
extern void FxTraceStopAll(s32);
extern s32 BtlUnitMoveToward(Actor *, ActorVec *, s32, f32, f32);
extern s32 BtlUnitMoveDir(Actor *, s32, s32, f32);
void ActionPartyVictoryFollow(Actor *actor) {
    ActorData *data = ((ActorData *)actor->data);

    switch (actor->state) {
    case 0:
        switch (actor->step) {
        case 0: {
            Actor *target;

            if (data->record == 6) {
                actor->radius = 160.0f;
            }
            target = &btlUnits[actor->target];
            actor->goal = target->position;
            SET_MOTION(actor, data->charge, data->chargeArg, 0.0f);
            actor->fade = 1.0f;
            FxTraceStopAll(actor->index);
            actor->time = 0;
            actor->step++;
        }
        case 1:
            if (BtlUnitMoveToward(actor, &actor->goal, 3, actor->moveSpeed * 9.6f * (btlActingUnit == 0xC ? actor->paceScale : 0.01f), 200.0f) != 0 || actor->time >= 0x81) {
                actor->step = 0;
                actor->state++;
            }
            break;
        }
        break;
    case 1:
        switch (actor->step) {
        case 0:
            SET_MOTION(actor, data->start, data->startArg, 0.0f);
            actor->step++;
            actor->angle = (btlCameraFacingYaw + 0x6000) & 0xFFFF;
        case 1:
            BtlUnitMoveDir(actor, 0, 3, 0.0f);
            break;
        }
        break;
    }
}
