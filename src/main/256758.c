#include "common.h"

extern s32 movSizeCallback;
extern s32 movSizeCallbackArg;
extern s32 movPictureWidth;

void movSetSizeCallback(s32 unused, s32 a, s32 b) {
    movSizeCallback = a;
    movSizeCallbackArg = b;
    movPictureWidth = -1;
}
