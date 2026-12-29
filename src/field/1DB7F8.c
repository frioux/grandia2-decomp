#include "common.h"
#include "field_mapwall.h"

extern s32 D_00246DDC;
extern s32 D_00246DD8;

/* Puts the empty list at `buffer` and returns the memory after it. */
void *MapWallInit(void *buffer) {
    ((MapWallList *)buffer)->count = 0;
    mapWallList = buffer;
    return (u8 *)buffer + sizeof(MapWallList);
}

void MapWallClear(void) {
    s32 start = D_00246DDC;

    mapWallList->count = 0;
    D_00246DD8 = start;
}
