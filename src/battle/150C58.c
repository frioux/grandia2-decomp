#include "common.h"
#include "btl_motion.h"
#include "slots.h"

typedef struct {
    s32 index;
    u8 unk4[0x24];
    Motion *motion;
    s32 unk2C;
    void *events;
    void *nextEvents;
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
extern s32 btlUnitPendingReflect[];
extern void ShakeOffset(Actor *actor, f32 x, f32 y, f32 z);
extern void BtlUnitSetState(void *object, s32 command);

void BtlChrStateHitBlocked(Actor *actor) {
    struct ActorData *data = actor->data;

    if (actor->delay == 0) {
        switch (actor->step) {
        case 0:
            btlUnitPendingReflect[actor->index] = 0;
            SET_MOTION(actor, data->motion, data->events, 0.0f);
            actor->last = actor->end;
            actor->speed = 1.0f;
            actor->events = actor->nextEvents = NULL;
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
                BtlUnitSetState(actor, 0x40);
            }
            break;
        }
    }
}
