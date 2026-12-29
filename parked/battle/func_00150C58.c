/* Parked: score 30 (permuter). */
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
    s32 unk2C;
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
    u8 unk0[0x50];
    Motion *motion;
    u8 unk54[0x34];
    s32 unk88;
};
extern s32 btlUnitPendingReflect[];
extern void ShakeOffset(Actor *actor, f32 x, f32 y, f32 z);
extern void BtlUnitSetState(void *object, s32 command);

void BtlChrStateHitBlocked(Actor *actor) {
    u32 new_var;
    struct ActorData *data = actor->data;
    if (actor->delay == 0) {
        switch (actor->step) {
            case 0: {
                Motion *motion = data->motion;
                s32 events = data->unk88;
                btlUnitPendingReflect[actor->index] = 0;
                new_var = motion->frames;
                actor->motion = motion;
                actor->unk34 = events;
                actor->frame = (actor->last = 0.0f);
                actor->unk30 = events;
                actor->last = (actor->end = new_var - 1.0f);
                actor->speed = 1.0f;
                actor->unk30 = (actor->unk34 = 0);
                actor->step++;
                actor->y = 0;
                actor->timer = 0;
            }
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
