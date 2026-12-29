#include "common.h"
#include "battle.h"

extern void *btlMagicCircleTextures;

void UnitEffectAssetsRelease(void) {
    mReleaseTexture(btlMagicCircleTextures);
}
