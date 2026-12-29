#include "common.h"

extern s32 gFieldMapList;
extern s32 gFieldArenaBase;
extern s32 gFieldArenaTop;
extern s32 gFieldArenaEnd;

s32 FieldArenaInit(s32 base) {
    s32 end;

    gFieldArenaBase = base;
    gFieldArenaTop = base;
    end = base + 0x238000;
    gFieldArenaEnd = end;
    gFieldMapList = end;
    return end + 0x640;
}
