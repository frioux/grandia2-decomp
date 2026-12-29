#include "common.h"

extern f32 njCnkGaMultiLightVector[3];

void njCnkSetGaMultiLightVector(f32 x, f32 y, f32 z) {
    njCnkGaMultiLightVector[0] = x;
    njCnkGaMultiLightVector[1] = y;
    njCnkGaMultiLightVector[2] = z;
}
