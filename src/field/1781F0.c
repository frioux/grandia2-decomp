#include "common.h"

typedef struct {
    f32 x;
    f32 y;
    f32 z;
} Vec;

typedef struct {
    u8 pad0[0x10];
    Vec position;
} Target;

void func_001781F0(Target *target, f32 *source) {
    target->position.x = *source++;
    target->position.y = *source;
    target->position.z = source[1];
}

void func_00178210(Target *target, f32 *out) {
    *out++ = target->position.x;
    *out = target->position.y;
    out[1] = target->position.z;
}
