#include "common.h"

extern s32 MapEntranceFindById(s32);
extern s32 D_0023949C;

s32 MapEntranceGetCurrent(void) {
    return MapEntranceFindById(D_0023949C);
}
