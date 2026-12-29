#include "common.h"

extern s32 gFieldScratchBase;
extern s32 gFieldScratchTop;
extern s32 gFieldScratchLimit;

s32 FieldScratchInit(s32 arg0) {
    gFieldScratchBase = arg0;
    gFieldScratchTop = arg0;
    gFieldScratchLimit = arg0 + 0x30000;
    return arg0 + 0x30000;
}

void FieldScratchReset(void) {
    gFieldScratchTop = gFieldScratchBase;
}
