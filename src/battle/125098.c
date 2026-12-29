#include "common.h"
#include "battle.h"

typedef struct {
    s32 unk0[11];
} Rec2Cb;
extern Rec2Cb btlPointLightPositions[];
extern Rec2Cb *envShadowLightPosition;
void EnvShadowSetLightSlot(s32 i) {
    if (i < 0) {
        i = 0;
    }
    envShadowLightPosition = &btlPointLightPositions[i];
}
