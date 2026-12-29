/* The map's walls: polygons in the ground plane, and the list of them. */
#ifndef FIELD_MAPWALL_H
#define FIELD_MAPWALL_H

#include "common.h"

typedef f32 FVECTOR[4] __attribute__((aligned(16)));

typedef struct MapWall {
    s32 count;
    f32 radius;
    union {
        s32 i;
        u16 h;
    } attr;
    s16 top;
    s16 bottom;
    f32 cx;
    f32 unk14;
    f32 cz;
    f32 unk1C;
    FVECTOR points[1];
} MapWall;

typedef struct MapWallList {
    s32 count;
    s32 items[0xFF];    /* MapWall pointers; integers for the code to match */
} MapWallList;

extern MapWallList *mapWallList;

#endif
