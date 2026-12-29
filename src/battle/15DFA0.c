#include "common.h"
#include "battle.h"
#include "btl_actor.h"

extern void *btlMagicCircleTextures;

void UnitEffectAssetsRelease(void) {
    mReleaseTexture(btlMagicCircleTextures);
}
