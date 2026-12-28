#include "common.h"

extern s32 camScrState;
extern s32 D_00249318;
extern s32 camScrTable;

void func_00213CA8(s32 arg0) {
    camScrState = 1;
    D_00249318 = arg0;
}

void func_00213CC0(s32 arg0) {
    camScrTable = arg0;
}
