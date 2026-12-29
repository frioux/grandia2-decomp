#include "common.h"

extern u8 gScreenDim[];

u8 *ScreenDimGet(void) {
    return gScreenDim;
}

extern u8 gScreenFade[];
extern u8 gScreenFadeExtra[];

u8 *ScreenFadeGetRecord(s32 arg0) {
    if (arg0 == 0) {
        return gScreenFade;
    }
    if (arg0 == 1) {
        return gScreenFadeExtra;
    }
    return 0;
}
