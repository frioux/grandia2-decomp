#include "common.h"
#include "btl_actor.h"
#include "slots.h"

typedef struct {
    s32 unk0;
    s32 first;
    s32 second;
} Choice;
extern Actor btlUnits[];

void AiFindByCrowding(Choice *choice, s32 start, s32 end, s32 ascending) {
    Actor *unit = &btlUnits[start];
    Actor *other;
    f32 best[2];
    f32 count;
    f32 dx;
    f32 dz;
    s32 i;
    s32 j;

    best[1] = !ascending ? -1.0f : 13.0f;
    best[0] = best[1];
    for (i = start; i < end; i++, unit++) {
        if (unit->life >= 0x40) {
            count = syRand() * (1.0f / 32768.0f) * 0.5f;
            for (other = &btlUnits[start], j = start; j < end; j++, other++) {
                if (other->life >= 0x40) {
                    dx = unit->position.x - other->position.x;
                    dz = unit->position.z - other->position.z;
                    if (njSqrt(dx * dx + dz * dz) < 400.0f) {
                        count += 1.0f;
                    }
                }
            }
            if (!ascending ? best[0] < count : count < best[0]) {
                best[1] = best[0];
                best[0] = count;
                choice->second = choice->first;
                choice->first = i;
            } else if (!ascending ? best[1] < count : count < best[1]) {
                best[1] = count;
                choice->second = i;
            }
        }
    }
}
