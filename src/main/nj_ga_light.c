/* Ninja GA: parallel and point lights. */
#include "common.h"

extern void scePrintf(const char *format, ...);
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

s32 thStripEmitClipped(void) {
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
    scePrintf(STR_003FD210);
}

void njCnkSetGaMultiAmbient(f32 r, f32 g, f32 b) {
    njCnkGaMultiAmbientR = r;
    njCnkGaMultiAmbientG = g;
    njCnkGaMultiAmbientB = b;
}

void njCnkSetGaMultiExtraColorSwitch(s32 flag) {
    njCnkGaMultiExtraColorSwitch = flag;
}

void njCnkSetGaMultiExtraColor(f32 r, f32 g, f32 b) {
    njCnkGaMultiExtraColorR = r;
    njCnkGaMultiExtraColorG = g;
    njCnkGaMultiExtraColorB = b;
}

void func_0025DD50(s32 value) {
    thCnkForceDoubleSide = value;
}

void SpecSetExponent(u32 exponent) {
    SpecExponent = exponent % 5U;
}

void LightSetCalcThreshold(f32 value) {
    LightCalcThreshold = value;
}

/* the GA lights are numbered from 1 */
void njCnkSetGaMultiLightNum(s32 num) {
    njCnkGaMultiLightNum = num;
}

void njCnkSetGaMultiLightAlpha(s32 n, f32 alpha) {
    njCnkGaMultiLightAlphaTable[n - 1] = alpha;
}

void njCnkSetGaMultiLightColor(s32 n, f32 r, f32 g, f32 b) {
    njCnkGaMultiLightColorR[n - 1] = r;
    njCnkGaMultiLightColorG[n - 1] = g;
    njCnkGaMultiLightColorB[n - 1] = b;
}
