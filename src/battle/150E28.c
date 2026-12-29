#include "common.h"
#include "btl_actor.h"
#include "slots.h"

extern Actor btlUnits[];
extern s32 D_0016B958[];
extern s32 D_001660B8[];
extern f32 D_00166088[];
extern s32 btlActingUnit;
extern void SePlay(s32, ActorVec *);
extern void func_0011E278(Actor *, s32, s32);
extern void ShakeOffset(Actor *, f32, f32, f32);
extern void func_0012A5B0(Actor *, s32, s32, f32);
extern void func_0011A2C8(Actor *, s32);
extern s32 KeyListFind(Actor *, s32, s32);

/* An enemy knocked down: cry out, shake, slide back, and get up. */
void func_00150E28(Actor *actor) {
    EnemyData *data = actor->data;

    switch (actor->state) {
    case 0:
        switch (actor->step) {
        case 0:
            SePlay(D_0016B958[data->kind - 1] + 8, &actor->position);
            if (D_001660B8[actor->index] > 0) {
                if (D_00166088[actor->index] > 0.0f) {
                    if (D_00166088[actor->index] >= syRand() / 32768.0f && btlActingUnit == 0xC) {
                        func_0011E278(
                            &btlUnits[D_001660B8[actor->index] >> 16], (D_001660B8[actor->index] & 0xFFFF) * 0.1f, 1);
                    }
                }
                D_001660B8[actor->index] = 0;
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
                func_0012A5B0(actor, actor->angle + 0x8000, 3, actor->push);
                actor->push -= 1.0f;
            }
            if (KeyListFind(actor, 2, 0)) {
                func_0011A2C8(actor, 0x40);
                actor->speed = 0.0f;
            }
            break;
        }
        break;
    }
}
