#include "common.h"

extern s32 gFieldMapList;
extern s32 D_00247278;
extern s32 D_00247274;
extern s32 D_00247270;

s32 FieldArenaInit(s32 base) {
    s32 end;

    D_00247278 = base;
    D_00247274 = base;
    end = base + 0x238000;
    D_00247270 = end;
    gFieldMapList = end;
    return end + 0x640;
}
