#include "common.h"

extern f32 btlLightAmbient;
extern f32 D_001655F8;

void EnvLightBlendIntensity(f32 fparg0, f32 fparg1) {
    btlLightAmbient = (fparg0 * fparg1) + (D_001655F8 * (1.0f - fparg1));
}
