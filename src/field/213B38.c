#include "common.h"

extern s32 gCamTiltMode;

s32 CamTiltModeGet(void) {
    return gCamTiltMode;
}

void CamTiltModeSet(void) {
    gCamTiltMode = 1;
}
