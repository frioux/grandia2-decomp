#include "common.h"

extern s32 movPicture;
extern s32 *movPlayerHandlePtr;
extern s32 *movPlayerHandle;
extern s32 movSizeCallback;
extern s32 D_0040A6D0;

void movPlayerInit(void) {
    movPlayerHandle = &D_0040A6D0;
    movPlayerHandlePtr = (s32 *)&movPlayerHandle;
    movSizeCallback = 0;
    movPicture = 0;
}
