#include "common.h"

extern s32 MapEntranceFindById(s32);
extern s32 gFieldEntry;

s32 MapEntranceGetCurrent(void) {
    return MapEntranceFindById(gFieldEntry);
}
