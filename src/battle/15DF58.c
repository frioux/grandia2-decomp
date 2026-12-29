#include "common.h"
#include "battle.h"
#include "btl_actor.h"

typedef struct {
    s32 unk0;
    u8 unk4[0x1C];
    s32 unk20;
    s32 unk24;
} Unk170910;

extern Unk170910 btlEffects;
extern s32 unitEffects[12];

void EffectInit(void) {
    s32 i;

    btlEffects.unk0 = 0;
    btlEffects.unk20 = 0;
    btlEffects.unk24 = 0;
    for (i = 11; i >= 0; i--) {
        unitEffects[11 - i] = 0;
    }
}
