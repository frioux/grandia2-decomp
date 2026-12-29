#include "common.h"
#include "field_mapwall.h"

s32 MapWallGetCount(void);
MapWall *MapWallGet(s32 index);
void MapWallSlideCylinder(f32 *shape, s32 arg1, f32 r);
void MapWallSlideSegment(f32 *shape, s32 arg1, f32 r);

void MapWallSlide(s32 arg0, f32 r) {
    s32 count = MapWallGetCount();
    s32 i;

    for (i = 0; i < count; i++) {
        MapWall *wall = MapWallGet(i);

        if (wall->count == 1) {
            MapWallSlideCylinder(&wall->radius, arg0, r);
        } else if (wall->count == 2) {
            MapWallSlideSegment(&wall->radius, arg0, r);
        }
    }
}
