#include "common.h"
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
typedef struct {
    s32 index;
    u8 unk4[8];
    f32 alpha;
    u8 unk10[0x18];
    Motion *motion;
    Motion *shape;
    void *events;
    void *nextEvents;
    f32 frame;
    f32 speed;
    f32 last;
    f32 end;
    u8 unk48[4];
    s32 timer;
    s32 state;
    s32 step;
    s32 target;
    u8 unk5C[0x14];
    f32 unk70;
    u8 unk74[0xC];
    Vec position;
    Vec goal;
    u8 unk98[0x10];
    s32 angle;
    u8 unkAC[0x74];
    ActorData *data;
    u8 unk124[0x38];
    s32 speedStat;
    u8 unk160[0xEC];
    f32 scale;
    u8 unk250[4];
} Actor;

extern Actor btlUnits[];
extern s32 btlActingUnit;
extern s32 btlCameraFacingYaw;
extern void FxTraceStopAll(s32);
extern s32 BtlUnitMoveToward(Actor *, Vec *, s32, f32, f32);
extern void BtlUnitMoveDir(Actor *, s32, s32, f32);
void ActionPartyVictoryFollow(Actor *actor) {
    ActorData *data = actor->data;

    switch (actor->state) {
    case 0:
        switch (actor->step) {
        case 0: {
            Actor *target;

            if (data->record == 6) {
                actor->unk70 = 160.0f;
            }
            target = &btlUnits[actor->target];
            actor->goal = target->position;
            SET_MOTION(actor, data->charge, data->chargeArg, 0.0f);
            actor->alpha = 1.0f;
            FxTraceStopAll(actor->index);
            actor->timer = 0;
            actor->step++;
        }
        case 1:
            if (BtlUnitMoveToward(actor, &actor->goal, 3, actor->speedStat * 9.6f * (btlActingUnit == 0xC ? actor->scale : 0.01f), 200.0f) != 0 || actor->timer >= 0x81) {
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
