#include "common.h"
#include "btl_actor.h"
#include "slots.h"

typedef struct {
    Motion *motion;
    Motion *shape;
    void *events;
    s32 pending;
} Work;

extern Actor btlUnits[];
extern s32 func_00158A78(Actor *);
extern void *func_0010F410(s32);
extern void func_0010C1B0(Actor *);
extern void func_00159540(Actor *);
extern f32 func_0010C130(Actor *, s32, s32);
extern void EffectLoad(s32, Actor *, f32);
extern s32 KeyListFind(Actor *, s32, s32 *);
extern void func_0015E058(void);
extern void BattleFree(void *);
extern void func_0011A2C8(Actor *, s32);
extern void func_0011A400(s32);
extern void SoundSetVolume(s32, s32, s32);

/* Runs a party member's skill: load its motion, start the effect, play it. */
void func_00159168(Actor *actor) {
    Work *work = actor->work;
    MemberData *data = actor->data;
    Actor *target = &btlUnits[actor->target];

    switch (actor->state) {
    case 0:
        switch (actor->step) {
        case 0:
            if (!func_00158A78(actor)) {
                return;
            }
            actor->work = func_0010F410(0x10);
            work = actor->work;
            work->pending = 1;
            actor->step++;
        case 1:
            func_0010C1B0(actor);
            func_00159540(actor);
            if (work->pending == 0) {
                actor->state++;
                actor->step = 0;
            }
            break;
        }
        break;
    case 1:
        switch (actor->step) {
        case 0: {
            void *events = actor->events;
            f32 frame;

            actor->events = work->events;
            frame = func_0010C130(actor, 3, 0);
            actor->events = events;
            EffectLoad(actor->command, actor, frame);
            if (actor->target != actor->index) {
                actor->angle = ANGLE(target->position.x - actor->position.x, target->position.z - actor->position.z);
            }
            actor->step++;
        }
        }
        break;
    case 2:
        switch (actor->step) {
        case 0:
            SET_MOTION_SHAPE(actor, work->motion, work->shape, work->events, 0.0f);
            actor->last = actor->end;
            actor->nextEvents = NULL;
            if (actor->target != actor->index) {
                actor->angle = ANGLE(target->position.x - actor->position.x, target->position.z - actor->position.z);
            }
            actor->step++;
        case 1:
            if (KeyListFind(actor, 3, 0)) {
                func_0015E058();
                actor->step++;
            }
            break;
        }
        break;
    case 3:
        break;
    case 4:
        BattleFree(work->motion);
        if (work->shape) {
            BattleFree(work->shape);
        }
        BattleFree(work->events);
        BattleFree(actor->work);
        SET_MOTION_SHAPE(actor, data->motions[0], data->shapes[0], data->events[0], 0.0f);
        actor->unkC0 = 1;
        actor->charge = data->skills[actor->skill].wait * 0.0001f;
        actor->goal = actor->position;
        func_0011A2C8(actor, 0x80);
        func_0011A400(actor->index);
        SoundSetVolume(0x7E, 0xFF, 0xF5);
        break;
    }
}
