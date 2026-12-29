/* The walking paths of a map. */
#ifndef FIELD_MAPPATH_H
#define FIELD_MAPPATH_H

#include "common.h"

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
    f32 x[20];
    f32 y[20];
    f32 z[20];
    f32 e[20];
    f32 c[20];
    f32 px[0x220];
    f32 py[0x220];
    f32 pz[0x220];
    MapPathSmall small[8];
    MapPathBig big[8];
    s16 smallUsed[8];
    s16 bigUsed[8];
} MapPathWork;

#endif
