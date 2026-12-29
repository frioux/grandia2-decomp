#include "common.h"

extern void TitleHeapFree(s32);
extern s32 gMenuBackgroundUv;
extern s32 gMenuBackground;

void MenuBackgroundFree(void) {
    TitleHeapFree(gMenuBackgroundUv);
    TitleHeapFree(gMenuBackground);
}
