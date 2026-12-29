#include "common.h"
#include "field_camera.h"


void CamScrSetPos(FieldCamera *camera, s32 axis, s32 value) {
    f32 v;

    v = CamScrArgFloat(value);
    if (value != CAM_SCR_KEEP) {
        switch (axis) {
        case 0:
            camera->eye[0] = v;
            break;
        case 1:
            camera->eye[1] = v;
            break;
        case 2:
            camera->eye[2] = v;
            break;
        }
    }
}

extern s32 gCamScrStartPitch;
extern s32 gCamScrStartYaw;
extern s32 gCamScrStartRoll;
extern s32 gCamScrMapPitch;
extern s32 gCamScrMapYaw;
extern s32 gCamScrMapRoll;

void CamScrSetTurn(FieldCamera *camera, s32 axis, s32 value) {
    f32 v = CamScrArgFloat(value);

    if (value == CAM_SCR_KEEP2) {
        return;
    }
    if (value == CAM_SCR_SAVESTART) {
        switch (axis) {
        case 0:
            camera->pitch = gCamScrStartPitch;
            break;
        case 1:
            camera->yaw = gCamScrStartYaw;
            break;
        case 2:
            camera->roll = gCamScrStartRoll;
            break;
        }
    } else if (value == CAM_SCR_SAVEMAP) {
        switch (axis) {
        case 0:
            camera->pitch = gCamScrMapPitch;
            break;
        case 1:
            camera->yaw = gCamScrMapYaw;
            break;
        case 2:
            camera->roll = gCamScrMapRoll;
            break;
        }
    } else {
        switch (axis) {
        case 0:
            camera->pitch = (v * 65536.0) / 360.0;
            break;
        case 1:
            camera->yaw = (v * 65536.0) / 360.0;
            break;
        case 2:
            camera->roll = (v * 65536.0) / 360.0;
            break;
        }
    }
}
