#include "common.h"
#include "btl_actor.h"

extern void func_0012D148(Actor *);
extern void func_0010C1B0(Actor *);
extern void func_0011A2C8(void *object, s32 command);

void func_001588C8(Actor *actor) {
    MemberData *data = actor->data;
    Skill *skill;

    switch (actor->step) {
    case 0:
        if (actor->motion != data->motions[0]) {
            SET_MOTION_SHAPE(actor, data->motions[0], data->shapes[0], data->events[0], 0.0f);
        }
        skill = &data->skills[actor->skill];
        actor->rate = 1.0f / skill->time;
        if (skill->keep == 0) {
            SET_MOTION_SHAPE(actor, data->motions[2], data->shapes[2], data->events[2], 0.0f);
            func_0012D148(actor);
        }
        actor->step++;
    case 1:
        func_0010C1B0(actor);
        if (actor->charge <= 0.0f) {
            actor->rate = 0.0f;
            actor->charge = 0.0f;
            func_0011A2C8(actor, 0xA5);
        }
        break;
    }
}
