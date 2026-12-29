#include "common.h"

extern s32 movAbortRequest;
extern s32 movHalfWidth;
extern s32 movHalfHeight;
extern f32 movPosX;
extern f32 movPosY;
extern s32 movDispDirty;
extern f32 movWidth;
extern f32 movHeight;
extern f32 movDepth;
extern s32 movVisible;
extern s32 movPauseRequest;
extern s32 movWithSound;
extern s32 movTextureBase;
extern s32 movPlayStep;
extern s32 movFrameCount;
extern s32 movReadLeft;
extern s32 movRemain;
extern s32 movStarted;
extern s32 D_00401A10;
extern s32 D_00401A14;
extern s32 D_00401A18;
extern s32 movResult;
extern s32 movStallCount;
extern s32 movReadState;
extern s32 movReadSectors;
extern s32 movDataSize;
extern s32 D_00401A30;
extern char movFileName[];
extern char *strcpy(char *, const char *);
/* G: 8 */

void movRequestAbort(void) {
    movAbortRequest = 1;
}

void movSetScreenSize(s32 arg0, s32 arg1) {
    movHalfWidth = arg0 >> 1;
    movHalfHeight = arg1 >> 1;
}

void movPlayerSetPosition(f32 fparg0, f32 fparg1) {
    movPosX = fparg0;
    movPosY = fparg1;
    movDispDirty = 1;
}

void movPlayerSetSize(f32 fparg0, f32 fparg1) {
    movWidth = fparg0;
    movHeight = fparg1;
    movDispDirty = 1;
}

void movPlayerSetDepth(f32 fparg0) {
    movDepth = fparg0;
    movDispDirty = 1;
}

void movPlayerSetVisible(s32 arg0) {
    movVisible = arg0;
}

void movSetPause(s32 arg0) {
    movPauseRequest = arg0 + 1;
}

s32 movPlay(const char *name, s32 a, s32 b) {
    movWithSound = a;
    movTextureBase = b;
    movPlayStep = 1;
    movDataSize = 0;
    movStarted = 0;
    D_00401A10 = 0;
    D_00401A14 = 0;
    D_00401A18 = 0;
    movFrameCount = 0;
    movDispDirty = 0;
    movResult = 0;
    movStallCount = 0;
    movReadState = 0;
    movReadSectors = 0;
    D_00401A30 = 0;
    movRemain = 0;
    movReadLeft = 0;
    strcpy(movFileName, name);
    return 0;
}
