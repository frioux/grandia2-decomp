#include "common.h"
#include "slots.h"

typedef struct {
    s32 unk0;
    f32 unk4;
    s32 unk8;
    s32 unkC;
    s32 unk10;
} S249298;

extern S249298 gCamScaledScreen;
extern f32 D_00239E14;

void CamSetScreenScaled(S249298 *src, f32 scale) {
    gCamScaledScreen = *src;
    D_00239E14 = scale;
    gCamScaledScreen.unk4 *= scale;
    (*(void (**)(S249298 *))njSetScreenSlot)(&gCamScaledScreen);
}
