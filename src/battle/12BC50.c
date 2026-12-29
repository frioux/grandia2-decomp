#include "common.h"

extern f32 envSkyHorizon;
extern f32 envSkyColor[];
extern s32 envBackdropOverlayTex;
extern s32 envBackdropOverlayColor;
extern f32 envSkyFrames[];

void EnvSkyInit(void) {
    f32 v = (1.0f - envSkyHorizon) * 512.0f;

    envSkyColor[0] = 1.0f;
    envSkyColor[3] = 1.0f;
    envSkyColor[2] = 1.0f;
    envSkyColor[1] = 1.0f;
    envBackdropOverlayTex = 0;
    envBackdropOverlayColor = 0;
    envSkyFrames[11] = v;
    envSkyFrames[19] = v - 510.0f;
}
