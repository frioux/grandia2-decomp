#include "common.h"

extern s32 btlScreenFxMode;
extern s32 btlScreenFxKind;
extern void FrameEffectBlurDraw(void);
extern void FrameEffectTestBlurDraw(void);
extern void BtlScreenFxDrawWave(void);
extern void FrameEffectSlideDraw(void);

void BtlScreenFxDraw(void) {
    switch (btlScreenFxMode) {
    case 0:
        break;
    case 1:
        FrameEffectBlurDraw();
        break;
    }
    switch (btlScreenFxKind) {
    case 1:
        FrameEffectTestBlurDraw();
        break;
    case 2:
        BtlScreenFxDrawWave();
        break;
    case 3:
        FrameEffectSlideDraw();
        break;
    }
}
