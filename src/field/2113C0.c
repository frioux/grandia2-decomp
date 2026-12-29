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

extern s32 D_00248FEC;
extern s32 D_00248FF0;
extern s32 D_00248FB4;
extern s32 D_0024905C;
extern s32 D_00249060;
extern s32 D_00249024;

void CamScrSetTurn(FieldCamera *camera, s32 axis, s32 value) {
    f32 v = CamScrArgFloat(value);

    if (value == CAM_SCR_KEEP2) {
        return;
    }
    if (value == CAM_SCR_SAVESTART) {
        switch (axis) {
        case 0:
            camera->pitch = D_00248FEC;
            break;
        case 1:
            camera->yaw = D_00248FF0;
            break;
        case 2:
            camera->roll = D_00248FB4;
            break;
        }
    } else if (value == CAM_SCR_SAVEMAP) {
        switch (axis) {
        case 0:
            camera->pitch = D_0024905C;
            break;
        case 1:
            camera->yaw = D_00249060;
            break;
        case 2:
            camera->roll = D_00249024;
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
