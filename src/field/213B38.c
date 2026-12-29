#include "common.h"

extern s32 D_0023AED4;

s32 CamTiltModeGet(void) {
    return D_0023AED4;
}

void CamTiltModeSet(void) {
    D_0023AED4 = 1;
}
