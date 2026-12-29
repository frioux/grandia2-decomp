/* The list of walls (segments and cylinders) that the map's collision is tested against. */
#include "common.h"
#include "field_mapwall.h"

extern s32 gMapWallPoolBase;
extern s32 gMapWallPoolTop;
void NoteLogAdd(s32, s32);
extern s32 FldMemAlloc(s32);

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

void MapWallAdd(MapWall *wall) {
    if (mapWallList->count >= 0x100) {
        NoteLogAdd(0x80001, 0);
    } else {
        mapWallList->items[mapWallList->count++] = (s32)wall;
    }
}

s32 MapWallGetCount(void) {
    return mapWallList->count;
}

MapWall *MapWallGet(s32 index) {
    if (index < 0) {
        return NULL;
    }
    if (index >= mapWallList->count) {
        return NULL;
    }
    return (MapWall *)mapWallList->items[index];
}

s32 MapWallAllocChain(s32 arg0) {
    return FldMemAlloc(((arg0 * 3) + 5) * 4);
}

s32 MapWallAllocCylinder(void) {
    return FldMemAlloc(0x14);
}
