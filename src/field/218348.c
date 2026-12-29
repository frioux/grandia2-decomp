#include "common.h"

extern f32 gLightSpecThreshold;
extern f32 gLightSpecThresholdY;
extern f32 gLightSpecThresholdZ;

void LightGetSpecThreshold(f32 *arg0, f32 *arg1, f32 *arg2) {
    if (arg0 != 0) {
        *arg0 = gLightSpecThreshold;
    }
    if (arg1 != 0) {
        *arg1 = gLightSpecThresholdY;
    }
    if (arg2 != 0) {
        *arg2 = gLightSpecThresholdZ;
    }
}
