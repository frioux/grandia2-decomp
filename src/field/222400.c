#include "common.h"

extern f32 gFogNear;
extern f32 gFogNearStep;
extern f32 gFogFar;
extern f32 gFogFarStep;

void FogGetRange(f32 *arg0, f32 *arg1, f32 *arg2, f32 *arg3) {
    *arg0 = gFogNear;
    *arg1 = gFogNearStep;
    *arg2 = gFogFar;
    *arg3 = gFogFarStep;
}
