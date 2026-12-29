#include "common.h"
#include "battle.h"
#include "btl_actor.h"

extern s32 btlEffects[];

void EffectAdvanceStep(void) {
    btlEffects[2]++;
}
