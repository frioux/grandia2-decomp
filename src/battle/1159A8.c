#include "common.h"
#include "battle.h"

extern u8 btlScreenFxTexList[];
extern s32 btlScreenFxMode;
extern s32 btlScreenEffectFade;
extern void BattleFree(s32);

void BtlScreenFxStop(void) {
    mReleaseTexture(btlScreenFxTexList);
    btlScreenFxMode = 0;
    BattleFree(btlScreenEffectFade);
}
