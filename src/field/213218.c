#include "common.h"
#include "field_camera.h"

extern s32 D_00249310;
extern s32 D_0024930C;

void CamPadTurnReset(void) {
    D_00249310 = 0;
    D_0024930C = 0;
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
