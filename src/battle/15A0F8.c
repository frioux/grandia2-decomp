#include "common.h"
#include "slots.h"

typedef struct {
    u8 unk0[0x48];
    s32 state;
    u8 unk4C[0x34];
    f32 x;
    f32 y;
    f32 z;
    u8 unk8C[0x254 - 0x8C];
} Unit;
typedef struct {
    s32 unk0;
    s32 first;
    s32 second;
} Choice;
extern Unit btlUnits[];

void AiFindByCrowding(Choice *choice, s32 start, s32 end, s32 ascending) {
    Unit *unit = &btlUnits[start];
    Unit *other;
    f32 best[2];
    f32 count;
    f32 dx;
    f32 dz;
    s32 i;
    s32 j;

    best[1] = !ascending ? -1.0f : 13.0f;
    best[0] = best[1];
    for (i = start; i < end; i++, unit++) {
        if (unit->state >= 0x40) {
            count = syRand() * (1.0f / 32768.0f) * 0.5f;
            for (other = &btlUnits[start], j = start; j < end; j++, other++) {
                if (other->state >= 0x40) {
                    dx = unit->x - other->x;
                    dz = unit->z - other->z;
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
