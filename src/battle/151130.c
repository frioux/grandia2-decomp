#include "common.h"
#include "btl_actor.h"
#include "btl_motion.h"
#include "slots.h"

typedef struct {
    f32 x;
    f32 y;
    f32 z;
} Vec3;

typedef struct {
    u8 unk0[0x5C];
    Motion *motion;
    u8 unk60[0x34];
    void *motionEvents;
} ActorData;

typedef struct {
    s32 character;
} CharacterData;

extern s32 btlCharacterCries[];
extern s32 btlUnitPendingReflect[];
extern f32 btlUnitCounterChance[];
extern s32 btlUnitCryDelay[];
extern s32 btlActingUnit;
extern Actor btlUnits[];

extern void SePlay(s32 sound, Vec3 *position);
extern void BtlUnitChangeHp(Actor *actor, s32 damage, s32 flags);
extern void BtlUnitMoveDir(Actor *actor, s32 model, s32 flags, f32 timer);
extern s32 BtlMotionEventFind(Actor *actor, s32 key, s32 *value);
extern void BtlUnitSetState(Actor *actor, s32 command);
extern void BtlHudComboPopupAdd(s32 index);
extern void ShakeOffset(Actor *actor, f32 x, f32 y, f32 z);

/* Runs a combatant's damage reaction and its recovery. */
void BtlChrStateHitHeavy(Actor *actor) {
    ActorData *data = ((ActorData *)actor->data);

    switch (actor->state) {
    case 0:
        switch (actor->step) {
        case 0:
            if (!(actor->status & 6)) {
                SePlay(btlCharacterCries[((CharacterData *)data)->character - 1] + 9, &actor->position);
            }
            if (btlUnitPendingReflect[actor->index] > 0) {
                f32 *chance = &btlUnitCounterChance[actor->index];

                if (*chance > 0.0f) {
                    if (syRand() * (1.0f / 32768.0f) <= *chance && btlActingUnit == 0xC) {
                        BtlUnitChangeHp(&btlUnits[btlUnitPendingReflect[actor->index] >> 16], (s32)((btlUnitPendingReflect[actor->index] & 0xFFFF) * 0.1f), 1);
                    }
                }
                btlUnitPendingReflect[actor->index] = 0;
            }
            SET_MOTION(actor, data->motion, data->motionEvents, 0.0f);
            actor->nextEvents = 0;
            actor->position.y = 0.0f;
            actor->step++;
            actor->last = actor->end;
            actor->time = 0;
        case 1: {
            f32 x = njSin(actor->angle) * 5.0f;

            ShakeOffset(actor, x, 0.0f, njCos(actor->angle) * 5.0f);
            if (actor->time >= 7) {
                actor->step++;
                actor->time = -1;
                actor->shake.z = 0.0f;
                actor->shake.y = 0.0f;
                actor->shake.x = 0.0f;
            }
            break;
        }
        case 2:
        case 3:
            if (actor->push > 0.0f) {
                if (actor->flags & 2) {
                    actor->push -= 0.25f;
                } else {
                    actor->push -= 3.0f;
                }
                BtlUnitMoveDir(actor, actor->angle + 0x8000, 3, actor->push);
            }
            if (BtlMotionEventFind(actor, 2, 0)) {
                actor->speed = 0;
                if (actor->status & 6) {
                    actor->step = 0;
                    actor->state++;
                } else {
                    btlUnitCryDelay[actor->index] = 0x1E;
                    BtlUnitSetState(actor, 0x40);
                }
            }
            break;
        }
        break;
    case 1:
        switch (actor->step) {
        case 0:
            actor->step = 1;
            actor->keep.v.wait = 0.0f;
        case 1:
            if (actor->push > 0.0f) {
                BtlUnitMoveDir(actor, actor->angle + 0x8000, 3, actor->push);
                actor->push -= 1.0f;
            }
            if (btlActingUnit == 0xC) {
                if (actor->keep.v.wait >= 0.0f) {
                    if (actor->keep.v.wait >= 68.0f) {
                        BtlHudComboPopupAdd(actor->index);
                        actor->keep.v.wait = -1.0f;
                    }
                    actor->keep.v.wait += 1.0f;
                }
                if (--actor->turns <= 0) {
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
