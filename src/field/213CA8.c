#include "common.h"

extern s32 camScrState;
extern s32 gCamScrStartId;
extern s32 camScrTable;

void CamScrStart(s32 arg0) {
    camScrState = 1;
    gCamScrStartId = arg0;
}

void CamScrSetTable(s32 arg0) {
    camScrTable = arg0;
}
