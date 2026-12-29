/* The lights of a field map, as the accessors and the object controls show them. */
#ifndef FIELD_LIGHT_H
#define FIELD_LIGHT_H

#include "common.h"

typedef struct FieldLight {
    s16 number;
    s8 kind;
    u8 flags; /* 1: on */
    f32 pos[3];
    f32 direction[3];
    f32 range[2];
    f32 ambient;
    f32 color[3];
    f32 spotAngle[2];
    f32 intensity[2]; /* diffuse, specular */
} FieldLight;

#endif
