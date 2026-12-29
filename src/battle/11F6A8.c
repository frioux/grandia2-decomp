#include "common.h"
#include "slots.h"

extern s32 fxHitRingTexList;
extern s32 fxHitFlashTexList;

void FxHitRelease(void) {
    njReleaseTexture(fxHitRingTexList);
    njReleaseTexture(fxHitFlashTexList);
}
