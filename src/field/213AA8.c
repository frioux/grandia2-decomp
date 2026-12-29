#include "common.h"
#include "field_camera.h"

extern s8 gCamTiltEnabled;
extern f32 gCamTiltFrames;
extern s32 gCamTiltMode;

void CamZoomStep(FieldCamera *camera) {
    if (gCamTiltEnabled == 1) {
        f32 step = 0.3f / gCamTiltFrames;
        f32 low = 0.8f;
        f32 high = 1.0f;
        f32 zoom = camera->zoom;
        if (gCamTiltMode == 1) {
            zoom -= step;
            if (zoom < low) {
                zoom = low;
            }
        } else {
            zoom += step;
            if (high < zoom) {
                zoom = high;
            }
        }
        camera->zoom = zoom;
    }
}
