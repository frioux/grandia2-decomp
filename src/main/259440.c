#include "common.h"

extern u8 njTextureLoadStatus[];
extern s32 njCurrentTextureNum;
extern s32 *thTexListGetNum(s32);

u8 *njGetTextureLoadStatus(void) {
    return njTextureLoadStatus;
}

u32 njGetTextureNum(void) {
    s32 *p = thTexListGetNum(njCurrentTextureNum);

    if (p != 0) {
        return *p;
    }
    return -1;
}
