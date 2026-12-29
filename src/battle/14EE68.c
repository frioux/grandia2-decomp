#include "common.h"
#include "btl_actor.h"

extern s32 BtlUnitTurnToTarget(Actor *);
extern void BtlCmdMenuOpen(Actor *);

/* A party member's entrance: its third motion once, then the fourth over and over. */
void BtlChrStateCommand(Actor *actor) {
    MemberData *data = actor->data;

    switch (actor->state) {
    case 0:
        BtlUnitTurnToTarget(actor);
        if (actor->step == 0) {
            BtlCmdMenuOpen(actor);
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
