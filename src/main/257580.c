#include "common.h"

extern s32 njCnkEasyMultiLightNum;

void njCnkSetEasyMultiLight(s32 value) {
    njCnkEasyMultiLightNum = value;
}

typedef struct {
    s32 unk0;
    f32 v1[3];
    f32 v2[3];
    s32 pad1C[3];
    f32 unk28;
    f32 unk2C;
} Light;

extern Light njCnkMultiLights[];

void njCnkSetEasyMultiLightColor(s32 i, f32 x, f32 y, f32 z) {
    s32 j;

    if (i == 0) {
        for (j = 1; j < 7; j++) {
            njCnkMultiLights[j].v1[0] = x;
            njCnkMultiLights[j].v1[1] = y;
            njCnkMultiLights[j].v1[2] = z;
        }
    } else {
        njCnkMultiLights[i].v1[0] = x;
        njCnkMultiLights[i].v1[1] = y;
        njCnkMultiLights[i].v1[2] = z;
    }
}
