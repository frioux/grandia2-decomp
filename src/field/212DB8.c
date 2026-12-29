#include "common.h"
#include "field_camera.h"

extern s32 D_00249368;

FieldCamera *CamGet(void) {
    return &D_00239DB8;
}

void CamLockSet(s32 arg0, s32 arg1) {
    if (arg1 != 0) {
        D_00249368 |= 1 << arg0;
        return;
    }
    D_00249368 = (s32) (D_00249368 & (~(1 << arg0)));
}
