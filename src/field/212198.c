#include "common.h"
#include "field_camera.h"
#pragma cc 991111-01


f32 CamScrInterpStep(CamScrInterp *tween) {
    f32 t;

    tween->count++;
    if (tween->count >= tween->total) {
        tween->active = 0;
        return tween->end;
    }
    tween->timer--;
    if (tween->timer <= 0) {
        t = (f32)tween->count / (f32)tween->total;
        tween->timer = tween->period;
        switch (tween->mode) {
        case 0:
            tween->cur = tween->delta * t;
            break;
        case 1:
            tween->cur = tween->delta * (f32)((-(*(f32 (**)(f32))0x10192C)(t * 3.141592) + 1.0f) * 0.5);
            break;
        case 2:
            t = -(*(f32 (**)(f32))0x10192C)(t * 1.570796) + 1.0f;
            tween->cur = tween->delta * t;
            break;
        case 3:
            tween->cur = tween->delta * (*(f32 (**)(f32))0x101978)(t * 1.570796);
            break;
        }
    }
    return tween->cur + tween->start;
}
