#include "common.h"
#include "btl_actor.h"
#include "slots.h"

typedef struct {
    Actor *self;
    s32 first;
    s32 second;
    s32 chosen;
} Pick;

extern Actor btlUnits[];

/* Any one of the units whose status under `mask` is `value`. */
void AiPickByAilment(Pick *pick, s32 from, s32 to, u32 mask, s32 value) {
    f32 roll = syRand() * (1.0f / 32768.0f);
    s32 count = 0;
    f32 step;
    Actor *actor;
    s32 i;

    for (i = from, actor = &btlUnits[i]; i < to; i++, actor++) {
        if (actor->life >= 0x40 && (actor->status & mask) == value) {
            count++;
        }
    }
    if (count != 0) {
        step = 1.0f / count;
        for (i = from, actor = &btlUnits[i]; i < to - 1; i++, actor++) {
            if (actor->life >= 0x40 && (actor->status & mask) == value) {
                roll -= step;
                if (roll <= 0.0f) {
                    break;
                }
            }
        }
        pick->first = pick->second = pick->chosen = i;
    }
}
