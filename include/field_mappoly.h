/* The polygons the map's collision is tested against. */
#ifndef FIELD_MAPPOLY_H
#define FIELD_MAPPOLY_H

#include "common.h"

typedef struct MapPolyVec {
    f32 x, y, z;
} MapPolyVec;

/* MapPoly.kind, as MapPolyResolve sorts them */
#define MAP_POLY_FLOOR 0    /* level enough to stand on */
#define MAP_POLY_STEP 1     /* steep, but low enough to step over */
#define MAP_POLY_WALL 2

/* A triangle: a corner, its two edges from there, and the normal. */
typedef struct MapPoly {
    s32 kind;
    MapPolyVec p0;
    MapPolyVec e1;
    MapPolyVec e2;
    MapPolyVec n;
    f32 unk34;          /* 30 in a model's polygons; no reader found */
    s32 pad38;
    s32 owner;          /* the model node or event area it was made from */
} MapPoly;

/* the polygons near a move, gathered for it */
typedef struct MapPolyList {
    s32 count;
    MapPoly items[1];
} MapPolyList;

extern MapPolyList *gMapPolyList;

#endif
