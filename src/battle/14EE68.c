#include "common.h"
#include "btl_actor.h"

extern s32 func_0010C1B0(Actor *);
extern void func_00139318(Actor *);

/* An enemy's entrance: its third motion once, then the fourth over and over. */
void func_0014EE68(Actor *actor) {
    EnemyData *data = actor->data;

    switch (actor->state) {
    case 0:
        func_0010C1B0(actor);
        if (actor->step == 0) {
            func_00139318(actor);
            actor->step++;
            SET_MOTION(actor, data->motions[2], data->events[2], 0.0f);
            actor->last = actor->end;
            actor->nextEvents = NULL;
        } else if (actor->frame == actor->last) {
            if (actor->motion == data->motions[2]) {
                SET_MOTION(actor, data->motions[3], data->events[3], 0.0f);
            }
        }
        break;
    }
}
