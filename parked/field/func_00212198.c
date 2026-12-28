/* score 170 - 1 instructions more than the disc, so the shape of the code differs */
#include "common.h"

typedef struct {
    f32 from;
    f32 to;
    s32 duration;
    s32 period;
    s32 mode;
    f32 distance;
    s32 unk18;
    s32 time;
    s32 wait;
    f32 offset;
} S212198;

f32 func_00212198(S212198 *tween) {
    f32 t;

    tween->time++;
    if (tween->time >= tween->duration) {
        tween->unk18 = 0;
        return tween->to;
    }
    tween->wait--;
    if (tween->wait <= 0) {
        t = (f32)tween->time / (f32)tween->duration;
        tween->wait = tween->period;
        switch (tween->mode) {
        case 0:
            tween->offset = tween->distance * t;
            break;
        case 1:
            tween->offset = tween->distance * (f32)((-(*(f32 (**)(f32))0x10192C)(t * 3.141592) + 1.0f) * 0.5);
            break;
        case 2:
            t = -(*(f32 (**)(f32))0x10192C)(t * 1.570796) + 1.0f;
            tween->offset = tween->distance * t;
            break;
        case 3:
            tween->offset = tween->distance * (*(f32 (**)(f32))0x101978)(t * 1.570796);
            break;
        }
    }
    return tween->offset + tween->from;
}
