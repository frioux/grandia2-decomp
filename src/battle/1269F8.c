#include "common.h"
#include "battle.h"
#include "btl_actor.h"

extern f32 btlCameraShake[];

void BtlCamShakeSetMoviePos(f32 x, f32 y) {
    btlCameraShake[9] = x;
    btlCameraShake[10] = y;
}
