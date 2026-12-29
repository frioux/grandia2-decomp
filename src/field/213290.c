#include "common.h"
#include "field_camera.h"

extern s8 gCamTiltEnabled;
extern f32 gCamTiltFrames;
extern s32 gCamTiltMode;
extern s32 gCamPitchLow;
extern s32 gCamPitchHigh;

void CamTiltStep(CamPad *pad, FieldCamera *camera) {
    f32 rate = gCamTiltFrames;
    if (gCamTiltEnabled == 1) {
        s32 max = gCamPitchHigh;
        s32 min = gCamPitchLow;
        s32 mode = gCamTiltMode;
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
