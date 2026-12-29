#include "common.h"
#include "field_camera.h"

extern s8 D_002397FE;
extern f32 D_0023AEFC;
extern s32 D_0023AED4;

void CamZoomStep(FieldCamera *camera) {
    if (D_002397FE == 1) {
        f32 step = 0.3f / D_0023AEFC;
        f32 low = 0.8f;
        f32 high = 1.0f;
        f32 zoom = camera->zoom;
        if (D_0023AED4 == 1) {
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
