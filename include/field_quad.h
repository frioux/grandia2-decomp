/* A picture on the screen as the mini games' tables have them. */
#ifndef FIELD_QUAD_H
#define FIELD_QUAD_H

#include "common.h"

typedef struct {
    f32 x;
    f32 y;
    f32 z;
    f32 w;
    f32 h;
    f32 u0; /* its part of the texture */
    f32 v0;
    f32 u1;
    f32 v1;
    s32 color;
} FieldQuad;

#endif
