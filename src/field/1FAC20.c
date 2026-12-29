#include "common.h"

void func_001FAC20(void) {
}

typedef struct {
    f32 x;
    f32 y;
    f32 z;
} Vec;

typedef struct {
    u8 pad0[0x10];
    Vec position;
} Target;

void LightSetDirectionState(Target *target, f32 *source) {
    target->position.x = *source++;
    target->position.y = *source;
    target->position.z = source[1];
}
