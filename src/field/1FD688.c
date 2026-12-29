#include "common.h"

typedef struct MapWall MapWall;

typedef struct MapWallList {
    s32 count;
    MapWall *items[1024];
} MapWallList;
extern MapWallList *gFieldMapList;

s32 FieldMapListGet(s32 arg0) {
    if (arg0 < 0) {
    fail:
        return -1;
    }
    if (arg0 >= gFieldMapList->count) {
        goto fail;
    }
    return (s32)gFieldMapList->items[arg0];
}
