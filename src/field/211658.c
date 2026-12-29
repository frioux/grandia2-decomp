#include "common.h"
#include "field_camera.h"

extern f32 D_00248FBC;
extern f32 D_00248FC0;
extern f32 D_0024902C;
extern f32 D_00249030;

void CamScrSetClip(FieldCamera *camera, s32 axis, s32 value) {
    f32 v = CamScrArgFloat(value);

    if (value == CAM_SCR_KEEP) {
        return;
    }
    if (value == CAM_SCR_SAVESTART) {
        switch (axis) {
        case 1:
            camera->clipNear = D_00248FBC;
            break;
        case 2:
            camera->clipFar = D_00248FC0;
            break;
        }
    } else if (value == CAM_SCR_SAVEMAP) {
        switch (axis) {
        case 1:
            camera->clipNear = D_0024902C;
            break;
        case 2:
            camera->clipFar = D_00249030;
            break;
        }
    } else {
        switch (axis) {
        case 0:
            CamSetFov(camera, v);
            return;
        case 1:
            camera->clipNear = -v;
            break;
        case 2:
            camera->clipFar = -v;
            break;
        }
    }
}
