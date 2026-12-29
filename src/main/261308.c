#include "common.h"

extern u32 njCnkDiffuseColor;
extern f32 njCnkDiffuseAlpha, njCnkDiffuseR, njCnkDiffuseG, njCnkDiffuseB;

void njCnkSetDiffuse(u32 c) {
    njCnkDiffuseColor = c;
    njCnkDiffuseAlpha = (s32)(c >> 25) * (1.0f / 128.0f);
    njCnkDiffuseR = (s32)((c >> 16) & 0xFF) * 0.00392157f;
    njCnkDiffuseG = (s32)((c & 0xFF00) >> 8) * 0.00392157f;
    njCnkDiffuseB = (s32)(c & 0xFF) * 0.00392157f;
}
