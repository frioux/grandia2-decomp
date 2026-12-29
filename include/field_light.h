/*
 * The lights of a field map, as far as the accessors and the object controls
 * show them. The unk members are vectors and pairs of unknown meaning.
 */
#ifndef FIELD_LIGHT_H
#define FIELD_LIGHT_H

#include "common.h"

typedef struct FieldLight {
    u8 pad0[3];
    u8 flags;       /* 1: on */
    f32 pos[3];
    f32 unk10[3];
    f32 unk1C[2];
    u8 pad24[4];
    f32 color[3];
    f32 unk34[2];
    f32 unk3C[2];
} FieldLight;

#endif
