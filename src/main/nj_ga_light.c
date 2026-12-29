/* Ninja GA: parallel and point lights. */
#include "common.h"

extern char D_003FD210[];
extern void scePrintf(char *);
extern f32 njCnkGaMultiAmbientR;
extern f32 njCnkGaMultiAmbientG;
extern f32 njCnkGaMultiAmbientB;
extern s32 njCnkGaMultiExtraColorSwitch;
extern f32 njCnkGaMultiExtraColorR;
extern f32 njCnkGaMultiExtraColorG;
extern f32 njCnkGaMultiExtraColorB;
extern s32 thCnkForceDoubleSide;
extern u32 SpecExponent;
extern f32 LightCalcThreshold;
extern s32 njCnkGaMultiLightNum;
extern f32 njCnkGaMultiLightAlphaTable[];
extern f32 njCnkGaMultiLightColorR[];
extern f32 njCnkGaMultiLightColorG[];
extern f32 njCnkGaMultiLightColorB[];

void func_0025DC70(void) {
}

s32 func_0025DC78(void) {
    return 0;
}

s32 func_0025DC80(void) {
    return 0;
}

s32 func_0025DC88(void) {
    return 0;
}

s32 func_0025DC90(void) {
    return 0;
}

s32 func_0025DC98(void) {
    return 0;
}

s32 func_0025DCA0(void) {
    return 0;
}

s32 func_0025DCA8(void) {
    return 0;
}

s32 func_0025DCB0(void) {
    return 0;
}

s32 func_0025DCB8(void) {
    return 0;
}

s32 func_0025DCC0(void) {
    return 0;
}

s32 func_0025DCC8(void) {
    return 0;
}

s32 func_0025DCD0(void) {
    return 0;
}

s32 func_0025DCD8(void) {
    return 0;
}

s32 func_0025DCE0(void) {
    return 0;
}

s32 func_0025DCE8(void) {
    return 0;
}

void njCnkGaMultiVertexVN(void) {
    scePrintf(D_003FD210);
}

void njCnkSetGaMultiAmbient(f32 fparg0, f32 fparg1, f32 fparg2) {
    njCnkGaMultiAmbientR = fparg0;
    njCnkGaMultiAmbientG = fparg1;
    njCnkGaMultiAmbientB = fparg2;
}

void njCnkSetGaMultiExtraColorSwitch(s32 value) {
    njCnkGaMultiExtraColorSwitch = value;
}

void njCnkSetGaMultiExtraColor(f32 fparg0, f32 fparg1, f32 fparg2) {
    njCnkGaMultiExtraColorR = fparg0;
    njCnkGaMultiExtraColorG = fparg1;
    njCnkGaMultiExtraColorB = fparg2;
}

void func_0025DD50(s32 value) {
    thCnkForceDoubleSide = value;
}

void SpecSetExponent(u32 arg0) {
    SpecExponent = arg0 % 5U;
}

void LightSetCalcThreshold(f32 value) {
    LightCalcThreshold = value;
}

void njCnkSetGaMultiLightNum(s32 value) {
    njCnkGaMultiLightNum = value;
}

void njCnkSetGaMultiLightAlpha(s32 index, f32 value) {
    njCnkGaMultiLightAlphaTable[index - 1] = value;
}

void njCnkSetGaMultiLightColor(s32 index, f32 x, f32 y, f32 z) {
    njCnkGaMultiLightColorR[index - 1] = x;
    njCnkGaMultiLightColorG[index - 1] = y;
    njCnkGaMultiLightColorB[index - 1] = z;
}
