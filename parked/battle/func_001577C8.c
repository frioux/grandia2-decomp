/* Parked: score 155. The three loads of the motion reset are in another order. */
#include "common.h"
#include "slots.h"

typedef struct  {
    s32 unk0;
    u32 frames;
} Motion;
typedef struct  {
    s32 index;
    u8 unk4[0x24];
    Motion *motion;
    s32 sound;
    s32 unk30;
    s32 unk34;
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
    u8 unk0[0x28];
    Motion *motion;
    u8 unk2C[0x10];
    s32 unk3C;
    u8 unk40[0x10];
    s32 unk50;
};
extern s32 btlUnitPendingReflect[];
extern void ShakeOffset(Actor *actor, f32 x, f32 y, f32 z);
extern void BtlUnitSetState(void *object, s32 command);

static inline void SetMotion(Actor *actor, Motion *motion, s32 flags, f32 start) {
    u32 frames = motion->frames;

    if (start < 0.0f) {
        start = 0.0f;
    }
    actor->motion = motion;
    actor->unk34 = flags;
    actor->unk30 = flags;
    actor->last = start;
    actor->frame = start;
    actor->end = (f32)frames - 1.0f;
}

void BtlEnemyStateHitBlocked(Actor *actor) {
    struct ActorData *data = actor->data;
    if (actor->delay == 0) {
        switch (actor->step) {
            case 0:
                actor->sound = data->unk3C;
                btlUnitPendingReflect[actor->index] = 0;
                actor->timer = 1;
                SetMotion(actor, data->motion, data->unk50, 0.0f);
                actor->unk30 = (actor->unk34 = 0);
                actor->step++;
                actor->last = actor->end;
            case 1: {
                f32 x = njSin(actor->angle) * 5.0f;
                ShakeOffset(actor, x, 0.0f, njCos(actor->angle) * 5.0f);
                if (8 <= actor->timer) {
                    actor->timer = -1;
                    actor->shakeX = (actor->shakeY = (actor->shakeZ = 0.0f));
                    actor->step++;
                }
                break;
            }
            case 2:
                if ((actor->frame == actor->last) || (actor->timer >= 0x32)) {
                actor->speed = 0;
                actor->frame = actor->last;
                BtlUnitSetState(actor, 0x40);
            }
                break;
        }
    }
}
