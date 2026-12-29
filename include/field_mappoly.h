/* The polygons the map's collision is tested against. */
#ifndef FIELD_MAPPOLY_H
#define FIELD_MAPPOLY_H

#include "common.h"

typedef struct MapPolyVec {
    f32 x, y, z;
} MapPolyVec;

/* A triangle: a corner, its two edges from there, and the normal. */
typedef struct MapPoly {
    s32 kind;
    MapPolyVec p0;
    MapPolyVec e1;
    MapPolyVec e2;
    MapPolyVec n;
    f32 unk34;
    s32 pad38;
    s32 attr;
} MapPoly;

#endif
