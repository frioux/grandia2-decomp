#include "common.h"
#include "field_camera.h"
#include "slots.h"

extern u8 gCamFieldEye[];
extern u8 D_00239DC8[];
extern f32 gCamScreenWidth;

u8 *CamGetEye(void) {
    return gCamFieldEye;
}

u8 *func_00212E88(void) {
    return D_00239DC8;
}

void CamPadZoom(CamPad *pad, FieldCamera *camera) {
    f32 dist;
    f32 dist2;
    s16 stick;

    if (pad->held & CAM_PAD_STICK) {
        stick = pad->stickX;
        if (stick >= 0x33) {
            dist = camera->dist;
            camera->dist = dist + (dist * 0.02f);
        }
        if (stick < -0x32) {
            dist2 = camera->dist;
            camera->dist = dist2 - (dist2 * 0.02f);
        }
    }
}

f32 CamFovDistance(s32 arg0) {
    f32 temp_f20;

    temp_f20 = gCamScreenWidth * 0.5f;
    return temp_f20 * njTan(0x4000 - (arg0 >> 1));
}
