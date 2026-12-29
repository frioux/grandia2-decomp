#include "common.h"
#include "btl_actor.h"
#include "slots.h"

extern Actor btlUnits[];
extern s32 btlUnitPendingReflect[];
extern f32 btlUnitCounterChance[];
extern s32 btlActingUnit;
extern void BtlUnitMoveDir(Actor *, s32, s32, f32);
extern s32 BtlMotionEventFind(Actor *, s32, s32);
extern void BtlUnitSetState(Actor *, s32);
extern void BtlUnitChangeHp(Actor *, s32, s32);
extern void ShakeOffset(Actor *, f32, f32, f32);
extern void BtlHudComboPopupAdd(s32);

/* An enemy knocked down: fall, lie, and get up unless out of it. */
void BtlEnemyStateHit(Actor *actor) {
    EnemyData *data = actor->data;

    switch (actor->state) {
    case 0:
        switch (actor->step) {
        case 0:
            if (btlUnitPendingReflect[actor->index] > 0) {
                if (btlUnitCounterChance[actor->index] > 0.0f) {
                    if (btlUnitCounterChance[actor->index] >= syRand() / 32768.0f && btlActingUnit == 0xC) {
                        BtlUnitChangeHp(
                            &btlUnits[btlUnitPendingReflect[actor->index] >> 16], (btlUnitPendingReflect[actor->index] & 0xFFFF) * 0.1f, 1);
                    }
                }
                btlUnitPendingReflect[actor->index] = 0;
            }
            actor->time = 1;
            SET_MOTION_SHAPE(actor, data->motions[4], data->shapes[4], data->events[4], 0.0f);
            actor->last = actor->end;
            actor->nextEvents = NULL;
            actor->step++;
        case 1:
            ShakeOffset(actor, njSin(actor->angle) * 5.0f, 0.0f, njCos(actor->angle) * 5.0f);
            if (actor->time >= 8) {
                actor->step++;
                actor->shake.x = actor->shake.y = actor->shake.z = 0.0f;
                actor->time = -1;
            }
            break;
        case 2:
        case 3:
            if (actor->push > 0.0f) {
                BtlUnitMoveDir(actor, actor->angle + 0x8000, 3, actor->push);
                actor->push -= 1.0f;
            }
            if (actor->step == 2) {
                if (BtlMotionEventFind(actor, 2, 0)) {
                    actor->speed = 0.0f;
                    actor->time = 0;
                    actor->step++;
                }
            } else if (actor->time + actor->end * 2.0f >= 68.0f) {
                if (actor->sheet.status & 6) {
                    actor->state++;
                    actor->step = 0;
                } else {
                    BtlUnitSetState(actor, 0x40);
                }
            }
            break;
        }
        break;
    case 1:
        switch (actor->step) {
        case 0:
            actor->keep.v.wait = 0.0f;
            actor->step++;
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
                actor->sheet.ailmentTimer--;
                if (actor->sheet.ailmentTimer <= 0) {
                    actor->sheet.status &= ~6;
                }
            }
            if (!(actor->sheet.status & 6)) {
                BtlUnitSetState(actor, 0x40);
            }
            break;
        }
        break;
    }
}
