#include "common.h"

extern s32 gFieldMapList;
extern s32 D_00247278;
extern s32 D_00247274;
extern s32 D_00247270;

s32 FieldArenaInit(s32 arg0) {
    s32 temp_v1;
    temp_v1 = arg0 + 0x238000;
    D_00247278 = (D_00247274 = arg0);
    D_00247270 = temp_v1;
    gFieldMapList = temp_v1;
    return temp_v1 + 0x640;
}
