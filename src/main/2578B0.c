#include "common.h"

extern f32 njCnkEasyMultiLightVecX;
extern f32 njCnkEasyMultiLightVecY;
extern f32 njCnkEasyMultiLightVecZ;

void njCnkSetEasyMultiLightVector(f32 fparg0, f32 fparg1, f32 fparg2) {
    njCnkEasyMultiLightVecX = fparg0;
    njCnkEasyMultiLightVecY = fparg1;
    njCnkEasyMultiLightVecZ = fparg2;
}
