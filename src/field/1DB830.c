#include "common.h"
#include "field_mapwall.h"

void func_00207828(s32, s32);

void MapWallListAdd(MapWall *wall) {
    if (D_00238DEC->count >= 0x100) {
        func_00207828(0x80001, 0);
    } else {
        D_00238DEC->items[D_00238DEC->count++] = (s32)wall;
    }
}
