#include "common.h"
#include "slots.h"

typedef struct {
    s32 index;
    u8 unk4[0x44];
    s32 kind;
    u8 unk4C[0x34];
    f32 x;
    s32 unk84;
    f32 z;
    u8 unk8C[0x34];
    s32 side;
    s32 unkC4;
    f32 gauge;
    u8 unkCC[0x188];
} Actor;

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
        if (actor->kind >= 0x40 && actor->index != pick->self->index) {
            dx = pick->self->x - actor->x;
            dz = pick->self->z - actor->z;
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
        if (actor->kind >= 0x40) {
            place = actor->gauge;
            if (actor->side != 2) {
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
