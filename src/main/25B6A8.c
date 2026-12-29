#include "common.h"

extern void thTexReleaseAll(void);
extern s32 thTexRelease(s32, s32);

void njReleaseTextureAll(void) {
    thTexReleaseAll();
}

s32 njReleaseTextureNum(s32 a) {
    return thTexRelease(a, 0) != 0 ? 1 : -1;
}
