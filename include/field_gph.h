/* The field's models and their parts. */
#ifndef FIELD_GPH_H
#define FIELD_GPH_H

#include "common.h"

typedef struct {
    u8 pad0[0x18];
    s32 angle[3];
} Turned18;

typedef struct {
    u8 pad0[0x32];
    u16 flags;
    u8 pad34[4];
    s16 motion;
    u8 pad3A[6];
    f32 frame;
} Animated;

typedef s32 IVECTOR[3];

#endif
