#include "common.h"
#include "field_camera.h"

void CamScrSaveCamera(s32 arg0) {
    FieldCamera *dst;

    switch (arg0) {
    case 0:
        dst = &D_248F98;
        break;
    case 1:
        dst = &D_249008;
        break;
    default:
        return;
    }
    dst->lookAt[0] = D_00239DB8.lookAt[0];
    dst->pitch = D_00239DB8.pitch;
    dst->lookAt[1] = D_00239DB8.lookAt[1];
    dst->yaw = D_00239DB8.yaw;
    dst->lookAt[2] = D_00239DB8.lookAt[2];
    dst->roll = D_00239DB8.roll;
    dst->dist = D_00239DB8.dist;
    dst->zoom = D_00239DB8.zoom;
    dst->clipNear = D_00239DB8.clipNear;
    dst->clipFar = D_00239DB8.clipFar;
}
