#include "common.h"
#include "field_mapwall.h"

s32 MapWallListGetCount(void);
MapWall *MapWallGet(s32 index);
void func_001DCA38(f32 *shape, s32 arg1, f32 r);
void func_001DCCB8(f32 *shape, s32 arg1, f32 r);

void func_001DCD40(s32 arg0, f32 r) {
    s32 count = MapWallListGetCount();
    s32 i;

    for (i = 0; i < count; i++) {
        MapWall *wall = MapWallGet(i);

        if (wall->count == 1) {
            func_001DCA38(&wall->radius, arg0, r);
        } else if (wall->count == 2) {
            func_001DCCB8(&wall->radius, arg0, r);
        }
    }
}
