#include "common.h"
#include "field_mapwall.h"

extern s32 gMapWallPoolBase;
extern s32 gMapWallPoolTop;

/* Puts the empty list at `buffer` and returns the memory after it. */
void *MapWallInit(void *buffer) {
    ((MapWallList *)buffer)->count = 0;
    mapWallList = buffer;
    return (u8 *)buffer + sizeof(MapWallList);
}

void MapWallClear(void) {
    s32 start = gMapWallPoolBase;

    mapWallList->count = 0;
    gMapWallPoolTop = start;
}
