/* Parked: score 2775. Enemy knock-down step; the motion reset and the two exit paths are laid out differently. */
#include "common.h"

typedef struct  {
    s32 unk0;
    u32 frames;
} Motion;
typedef struct  {
    u8 unk0[0x38];
    Motion *motion;
    u8 unk3C[0x10];
    s32 unk4C;
    u8 unk50[0x10];
    s32 unk60;
} ActorData;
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
    u8 unk6C[0x2C];
    f32 shakeX;
    f32 shakeY;
    f32 shakeZ;
    u8 unkA4[4];
    s32 angle;
    u8 unkAC[0x5C];
    f32 wait;
    u8 unk10C[0x14];
    ActorData *data;
    u8 unk124[0x9C];
    s32 status;
    u8 unk1C4[0x54];
    s32 turns;
} Actor;
extern Actor btlUnits[];
extern s32 btlUnitPendingReflect[];
extern f32 btlUnitCounterChance[];
extern s32 btlActingUnit;
extern void BtlUnitMoveDir(Actor *, s32, s32, f32);
extern s32 KeyListFind(Actor *, s32, s32 *);
extern void BtlUnitSetState(Actor *, s32);
extern void BtlUnitChangeHp(Actor *, s32, s32);
extern void ShakeOffset(Actor *actor, f32 x, f32 y, f32 z);
extern void BtlHudComboPopupAdd(s32);

void BtlEnemyStateHit(Actor *actor) {
    ActorData *data = actor->data;
    f32 wobble;
    s32 temp_new;
    temp_new = data->unk60;
    switch (actor->delay) {
        case 0:
            switch (actor->step) {
            case 2:
            case 3:
                if (actor->push > 0.0f) {
                BtlUnitMoveDir(actor, actor->angle + 0x8000, 3, actor->push);
                actor->push -= 1.0f;
            }
                break;
            case 0:
                if (btlUnitPendingReflect[actor->index] > 0) {
                if (btlUnitCounterChance[actor->index] > 0.0f) {
                    if ((btlUnitCounterChance[actor->index] >= (((f32) ((s32 (*)(void)) (*((s32 *) 0x101970)))()) * 0.000030517578f)) && (btlActingUnit == 0xC)) {
                        BtlUnitChangeHp(&btlUnits[btlUnitPendingReflect[actor->index] >> 16], (s32) (((f32) (btlUnitPendingReflect[actor->index] & 0xFFFF)) * 0.1f), 1);
                    }
                }
                btlUnitPendingReflect[actor->index] = 0;
            }
                actor->timer = 1;
                actor->motion = data->motion;
                actor->unk34 = (actor->unk30 = temp_new);
                actor->unk2C = data->unk4C;
                actor->frame = actor->last = 0.0f;
                actor->end = ((f32) actor->motion->frames) - 1.0f;
                actor->unk34 = 0;
                actor->last = actor->end;
                actor->step++;
            case 1:
                wobble = ((f32 (*)(s32)) (*((s32 *) 0x100A44)))(actor->angle) * 5.0f;
                ShakeOffset(actor, wobble, 0.0f, ((f32 (*)(s32)) (*((s32 *) 0x100598)))(actor->angle) * 5.0f);
                if (actor->timer >= 8) {
                actor->timer = -1;
                actor->shakeX = 0.0f;
                actor->step++;
                do {
                }
                while (0);
                actor->shakeZ = 0.0f;
                actor->shakeY = 0.0f;
            }
                return;
            default:
                return;
        }
            if (actor->step == 2) {
            if (KeyListFind(actor, 2, 0) != 0) {
                actor->unk2C = 0;
                actor->timer = 0;
                actor->step++;
            }
        } else {
            if ((actor->timer + (2.0f * actor->end)) >= 68.0f) {
                if (actor->status & 6) {
                    actor->step = 0;
                    actor->delay++;
                }
                BtlUnitSetState(actor, 0x40);
            }
        }
            break;
        case 1:
            switch (actor->step) {
            case 0:
                actor->step = 1;
                actor->wait = 0.0f;
            case 1:
                if (actor->push > 0.0f) {
                BtlUnitMoveDir(actor, actor->angle + 0x8000, 3, actor->push);
                actor->push -= 1.0f;
            }
                if (btlActingUnit == 0xC) {
                if (actor->wait >= 0.0f) {
                    if (actor->wait >= 68.0f) {
                        BtlHudComboPopupAdd(actor->index);
                        actor->wait = -1.0f;
                    }
                    actor->wait += 1.0f;
                }
                if ((--actor->turns) <= 0) {
                    actor->status &= ~6;
                }
            }
                if (!(actor->status & 6)) {
                BtlUnitSetState(actor, 0x40);
            }
                break;
        }
            break;
    }
}
