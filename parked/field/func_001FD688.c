/* score 120 */
#include "common.h"

typedef f32 FVECTOR[4] __attribute__((aligned(16)));

typedef struct MapWall {
    s32 count;
    f32 radius;
    union {
        s32 i;
        u16 h;
    } attr;
    s16 top;
    s16 bottom;
    f32 cx;
    f32 unk14;
    f32 cz;
    f32 unk1C;
    FVECTOR points[1];
} MapWall;

typedef struct MapWallList {
    s32 count;
    MapWall *items[1024];
} MapWallList;
extern MapWallList *gFieldMapList;
s32 FieldMapListGet(s32 arg0) {
    if (arg0 < 0) {
        return 0;
    }
    if (arg0 >= gFieldMapList->count) {
        return 0;
    }
    return (s32)gFieldMapList->items[arg0];
}
