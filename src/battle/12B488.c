#include "common.h"
#include "battle.h"
#include "slots.h"
#include "btl_actor.h"

extern void EnvSkyRelease();
extern s32 btlStartMode;
extern s32 gSpecialBattle;
extern s32 D_16D91C;
extern s32 envStage;

void EnvStageRelease(void) {
    if ((btlStartMode == 0) || (gSpecialBattle >= 0x65)) {
        (*(s32 (**)(s32 *))njReleaseTextureSlot)(&D_16D91C);
    }
    EnvSkyRelease();
}

void EnvStageSetFlags(s32 value) {
    envStage = value;
}
