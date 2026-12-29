#include "common.h"
#include "slots.h"

extern s32 btlDropCoinTextures;
extern s32 btlDropCoinTexturesKind1;

void BtlDropModelsRelease(void) {
    njReleaseTexture(btlDropCoinTextures);
    njReleaseTexture(btlDropCoinTexturesKind1);
}
