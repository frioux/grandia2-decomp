#include "common.h"

extern f32 njCnkSimpleMultiLightVecX;
extern f32 njCnkSimpleMultiLightVecY;
extern f32 njCnkSimpleMultiLightVecZ;

void njCnkSetSimpleMultiLightVector(f32 fparg0, f32 fparg1, f32 fparg2) {
    njCnkSimpleMultiLightVecX = fparg0;
    njCnkSimpleMultiLightVecY = fparg1;
    njCnkSimpleMultiLightVecZ = fparg2;
}
