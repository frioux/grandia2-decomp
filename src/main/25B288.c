#include "common.h"

extern s32 njDrawFlags;

void njQuadTextureEnd(void) {
    njDrawFlags &= 0xFFFFFFFE;
}
