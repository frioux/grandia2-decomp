/* The walking paths of a map: built into points a frame apart. */
#ifndef FIELD_MAPPATH_H
#define FIELD_MAPPATH_H

#include "common.h"

/* a path's points as the map has them */
typedef struct MapPathNode {
    f32 x;
    f32 y;
    f32 z;
    u8 type;            /* of the piece that ends here: MAP_PATH_* */
    u8 padD;
    s16 step;           /* how far to move a frame from here */
} MapPathNode;

#define MAP_PATH_POINTS 0       /* the nodes as they are */
#define MAP_PATH_LINEAR 1       /* evenly spaced; any other: along a spline */

/* the paths a map's scripts move things along: eight short and eight long */
typedef struct MapPathSmall {
    f32 x[64];
    f32 y[64];
    f32 z[64];
} MapPathSmall;

typedef struct MapPathBig {
    f32 x[0x220];
    f32 y[0x220];
    f32 z[0x220];
} MapPathBig;

typedef struct MapPathWork {
    f32 x[20];              /* the nodes of the path being built */
    f32 y[20];
    f32 z[20];
    f32 step[20];
    f32 type[20];
    f32 px[0x220];          /* its points */
    f32 py[0x220];
    f32 pz[0x220];
    MapPathSmall small[8];
    MapPathBig big[8];
    s16 smallUsed[8];
    s16 bigUsed[8];
} MapPathWork;

#endif
