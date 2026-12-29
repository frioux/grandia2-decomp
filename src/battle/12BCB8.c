#include "common.h"
#include "slots.h"

extern s32 btlStartMode;
extern s32 gSpecialBattle;
extern s32 envSkyTexList;

void EnvSkyRelease(void) {
    if (btlStartMode != 0 && gSpecialBattle < 0x65) {
        return;
    }
    if (envSkyTexList != 0) {
        (*(s32 (**)(s32 *))njReleaseTextureSlot)(&envSkyTexList);
    }
}
