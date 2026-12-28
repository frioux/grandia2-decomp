#include "common.h"
#include "field_mapwall.h"

MapWall *MapWallGet(s32 index) {
    if (index < 0) {
        return NULL;
    }
    if (index >= D_00238DEC->count) {
        return NULL;
    }
    return (MapWall *)D_00238DEC->items[index];
}
