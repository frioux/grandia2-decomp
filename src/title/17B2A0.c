#include "common.h"
#include "slots.h"

extern void CardStartMount(s32);
extern void CardShowMessage(s32);
extern void CardLoadResources();
extern void CardSetupText(s32);
extern void MenuBackgroundAlloc();
extern s32 gCardPort;
extern s32 gCardScreenPhase;

void CardScreenOpen(void) {
    gCardScreenPhase = 1;
    MenuBackgroundAlloc();
    CardLoadResources();
    CardSetupText(0);
    CardShowMessage(0);
    mcInit(0, 0, 0, 0);
    CardStartMount(gCardPort);
}

extern s8 gTitleFading;
extern s32 gTitleCursor;
extern u8 gTitleState;
extern void CardClosePort(s32 x);
extern s32 FadeBegin(s32 mode);

void CardScreenClose(void) {
    CardClosePort(gCardPort);
    if (gTitleFading != -1) {
        gTitleCursor = 1;
        gCardScreenPhase = 0;
        gTitleState = 6;
        FadeBegin(1);
    } else {
        gTitleState |= 0xF0;
    }
}
