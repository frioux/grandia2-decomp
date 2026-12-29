#include "common.h"

extern s32 thTexRelease(s32, s32);
extern s32 thTexListGetNum();
extern s32 thTexMemListGet();

s32 njReleaseTextureListNum(void) {
    return (thTexRelease(thTexListGetNum(), 0) != 0) ? (1) : (-1);
}

s32 njReleaseTextureNumG(void) {
    return (thTexRelease(thTexMemListGet(), 0) != 0) ? (1) : (-1);
}
