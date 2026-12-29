#include "common.h"

extern f32 btlLightAmbient;
extern f32 envStageAmbient;

void EnvLightBlendIntensity(f32 fparg0, f32 fparg1) {
    btlLightAmbient = (fparg0 * fparg1) + (envStageAmbient * (1.0f - fparg1));
}
