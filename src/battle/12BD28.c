#include "common.h"
#include "battle.h"

extern f32 envSkyColor;
extern s32 envBackdropOverlayTex;
extern s32 envBackdropOverlayColor;
void EnvSkySetBrightness(f32 value) {
    envSkyColor = value;
}

void EnvSkySetOverlay(s32 a, s32 b) {
    envBackdropOverlayTex = a;
    envBackdropOverlayColor = b;
}
