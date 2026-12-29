#include "common.h"
#include "battle.h"

extern f32 envSkyColor[];

void EnvSkySetColor(f32 x, f32 y, f32 z) {
    envSkyColor[1] = x;
    envSkyColor[2] = y;
    envSkyColor[3] = z;
}
