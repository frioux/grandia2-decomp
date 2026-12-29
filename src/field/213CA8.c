#include "common.h"

extern s32 camScrState;
extern s32 D_00249318;
extern s32 camScrTable;

void CamScrStart(s32 arg0) {
    camScrState = 1;
    D_00249318 = arg0;
}

void CamScrSetTable(s32 arg0) {
    camScrTable = arg0;
}
