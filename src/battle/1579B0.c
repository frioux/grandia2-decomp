#include "common.h"
#include "btl_actor.h"
#include "slots.h"

extern Actor btlUnits[];
extern s32 D_001660B8[];
extern f32 D_00166088[];
extern s32 btlActingUnit;
extern void func_0012A5B0(Actor *, s32, s32, f32);
extern s32 KeyListFind(Actor *, s32, s32);
extern void func_0011A2C8(Actor *, s32);
extern void func_0011E278(Actor *, s32, s32);
extern void ShakeOffset(Actor *, f32, f32, f32);
extern void func_00136A68(s32);

/* A party member knocked down: fall, lie, and get up unless out of it. */
void func_001579B0(Actor *actor) {
    MemberData *data = actor->data;

    switch (actor->state) {
    case 0:
        switch (actor->step) {
        case 0:
            if (D_001660B8[actor->index] > 0) {
                if (D_00166088[actor->index] > 0.0f) {
                    if (D_00166088[actor->index] >= syRand() / 32768.0f && btlActingUnit == 0xC) {
                        func_0011E278(
                            &btlUnits[D_001660B8[actor->index] >> 16], (D_001660B8[actor->index] & 0xFFFF) * 0.1f, 1);
                    }
                }
                D_001660B8[actor->index] = 0;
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
                func_0012A5B0(actor, actor->angle + 0x8000, 3, actor->push);
                actor->push -= 1.0f;
            }
            if (actor->step == 2) {
                if (KeyListFind(actor, 2, 0)) {
                    actor->speed = 0.0f;
                    actor->time = 0;
                    actor->step++;
                }
            } else if (actor->time + actor->end * 2.0f >= 68.0f) {
                if (actor->status & 6) {
                    actor->state++;
                    actor->step = 0;
                } else {
                    func_0011A2C8(actor, 0x40);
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
                func_0012A5B0(actor, actor->angle + 0x8000, 3, actor->push);
                actor->push -= 1.0f;
            }
            if (btlActingUnit == 0xC) {
                if (actor->keep.v.wait >= 0.0f) {
                    if (actor->keep.v.wait >= 68.0f) {
                        func_00136A68(actor->index);
                        actor->keep.v.wait = -1.0f;
                    }
                    actor->keep.v.wait += 1.0f;
                }
                actor->turns--;
                if (actor->turns <= 0) {
                    actor->status &= ~6;
                }
            }
            if (!(actor->status & 6)) {
                func_0011A2C8(actor, 0x40);
            }
            break;
        }
        break;
    }
}
