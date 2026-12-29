#include "common.h"

extern u32 njCnkAmbientColor;
extern f32 njCnkAmbientR;
extern f32 njCnkAmbientG;
extern f32 njCnkAmbientB;
extern u32 njCnkSpecularColor;
extern f32 njCnkSpecularR;
extern f32 njCnkSpecularG;
extern f32 njCnkSpecularB;

void njCnkSetAmbient(u32 c) {
    njCnkAmbientColor = c;
    njCnkAmbientR = (s32)((c >> 16) & 0xFF) * 0.00392157f;
    njCnkAmbientG = (s32)((c & 0xFF00) >> 8) * 0.00392157f;
    njCnkAmbientB = (s32)(c & 0xFF) * 0.00392157f;
}

void njCnkSetSpecular(u32 c) {
    njCnkSpecularColor = c;
    njCnkSpecularR = (s32)((c >> 16) & 0xFF) * 0.00392157f;
    njCnkSpecularG = (s32)((c & 0xFF00) >> 8) * 0.00392157f;
    njCnkSpecularB = (s32)(c & 0xFF) * 0.00392157f;
}
