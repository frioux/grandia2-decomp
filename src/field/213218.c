#include "common.h"
#include "field_camera.h"

extern s32 gCamTurnPressureR;
extern s32 gCamTurnPressureL;

void CamPadTurnReset(void) {
    gCamTurnPressureR = 0;
    gCamTurnPressureL = 0;
}

void CamPadTilt(CamPad *pad, FieldCamera *camera) {
    s32 v = camera->pitch;

    if (pad->held & CAM_PAD_STICK) {
        if (pad->stickY >= 0x33) {
            v += 0xB6;
        }
        if (pad->stickY < -0x32) {
            v -= 0xB6;
        }
    }
    if (v < -0x8000) {
        v = -0x8000;
    }
    if (v > 0x8000) {
        v = 0x8000;
    }
    camera->pitch = v;
}
