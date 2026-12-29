#include "common.h"

extern s32 movPicture;
extern s32 *movPlayerHandlePtr;
extern s32 *movPlayerHandle;
extern s32 movSizeCallback;
extern s32 movPlayerWork;

void movPlayerInit(void) {
    movPlayerHandle = &movPlayerWork;
    movPlayerHandlePtr = (s32 *)&movPlayerHandle;
    movSizeCallback = 0;
    movPicture = 0;
}
