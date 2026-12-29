/* Parked: score 515. score about 400. Actor attack state; motion and events are loaded in the other order. */
#include "common.h"
#include "slots.h"

typedef struct  {
    s32 unk0;
    u32 frames;
} Motion;
typedef struct  {
    s32 index;
    u8 unk4[0x24];
    s32 unk30;
    s32 unk2C;
    s32 unk34;
    Motion *motion;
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
    s32 kind;
    u8 unk4[0x4C];
    s32 events[14];
    Motion *motion[14];
};
typedef struct  {
    u8 unk0[8];
    s32 se;
    u8 unkC[4];
} Attack;
extern s32 btlCharacterCries[];
extern s32 btlUnitPendingReflect[];
extern f32 btlUnitCounterChance[];
extern s32 btlActingUnit;
extern u8 btlUnits[][0x254];
extern void SePlay(s32, f32 *);
extern void BtlUnitChangeHp(void *, s32, s32);
extern void ShakeOffset(Actor *actor, f32 x, f32 y, f32 z);
extern void BtlUnitMoveDir(Actor *, s32, s32, f32);
extern void BtlUnitSetState(void *object, s32 command);
extern s32 KeyListFind(Actor *, s32, s32 *);

static inline void SetMotion(Actor *actor, struct ActorData *data, s32 i) {
    Motion *motion = data->motion[i];
    s32 events = data->events[i];

    actor->motion = motion;
    actor->unk30 = events;
    actor->unk34 = events;
    actor->frame = actor->last = 0.0f;
    actor->last = actor->end = motion->frames - 1.0f;
}

void BtlChrStateHitLight(Actor *actor) {
    struct ActorData *data = actor->data;
    if (actor->delay == 0) {
        switch (actor->step) {
            case 0: {
                SePlay(btlCharacterCries[data->kind - 1] + 8, &actor->x);
                if (btlUnitPendingReflect[actor->index] > 0) {
                    if (btlUnitCounterChance[actor->index] > 0.0f) {
                        if ((btlUnitCounterChance[actor->index] >= (((f32) syRand()) * 0.000030517578125f)) && (btlActingUnit == 0xC)) {
                            BtlUnitChangeHp(btlUnits[btlUnitPendingReflect[actor->index] >> 16], ((f32) (btlUnitPendingReflect[actor->index] & 0xFFFF)) * 0.1f, 1);
                        }
                    }
                    btlUnitPendingReflect[actor->index] = 0;
                }
                SetMotion(actor, data, 2);
                actor->unk30 = actor->unk34 = 0;
                actor->y = 0;
                actor->step++;
                actor->timer = 0;
            }
            case 1: {
                f32 x = njSin(actor->angle) * 5.0f;
                ShakeOffset(actor, x, 0.0f, njCos(actor->angle) * 5.0f);
                if (actor->timer >= 7) {
                    actor->shakeZ = 0.0f;
                    actor->shakeY = 0.0f;
                    actor->step++;
                    actor->shakeX = 0.0f;
                }
                break;
            }
            case 2:
                if (actor->push > 0.0f) {
                BtlUnitMoveDir(actor, actor->angle + 0x8000, 3, actor->push);
                actor->push -= 1.0f;
            }
                if (KeyListFind(actor, 2, 0) != 0) {
                BtlUnitSetState(actor, 0x40);
                actor->speed = 0.0f;
            }
                break;
        }
    }
}
