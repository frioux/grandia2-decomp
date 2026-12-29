#include "common.h"
#include "slots.h"

extern s32 gFogOn;
extern u8 gScreenDim[];
extern u8 gScreenFade[];
extern u8 gScreenFadeExtra[];
extern void ScreenFadeDraw(u8 *);
extern void WipeUpdate(void);

void ScreenFadeDrawAll(void) {
    if (gFogOn != 0) {
        njFogEnable();
    } else {
        njFogDisable();
    }
    if (gFogOn != 0) {
        njFogDisable();
    }
    ScreenFadeDraw(gScreenFade);
    ScreenFadeDraw(gScreenFadeExtra);
    ScreenFadeDraw(gScreenDim);
    WipeUpdate();
    if (gFogOn != 0) {
        njFogEnable();
    }
}
