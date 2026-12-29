/* Parked: score 1095. Swaps the motion of an actor for a skill; the motion copy is loaded in another order. */
#include "common.h"

typedef struct {
    s32 unk0;
    u32 frames;
} Motion;

typedef struct {
    u8 unk0[0x1F];
    s8 keep;
    u8 unk20[6];
    s16 time;
    u8 unk28[0x14];
} Skill;

typedef struct {
    u8 unk0[0x28];
    Motion *motion;
    u8 unk2C[4];
    Motion *after;
    u8 unk34[8];
    s32 events;
    u8 unk40[4];
    s32 afterEvents;
    u8 unk48[8];
    s32 marks;
    u8 unk54[4];
    s32 afterMarks;
    u8 unk5C[0x80];
    Skill skills[1];
} ActorData;

typedef struct {
    u8 unk0[0x28];
    s32 marks;
    Motion *motion;
    s32 events;
    s32 marks2;
    f32 last;
    f32 speed;
    f32 frame;
    f32 end;
    u8 unk48[0xC];
    s32 step;
    u8 unk58[0x1C];
    s32 skill;
    u8 unk78[0x50];
    f32 charge;
    f32 rate;
    u8 unkD0[0x50];
    ActorData *data;
} Actor;

extern void FxCastAuraStart(Actor *);
extern void BtlUnitTurnToTarget(Actor *);
extern void BtlUnitSetState(void *object, s32 command);

void ActionEnemyChargeMove(Actor *actor) {
    ActorData *data = actor->data;
    Skill *skill;

    switch (actor->step) {
    case 0:
        if (actor->motion != data->motion) {
            Motion *motion = data->motion;

            actor->motion = motion;
            actor->marks = data->marks;
            actor->events = data->events;
            actor->marks2 = data->marks;
            actor->frame = actor->last = 0.0f;
            actor->end = motion->frames - 1.0f;
        }
        skill = &data->skills[actor->skill];
        actor->rate = 1.0f / skill->time;
        if (skill->keep == 0) {
            Motion *motion = data->after;

            actor->motion = motion;
            actor->marks = data->afterMarks;
            actor->events = data->afterEvents;
            actor->marks2 = data->afterMarks;
            actor->frame = actor->last = 0.0f;
            actor->end = motion->frames - 1.0f;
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
