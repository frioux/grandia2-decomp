#include "common.h"

typedef struct {
    s32 unk0;
    f32 v1[3];
    f32 v2[3];
    s32 pad1C[3];
    f32 unk28;
    f32 unk2C;
} Light;

extern Light njCnkMultiLights[];

void njCnkSetEasyMultiLightPoint(s32 i, f32 x, f32 y, f32 z) {
    s32 j;

    if (i == 0) {
        for (j = 2; j < 7; j++) {
            njCnkMultiLights[j].v2[0] = x;
            njCnkMultiLights[j].v2[1] = y;
            njCnkMultiLights[j].v2[2] = z;
        }
    } else {
        njCnkMultiLights[i].v2[0] = x;
        njCnkMultiLights[i].v2[1] = y;
        njCnkMultiLights[i].v2[2] = z;
    }
}
