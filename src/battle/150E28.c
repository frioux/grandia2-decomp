#include "common.h"
#include "btl_actor.h"
#include "slots.h"

extern Actor btlUnits[];
extern s32 btlCharacterCries[];
extern s32 btlUnitPendingReflect[];
extern f32 btlUnitCounterChance[];
extern s32 btlActingUnit;
extern void SePlay(s32, ActorVec *);
extern void BtlUnitChangeHp(Actor *, s32, s32);
extern void ShakeOffset(Actor *, f32, f32, f32);
extern void BtlUnitMoveDir(Actor *, s32, s32, f32);
extern void BtlUnitSetState(Actor *, s32);
extern s32 BtlMotionEventFind(Actor *, s32, s32);

/* A party member knocked down: cry out, shake, slide back, and get up. */
void BtlChrStateHitLight(Actor *actor) {
    MemberData *data = actor->data;

    switch (actor->state) {
    case 0:
        switch (actor->step) {
        case 0:
            SePlay(btlCharacterCries[data->character - 1] + 8, &actor->position);
            if (btlUnitPendingReflect[actor->index] > 0) {
                if (btlUnitCounterChance[actor->index] > 0.0f) {
                    if (btlUnitCounterChance[actor->index] >= syRand() / 32768.0f && btlActingUnit == 0xC) {
                        BtlUnitChangeHp(
                            &btlUnits[btlUnitPendingReflect[actor->index] >> 16], (btlUnitPendingReflect[actor->index] & 0xFFFF) * 0.1f, 1);
                    }
                }
                btlUnitPendingReflect[actor->index] = 0;
            }
            SET_MOTION(actor, data->motions[8], data->events[8], 0.0f);
            actor->last = actor->end;
            actor->nextEvents = NULL;
            actor->position.y = 0.0f;
            actor->time = 0;
            actor->step++;
        case 1:
            ShakeOffset(actor, njSin(actor->angle) * 5.0f, 0.0f, njCos(actor->angle) * 5.0f);
            if (actor->time >= 7) {
                actor->step++;
                actor->shake.x = actor->shake.y = actor->shake.z = 0.0f;
            }
            break;
        case 2:
            if (actor->push > 0.0f) {
                BtlUnitMoveDir(actor, actor->angle + 0x8000, 3, actor->push);
                actor->push -= 1.0f;
            }
            if (BtlMotionEventFind(actor, 2, 0)) {
                BtlUnitSetState(actor, 0x40);
                actor->speed = 0.0f;
            }
            break;
        }
        break;
    }
}
