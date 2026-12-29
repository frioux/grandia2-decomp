#include "common.h"

extern u8 gScreenDim[];

u8 *ScreenDimGet(void) {
    return gScreenDim;
}

extern u8 gScreenFade[];
extern u8 D_0023B280[];

u8 *ScreenFadeGetRecord(s32 arg0) {
    if (arg0 == 0) {
        return gScreenFade;
    }
    if (arg0 == 1) {
        return D_0023B280;
    }
    return 0;
}
