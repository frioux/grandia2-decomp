#include "common.h"

extern s32 *mapWallList;

s32 MapWallGetCount(void) {
    return *mapWallList;
}
