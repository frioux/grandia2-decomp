/* Playing: making the player for a picture format, and the frame-by-frame update. */
#include "common.h"
#include "movie_player.h"
#include "field_pad.h"
#include "slots.h"
#include "sys_vars.h"

extern s32 gMoviePaused;
extern s32 gMovieHeapStats;
extern s32 *gMovieHeapFree;
extern char gMovieDebugText[];
extern u16 gMovieKeepDisplay;
extern s32 gMovieResult;
extern s32 gMovieShowInfo;
extern s16 gMovieVolume;
extern s32 gMovieSavedRegisters;
extern s32 gMovieClearedRegisters;
extern void MovieFrameStub(void);
extern void StaffRollDraw(void);

/* creates the player for a picture of the given format and starts the file */
void MovieStart(s32 name, s32 blend, u8 stereo, u8 format) {
    f32 x;
    f32 y;
    f32 width;
    f32 height;

    (*(void (**)(char *, s32))scePrintfSlot)(STR_0010C840, name);
    (*(void (**)(void *, s32, s32))memsetSlot)(&gMoviePlayerParams, 0, 0x24);
    gMoviePlayerParams.blend = blend;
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

/* a frame of the player: the pads, the end of the movie, the debug lines; -1 when it is over */
s32 MovieUpdate(void) {
    s32 samples;
    s32 rate;
    s32 hours;
    s32 minutes;
    s32 seconds;
    s32 centis;
    s32 stop = 0;
    s32 status;
    s32 frames;
    s32 extra;
    s32 value;
    FieldPad *debugPad;
    FieldPad *pad;

    func_00256BB8();
    debugPad = (*(FieldPad *(**)(s32))pdGetPeripheralSlot)(6);
    pad = (*(FieldPad *(**)(s32))padGetPeripheralSlot)(0);
    if (sysDebugMode > 0) {
        if (debugPad->pressed & PAD_START) {
            if (gMoviePlayer != NULL) {
                (*(void (**)(MoviePlayer *, s32))movSetBrightnessSlot)(gMoviePlayer, 0);
            }
            gMovieResult = gMovieTable.movies[gMovieIndex].skipResult;
            stop = 1;
        }
        if (debugPad->pressed & PAD_X) {
            gMovieShowInfo = (gMovieShowInfo + 1) & 1;
        }
        if (debugPad->pressed & PAD_Y) {
            if (gMoviePlayer != NULL) {
                (*(void (**)(MoviePlayer *, s32))movSetBrightnessSlot)(gMoviePlayer, 0);
            }
            gMovieResult = 0;
            stop = 1;
        }
        if (debugPad->pressed & PAD_UP) {
            (*(void (**)(s32, u32))sysDiscErrorStubSlot)(0, 0xFFFFFFFFu);
        }
        if (debugPad->held & PAD_LEFT) {
            gMovieVolume--;
        }
        if (debugPad->held & PAD_RIGHT) {
            gMovieVolume++;
        }
    }
    if (gMoviePlayer == NULL) {
        s32 name = gMovieTable.movies[gMovieIndex].name;
        s32 blend = gMovieTable.movies[gMovieIndex].blend;
        s32 stereo = gMovieTable.movies[gMovieIndex].monoFormat;
        s32 format = gMovieTable.movies[gMovieIndex].format;

        gMovieVolume = gMovieTable.movies[gMovieIndex].volume;
        MovieStart(name, blend, stereo, format);
    }
    if (sysDebugMode > 0 && (debugPad->pressed & PAD_A) && gMoviePlayer != NULL) {
        gMoviePaused = gMoviePaused != 1;
        gMoviePlayer->vtbl->pause(gMoviePlayer, gMoviePaused);
    }
    if (stop == 0 && (pad->pressed & PAD_START) && gMovieKeepDisplay == 0) {
        if (gMoviePlayer != NULL) {
            (*(void (**)(MoviePlayer *, s32))movSetBrightnessSlot)(gMoviePlayer, 0);
        }
        gMovieResult = gMovieTable.movies[gMovieIndex].skipResult;
        stop = 1;
    }
    if (gMoviePlayer != NULL) {
        status = gMoviePlayer->vtbl->getStatus(gMoviePlayer);
        if ((u32)(status - 3) < 2) {
            (*(void (**)(MoviePlayer *, s32))movSetBrightnessSlot)(gMoviePlayer, 0);
            stop = 1;
            gMovieResult = gMovieTable.movies[gMovieIndex].endResult;
        }
        gMoviePlayer->vtbl->setVolume(gMoviePlayer, (s16)gMovieVolume);
    }
    if (gMovieShowInfo != 0) {
        if (gMoviePlayer != NULL) {
            gMoviePlayer->vtbl->getTime(gMoviePlayer, &samples, &rate);
            MovieSplitTime(rate, samples, &hours, &minutes, &seconds, &centis);
            frames = minutes * 6000 + seconds * 100 + centis;
            extra = (*(s32 (**)(MoviePlayer *))func_002569A8_2Slot)(gMoviePlayer);
        }
        (*(void (**)(s32, s32 *))syMallocStatSlot)(gMovieHeapStats, gMovieHeapFree);
        (*(void (**)(char *, char *, s32))sprintfSlot)(gMovieDebugText, STR_0010C890, sysDemoMode);
        (*(void (**)(s32, char *))njPrintCSlot)(0x20001, gMovieDebugText);
        (*(void (**)(char *, char *, s32, s32))sprintfSlot)(gMovieDebugText, STR_0010C8A8, gMovieSavedRegisters, gMovieClearedRegisters);
        (*(void (**)(s32, char *))njPrintCSlot)(0x20002, gMovieDebugText);
        (*(void (**)(char *, char *, s32, s32))sprintfSlot)(gMovieDebugText, STR_0010C8C8, gMoviePlayerParams.workSize, *gMovieHeapFree);
        (*(void (**)(s32, char *))njPrintCSlot)(0x20003, gMovieDebugText);
        (*(void (**)(char *, char *, s32))sprintfSlot)(gMovieDebugText, STR_0010C8E0, status);
        (*(void (**)(s32, char *))njPrintCSlot)(0x20004, gMovieDebugText);
        (*(void (**)(char *, char *, s32, s32, s32, s32, s32))sprintfSlot)(gMovieDebugText, STR_0010C8F0, hours, minutes,
                                                                      seconds, centis, frames);
        (*(void (**)(s32, char *))njPrintCSlot)(0x20005, gMovieDebugText);
        (*(void (**)(char *, char *, s32))sprintfSlot)(gMovieDebugText, STR_0010C918, extra);
        (*(void (**)(s32, char *))njPrintCSlot)(0x20006, gMovieDebugText);
        (*(void (**)(char *, char *, s32))sprintfSlot)(gMovieDebugText, STR_0010C928, (s16)gMovieVolume);
        (*(void (**)(s32, char *))njPrintCSlot)(0x20007, gMovieDebugText);
        (*(void (**)(char *, char *, s32))sprintfSlot)(gMovieDebugText, STR_0010C938, gMovieSavedRegisters);
        (*(void (**)(s32, char *))njPrintCSlot)(0x20008, gMovieDebugText);
        value = njCalcTexture(0);
        (*(void (**)(char *, char *, s32))sprintfSlot)(gMovieDebugText, STR_0010C950, value);
        (*(void (**)(s32, char *))njPrintCSlot)(0x20009, gMovieDebugText);
    }
    StaffRollDraw();
    MovieFrameStub();
    movUpdate();
    return stop ? -1 : 0;
}

/* a sample count at `rate` a second as hours, minutes, seconds and hundredths */
void MovieSplitTime(s32 rate, s32 samples, s32 *hours, s32 *minutes, s32 *seconds, s32 *centis) {
    s32 time;

    time = (f32)samples / (f32)rate * 100.0;
    *hours = time / 360000;
    *minutes = time / 6000 - *hours * 60;
    *seconds = time / 100 - *hours * 3600 - *minutes * 60;
    *centis = time % 100;
}
