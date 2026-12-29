#include "common.h"
#include "field_mapwall.h"

MapWall *MapWallGet(s32 index) {
    if (index < 0) {
        return NULL;
    }
    if (index >= mapWallList->count) {
        return NULL;
    }
    return (MapWall *)mapWallList->items[index];
}
