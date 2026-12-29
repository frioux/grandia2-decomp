/* Parked: score 30. Item use: at the third motion setup the motion and its flags swap registers. */
#include "common.h"

#define SLOT(type, address) ((type)*(s32 *)(address))

typedef struct {
    s32 unk0;
    u32 frames;
} Motion;
typedef struct {
    s32 record;
    u8 unk4[0x4C];
    Motion *motion;
    Motion *unk54;
    u8 unk58[0x30];
    s32 unk88;
} ActorData;
typedef struct {
    s32 index;
    u8 unk4[0x24];
    Motion *motion;
    s32 unk2C;
    s32 unk30;
    s32 unk34;
    f32 frame;
    f32 speed;
    f32 last;
    f32 end;
    s32 state;
    s32 unk4C;
    s32 step;
    s32 sub;
    s32 target;
    u8 unk5C[4];
    s32 flags;
    u8 unk64[0x5C];
    s32 unkC0;
    u8 unkC4[4];
    f32 charge;
    f32 rate;
    u8 unkD0[0x50];
    ActorData *data;
    u8 unk124[0x34];
    s32 speedStat;
    u8 unk15C[0xF8];
} Actor;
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

static inline void SetMotion(Actor *actor, Motion *motion, s32 flags, f32 start) {
    u32 frames = motion->frames;

    if (start < 0.0f) {
        start = 0.0f;
    }
    actor->unk34 = flags;
    actor->last = start;
    actor->unk30 = flags;
    actor->frame = start;
    actor->motion = motion;
    actor->end = (f32)frames - 1.0f;
}

void BtlChrStateDefend(Actor *actor) {
    ActorData *data = actor->data;

    switch (actor->step) {
    case 0:
        actor->unkC0 = 1;
        actor->charge = btlChrParams[data->record - 1].time * 0.0001f;
        actor->rate = actor->speedStat / btlAverageSpeed / (btlPartyLeft * 60.0f + 240.0f);
        if (actor->target < 4 || btlUnits[actor->target].state < 0x40) {
            actor->target = AiPickTarget(actor, 0, 0x1004);
        }
        actor->sub = 0;
        actor->step++;
    case 1:
        switch (actor->sub) {
        case 0:
            actor->flags |= 4;
            if (actor->motion == data->unk54) {
                {
                    Motion *m = data->motion;
                    s32 flags = data->unk88;

                    SetMotion(actor, m, flags, 0.0f);
                }
                BtlMotionSetTime(actor, BtlMotionKeyTime(actor, 0x401, 0) - 0.5f);
            } else {
                {
                    Motion *m = data->motion;
                    s32 flags = data->unk88;

                    SetMotion(actor, m, flags, 0.0f);
                }
                actor->unk34 = 0;
                actor->last = actor->end;
            }
            actor->sub++;
        case 1:
            BtlUnitTurnToTarget(actor);
            if (actor->charge <= 0.0f || btlPhase != 0x80) {
                actor->sub = 0;
                actor->step++;
            }
            break;
        }
        break;
    case 2:
        switch (actor->sub) {
        case 0:
            {
                Motion *m = data->motion;
                s32 flags = data->unk88;

                actor->flags |= 4;
                SetMotion(actor, m, flags, 0.0f);
            }
            BtlMotionSetTime(actor, BtlMotionKeyTime(actor, 0x401, 0));
            actor->last = actor->end = (f32)actor->motion->frames - 1.0f;
            actor->unk30 = actor->unk34 = 0;
            actor->sub++;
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
