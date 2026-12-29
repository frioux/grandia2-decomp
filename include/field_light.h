/* The lights of a field map, as the accessors and the object controls show them. */
#ifndef FIELD_LIGHT_H
#define FIELD_LIGHT_H

#include "common.h"

typedef struct FieldLight {
    u8 pad0[3];
    u8 flags; /* 1: on */
    f32 pos[3];
    f32 direction[3];
    f32 range[2];
    u8 pad24[4];
    f32 color[3];
    f32 spotAngle[2];
    f32 intensity[2];
} FieldLight;

#endif
