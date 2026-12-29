#include "common.h"
#include "field_camera.h"

extern f32 gCamScrStartClipNear;
extern f32 gCamScrStartClipFar;
extern f32 gCamScrMapClipNear;
extern f32 gCamScrMapClipFar;

void CamScrSetClip(FieldCamera *camera, s32 axis, s32 value) {
    f32 v = CamScrArgFloat(value);

    if (value == CAM_SCR_KEEP) {
        return;
    }
    if (value == CAM_SCR_SAVESTART) {
        switch (axis) {
        case 1:
            camera->clipNear = gCamScrStartClipNear;
            break;
        case 2:
            camera->clipFar = gCamScrStartClipFar;
            break;
        }
    } else if (value == CAM_SCR_SAVEMAP) {
        switch (axis) {
        case 1:
            camera->clipNear = gCamScrMapClipNear;
            break;
        case 2:
            camera->clipFar = gCamScrMapClipFar;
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
