#include "common.h"
#include "btl_actor.h"
#include "slots.h"

typedef struct {
    Actor *self;
    s32 first;
    s32 second;
} Pick;

extern Actor btlUnits[];

void AiPickNearestTwo(Pick *pick, s32 from, s32 to) {
    f32 best[2];
    Actor *actor;
    f32 distance;
    f32 dx;
    f32 dz;
    s32 i;

    best[0] = best[1] = 999999.875f;
    i = from;
    actor = &btlUnits[i];
    for (i = from; i < to; i++, actor++) {
        if (actor->life >= 0x40 && actor->index != pick->self->index) {
            dx = pick->self->position.x - actor->position.x;
            dz = pick->self->position.z - actor->position.z;
            distance = njSqrt(dx * dx + dz * dz);
            if (distance < best[0]) {
                best[1] = best[0];
                best[0] = distance;
                pick->second = pick->first;
                pick->first = i;
            } else if (distance < best[1]) {
                best[1] = distance;
                pick->second = i;
            }
        }
    }
}

/* The two units furthest behind on the turn gauge. */
void TurnGaugeFindRearmost(Pick *pick, s32 from, s32 to) {
    f32 best[2];
    Actor *actor;
    f32 place;
    s32 i;
    best[0] = (best[1] = 999999.875f);
    for (i = from, actor = &btlUnits[i]; i < to; i++, actor++) {
        if (actor->life >= 0x40) {
            place = actor->charge;
            if (actor->unkC0 != 2) {
                place += 1.0f;
            }
            if (place < best[0]) {
                best[1] = best[0];
                best[0] = place;
                pick->second = pick->first;
                pick->first = i;
            } else
                if (place < best[1]) {
                pick->second = i;
                best[1] = place;
            }
        }
    }
}
