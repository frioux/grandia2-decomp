#include "common.h"
#include "field_mapwall.h"

extern s32 D_00246DDC;
extern s32 D_00246DD8;

/* Puts the empty list at `buffer` and returns the memory after it. */
void *MapWallListInit(void *buffer) {
    ((MapWallList *)buffer)->count = 0;
    D_00238DEC = buffer;
    return (u8 *)buffer + sizeof(MapWallList);
}

void MapWallListClear(void) {
    s32 start = D_00246DDC;

    D_00238DEC->count = 0;
    D_00246DD8 = start;
}
