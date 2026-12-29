/* The map's walls: polygons in the ground plane, and the list of them. */
#ifndef FIELD_MAPWALL_H
#define FIELD_MAPWALL_H

#include "common.h"

typedef struct MapWallPoint {
    f32 x, y, z;
} MapWallPoint;

/* a run of walls from point to point, and the circle around them */
typedef struct MapWallChain {
    s32 count;              /* of points */
    f32 x;
    f32 z;
    f32 reach;
    MapWallPoint points[1];
} MapWallChain;

/* a round wall */
typedef struct MapWallCircle {
    f32 x, y, z;
    f32 radius;
} MapWallCircle;

#define MAP_WALL_CHAIN 1
#define MAP_WALL_CIRCLE 2

typedef struct MapWall {
    s32 kind;               /* MAP_WALL_* */
    union {
        MapWallChain chain;
        MapWallCircle circle;
    } shape;
} MapWall;

/* one side of a chain that a move comes near */
typedef struct MapBorderSide {
    MapWallPoint *p0;
    MapWallPoint *p1;
    f32 dx;                 /* the direction from p0 to p1 */
    f32 dz;
    f32 len;
} MapBorderSide;

typedef struct MapBorderHit {
    s32 kind;               /* MAP_WALL_CHAIN: a side, MAP_WALL_CIRCLE */
    f32 dist;               /* to a side */
    union {
        MapBorderSide side;
        MapWallCircle circle;
    } shape;
} MapBorderHit;

/* the walls near a move, gathered for it */
typedef struct MapBorderHitList {
    s32 count;
    MapBorderHit items[1];
} MapBorderHitList;

extern MapBorderHitList *mapBorderHitList;

typedef struct MapWallList {
    s32 count;
    s32 items[0xFF];    /* MapWall pointers; integers for the code to match */
} MapWallList;

extern MapWallList *mapWallList;

#endif
