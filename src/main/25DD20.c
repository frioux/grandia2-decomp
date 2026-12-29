#include "common.h"

extern s32 njCnkGaMultiExtraColorSwitch;
extern f32 njCnkGaMultiExtraColorR;
extern f32 njCnkGaMultiExtraColorG;
extern f32 njCnkGaMultiExtraColorB;

void njCnkSetGaMultiExtraColorSwitch(s32 value) {
    njCnkGaMultiExtraColorSwitch = value;
}

void njCnkSetGaMultiExtraColor(f32 fparg0, f32 fparg1, f32 fparg2) {
    njCnkGaMultiExtraColorR = fparg0;
    njCnkGaMultiExtraColorG = fparg1;
    njCnkGaMultiExtraColorB = fparg2;
}
