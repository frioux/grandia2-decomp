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
    dst->lookAt[0] = camField.lookAt[0];
    dst->pitch = camField.pitch;
    dst->lookAt[1] = camField.lookAt[1];
    dst->yaw = camField.yaw;
    dst->lookAt[2] = camField.lookAt[2];
    dst->roll = camField.roll;
    dst->dist = camField.dist;
    dst->zoom = camField.zoom;
    dst->clipNear = camField.clipNear;
    dst->clipFar = camField.clipFar;
}
