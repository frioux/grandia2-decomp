#include "common.h"
#include "field_mapwall.h"

void NoteLogAdd(s32, s32);

void MapWallAdd(MapWall *wall) {
    if (mapWallList->count >= 0x100) {
        NoteLogAdd(0x80001, 0);
    } else {
        mapWallList->items[mapWallList->count++] = (s32)wall;
    }
}
