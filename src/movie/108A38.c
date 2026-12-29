#include "common.h"
#include "movie_player.h"
#include "slots.h"

extern s32 gMoviePaused;

/* creates the player for a picture of the given format and starts the file */
void MovieStart(s32 name, s32 arg1, u8 stereo, u8 format) {
    f32 x;
    f32 y;
    f32 width;
    f32 height;

    (*(void (**)(char *, s32))scePrintfSlot)(STR_0010C840, name);
    (*(void (**)(void *, s32, s32))memsetSlot)(&gMoviePlayerParams, 0, 0x24);
    gMoviePlayerParams.unk20 = arg1;
    if (stereo == 0) {
        gMoviePlayerParams.type = 1;
    } else {
        gMoviePlayerParams.type = 2;
    }
    gMoviePlayerParams.unk1C = 1;
    gMoviePlayerParams.maxBitsPerSecond = 0x3E8000;
    switch (format) {
    case 0:
        gMoviePlayerParams.width = 320;
        gMoviePlayerParams.height = 240;
        gMoviePlayerParams.frameBuffers = 3;
        y = 0.0f;
        x = y;
        width = 640.0f;
        height = 480.0f;
        break;
    case 1:
        gMoviePlayerParams.width = 640;
        gMoviePlayerParams.height = 480;
        gMoviePlayerParams.frameBuffers = 5;
        y = 0.0f;
        x = y;
        width = 640.0f;
        height = 480.0f;
        break;
    case 2:
        gMoviePlayerParams.width = 320;
        gMoviePlayerParams.height = 192;
        gMoviePlayerParams.frameBuffers = 3;
        x = 0.0f;
        y = 32.0f;
        width = 640.0f;
        height = 384.0f;
        break;
    case 3:
        gMoviePlayerParams.width = 320;
        gMoviePlayerParams.height = 192;
        gMoviePlayerParams.frameBuffers = 3;
        x = 0.0f;
        y = 48.0f;
        width = 640.0f;
        height = 352.0f;
        break;
    case 4:
        gMoviePlayerParams.width = 640;
        gMoviePlayerParams.height = 240;
        gMoviePlayerParams.frameBuffers = 5;
        y = 0.0f;
        x = y;
        width = 640.0f;
        height = 480.0f;
        break;
    case 5:
        gMoviePlayerParams.width = 320;
        gMoviePlayerParams.height = 480;
        gMoviePlayerParams.frameBuffers = 5;
        y = 0.0f;
        x = y;
        width = 640.0f;
        height = 480.0f;
        break;
    case 6:
        gMoviePlayerParams.width = 480;
        gMoviePlayerParams.height = 360;
        gMoviePlayerParams.frameBuffers = 5;
        y = 0.0f;
        x = y;
        width = 640.0f;
        height = 480.0f;
        break;
    case 7:
        gMoviePlayerParams.width = 640;
        gMoviePlayerParams.height = 192;
        gMoviePlayerParams.frameBuffers = 5;
        x = 0.0f;
        y = 32.0f;
        width = 640.0f;
        height = 384.0f;
        break;
    case 8:
        gMoviePlayerParams.width = 640;
        gMoviePlayerParams.height = 192;
        gMoviePlayerParams.frameBuffers = 5;
        x = 0.0f;
        y = 32.0f;
        width = 640.0f;
        height = 384.0f;
        break;
    case 9:
        gMoviePlayerParams.width = 640;
        gMoviePlayerParams.height = 176;
        gMoviePlayerParams.frameBuffers = 5;
        x = 0.0f;
        y = 48.0f;
        width = 640.0f;
        height = 352.0f;
        break;
    case 10:
        gMoviePlayerParams.width = 640;
        gMoviePlayerParams.height = 224;
        gMoviePlayerParams.frameBuffers = 5;
        y = 0.0f;
        x = y;
        width = 640.0f;
        height = 448.0f;
        break;
    }
    gMoviePlayerParams.workSize = (*(s32 (**)(MoviePlayerParams *))func_002564F0_2Slot)(&gMoviePlayerParams);
    gMoviePlayerParams.work = (*(void *(**)(s32))memAllocSlot)(gMoviePlayerParams.workSize);
    if (gMoviePlayerParams.work == NULL) {
        syBtExit();
    }
    gMoviePlayer = (*(MoviePlayer *(**)(MoviePlayerParams *))func_00256558_2Slot)(&gMoviePlayerParams);
    if (gMoviePlayer == NULL) {
        syBtExit();
    }
    (*(void (**)(MoviePlayer *, s32))func_00256A70_2Slot)(gMoviePlayer, 0);
    (*(void (**)(MoviePlayer *, s32))movSetBrightnessSlot)(gMoviePlayer, 0xFF);
    (*(void (**)(MoviePlayer *, s32))movSetDarknessSlot)(gMoviePlayer, 0);
    (*(void (**)(MoviePlayer *, f32, f32))movSetPositionSlot)(gMoviePlayer, x, y);
    (*(void (**)(MoviePlayer *, f32, f32))movSetSizeSlot)(gMoviePlayer, width, height);
    (*(void (**)(MoviePlayer *, f32))movSetDepthSlot)(gMoviePlayer, 1.0f);
    gMoviePlayer->vtbl->pause(gMoviePlayer, gMoviePaused);
    gMoviePlayer->vtbl->start(gMoviePlayer, name);
}
