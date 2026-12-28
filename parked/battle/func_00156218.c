/* Parked: score 1165. The motion reset stores its zero through the FPU on the disc; ours does not. */
#include "common.h"

typedef struct {
    f32 x;
    f32 y;
    f32 z;
} Vec;
typedef struct {
    s32 unk0;
    u32 frames;
} Motion;
typedef struct {
    u8 unk0[0x3C];
    Motion *charge;
    Motion *start;
    Motion *wait;
    u8 unk48[0x2C];
    s32 chargeArg;
    s32 startArg;
    s32 waitArg;
} ActorData;
typedef struct {
    u8 unk0[0x28];
    Motion *motion;
    s32 unk2C;
    s32 unk30;
    s32 unk34;
    f32 frame;
    f32 speed;
    f32 last;
    f32 end;
    u8 unk48[0xC];
    s32 step;
    u8 unk58[0x20];
    s32 move;
    s32 pattern;
    Vec position;
    Vec goal;
    u8 unk98[0x30];
    f32 charge;
    f32 rate;
    u8 unkD0[0x50];
    ActorData *data;
} Actor;
typedef struct {
    u8 unk0[0x1E];
    s16 time;
    s16 delay;
    u8 unk22[0x4A];
} Move;

extern Move *gPartyMoves;
extern s32 D_00164ACC;
extern double D_0016BE88;
extern double D_0016BE90;
extern void func_0011A2C8(Actor *, s32);
extern void func_0012D148(Actor *);
extern void func_0010C1B0(Actor *);

static inline void SetMotion(Actor *actor, Motion *motion, s32 flags) {
    u32 frames = motion->frames;

    actor->motion = motion;
    actor->unk30 = actor->unk34 = flags;
    actor->frame = actor->last = 0.0f;
    actor->end = (f32)frames - 1.0f;
}

void func_00156218(Actor *actor) {
    ActorData *data = actor->data;

    if (D_00164ACC <= 0) {
        actor->goal = actor->position;
        func_0011A2C8(actor, 0x83);
        return;
    }
    if (actor->step == 0) {
        Move *move = &gPartyMoves[actor->move];

        switch (actor->pattern) {
        case 2:
            actor->rate = 1.0f / (f32)((move->time - move->delay) * 0.75 + move->delay);
            break;
        case 3:
            actor->rate = 1.0f / (f32)((move->time - move->delay) * D_0016BE88 + move->delay);
            break;
        case 4:
            actor->rate = 1.0f / (f32)((move->time - move->delay) * D_0016BE90 + move->delay);
            break;
        case 5:
            actor->rate = 1.0f / move->delay;
            break;
        default:
            actor->rate = 1.0f / move->time;
            break;
        }
        SetMotion(actor, data->start, data->startArg);
        func_0012D148(actor);
        actor->step++;
    } else if (actor->frame == actor->last && actor->motion == data->start) {
        SetMotion(actor, data->wait, data->waitArg);
    }
    func_0010C1B0(actor);
    if (actor->charge <= 0.0f) {
        actor->charge = 0.0f;
        actor->rate = 0.0f;
        func_0011A2C8(actor, 0xA2);
        NO_TAIL_CALL();
    }
}
