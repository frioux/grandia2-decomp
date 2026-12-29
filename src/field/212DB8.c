#include "common.h"
#include "field_camera.h"

extern s32 gCamLockFlags;

FieldCamera *CamGet(void) {
    return &camField;
}

void CamLockSet(s32 arg0, s32 arg1) {
    if (arg1 != 0) {
        gCamLockFlags |= 1 << arg0;
        return;
    }
    gCamLockFlags = (s32) (gCamLockFlags & (~(1 << arg0)));
}
