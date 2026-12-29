#include "common.h"
#include "slots.h"

typedef struct {
    s32 unk0;
    u32 frames;
} Motion;
typedef struct {
    s32 index;
    u8 unk4[0x24];
    Motion *motion;
    s32 unk2C;
    void *events;
    void *nextEvent;
    f32 frame;
    f32 speed;
    f32 last;
    f32 end;
    u8 unk48[4];
    s32 timer;
    s32 delay;
    s32 step;
    u8 unk58[0x10];
    f32 push;
    u8 unk6C[0x14];
    f32 x;
    f32 y;
    f32 z;
    u8 unk8C[0xC];
    f32 shakeX;
    f32 shakeY;
    f32 shakeZ;
    u8 unkA4[4];
    s32 angle;
    u8 unkAC[0x74];
    struct ActorData *data;
} Actor;
struct ActorData {
    u8 unk0[0x50];
    Motion *motion;
    u8 unk54[0x34];
    void *events;
};
extern s32 D_001660B8[];
extern void ShakeOffset(Actor *actor, f32 x, f32 y, f32 z);
extern void func_0011A2C8(void *object, s32 command);

static inline void SetMotion(Actor *actor, Motion *motion, void *events, f32 start) {
    u32 frames = motion->frames;

    if (start < 0.0f) {
        start = 0.0f;
    }
    actor->nextEvent = events;
    actor->events = events;
    actor->last = start;
    actor->frame = start;
    actor->motion = motion;
    actor->end = (f32)frames - 1.0f;
}

void func_00150C58(Actor *actor) {
    struct ActorData *data = actor->data;

    if (actor->delay == 0) {
        switch (actor->step) {
        case 0:
            D_001660B8[actor->index] = 0;
            SetMotion(actor, data->motion, data->events, 0.0f);
            actor->last = actor->end;
            actor->speed = 1.0f;
            actor->events = actor->nextEvent = NULL;
            actor->step++;
            actor->y = 0;
            actor->timer = 0;
        case 1: {
            f32 x = njSin(actor->angle) * 5.0f;
            ShakeOffset(actor, x, 0.0f, njCos(actor->angle) * 5.0f);
            if (actor->timer >= 7) {
                actor->timer = -1;
                actor->shakeZ = 0.0f;
                actor->shakeY = 0.0f;
                actor->step++;
                actor->shakeX = 0.0f;
            }
            break;
        }
        case 2:
            if (actor->frame == actor->last) {
                actor->speed = 0;
                func_0011A2C8(actor, 0x40);
            }
            break;
        }
    }
}
