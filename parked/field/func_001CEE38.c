/* score 125 */
#include "common.h"

typedef f32 FVECTOR[4];
typedef struct MapWall {
    s32 count;
    f32 radius;
    union  {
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
extern MapWallList *D_00239840;

s32 func_001CEE38(s32 arg0) {
    s16 temp_new;
    if (arg0 < 0) {
        return 0;
    }
    temp_new = D_00239840->count;
    if (arg0 >= temp_new) {
        return 0;
    }
    return (s32) D_00239840->items[arg0];
}
