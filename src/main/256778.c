#include "common.h"

extern s32 movIsActive(void);
extern void movReleaseFrame(void);
extern s32 movIsPlaying(void);
extern u32 gsFrameCount;
extern s32 movVblank(s32);
extern s32 movPicture;
extern void movGetSize(s32 *, s32 *);
extern void movDrawFrame(s32, s32, s32);

void func_00256778(void) {
}

void movDrawPicture(void) {
    s32 a, b;

    if (movIsActive() != 0) {
        movReleaseFrame();
    }
    if (movIsPlaying() != 0) {
        movPicture = movVblank(gsFrameCount & 1);
    } else {
        movPicture = 0;
    }
    if (movIsActive() != 0 && movPicture != 0) {
        movGetSize(&a, &b);
        movDrawFrame(movPicture, a, b);
    }
}

extern s32 movBlendMode;
extern f32 movDepth;
extern s32 movPlayerStatus;
extern void (*movSizeCallback)(s32, s32, s32, s32);
extern s32 movSizeCallbackArg;
extern s32 movPictureWidth;
extern void __th_PolygonEntry(s32, s32, f32 *, s32, u64);
extern void movPlayerGetTime(s32 *, s32 *);
extern s32 movPlayerUpdate(void);

/* draw the background polygon, tell the callback of a new size, follow the state */
void movUpdate(void) {
    s32 width;
    s32 height;
    s32 next;
    s32 two = 2; /* a variable: the disc keeps it in a saved register */

    __th_PolygonEntry(0, 0xD, &movDepth, 0, movBlendMode ? two : 0);
    if ((u32)(movPlayerStatus - 1) < 2) {
        if (movSizeCallback != 0 && movPlayerStatus == two) {
            movPlayerGetTime(&width, &height);
            if (movPictureWidth != width) {
                movPictureWidth = width;
                movSizeCallback(movSizeCallbackArg, width, width * height, height);
            }
        }
        next = movPlayerUpdate();
        if (next == 0) {
            movPlayerStatus = 3;
        } else if (next == 2) {
            movPlayerStatus = 1;
        } else {
            movPlayerStatus = 2;
        }
    }
}
