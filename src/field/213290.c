#include "common.h"
#include "field_camera.h"

extern s8 D_002397FE;
extern f32 D_0023AEFC;
extern s32 D_0023AED4;
extern s32 D_0024931C;
extern s32 D_00249320;

void CamTiltStep(CamPad *pad, FieldCamera *camera) {
    f32 rate = D_0023AEFC;
    if (D_002397FE == 1) {
        s32 max = D_00249320;
        s32 min = D_0024931C;
        s32 mode = D_0023AED4;
        s32 step = (max - min) / rate;
        s32 v = camera->pitch;
        s32 d;
        if (mode == 1) {
            d = max - v;
            v += (d > 0) * step;
            if (max < v) {
                v = max;
            }
        } else {
            d = v - min;
            if (d > 0) {
                v -= step;
            }
            if (v < min) {
                v = min;
            }
        }
        camera->pitch = v;
    }
}
