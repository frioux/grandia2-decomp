#include "common.h"
#include "movie_player.h"
#include "slots.h"

typedef struct {
    u8 pad0[8];
    s32 repeat;
    s32 unkC;
    s32 pressed;
} Pad;

extern s32 gMoviePaused;
extern s32 gMovieHeapStats;
extern s32 *gMovieHeapFree;
extern char gMovieDebugText[];
extern u16 gMovieKeepDisplay;
extern s32 gMovieResult;
extern s32 gMovieShowInfo;
extern s16 gMovieVolume;
extern s32 D_0010CBA0;
extern s32 D_0010CBB8;
extern void func_001097D8(void);
extern void MovieStart(s32 name, s32 arg1, u8 stereo, u8 mode);
extern void StaffRollDraw(void);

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
    Pad *pad0;
    Pad *pad1;

    func_00256BB8();
    pad0 = (*(Pad *(**)(s32))pdGetPeripheralSlot)(6);
    pad1 = (*(Pad *(**)(s32))padGetPeripheralSlot)(0);
    if (**(s32 **)0x104014 > 0) {
        if (pad0->pressed & 8) {
            if (gMoviePlayer != NULL) {
                (*(void (**)(MoviePlayer *, s32))movSetBrightnessSlot)(gMoviePlayer, 0);
            }
            gMovieResult = gMovieTable.movies[gMovieIndex].skipResult;
            stop = 1;
        }
        if (pad0->pressed & 0x400) {
            gMovieShowInfo = (gMovieShowInfo + 1) & 1;
        }
        if (pad0->pressed & 0x200) {
            if (gMoviePlayer != NULL) {
                (*(void (**)(MoviePlayer *, s32))movSetBrightnessSlot)(gMoviePlayer, 0);
            }
            gMovieResult = 0;
            stop = 1;
        }
        if (pad0->pressed & 0x10) {
            (*(void (**)(s32, u32))sysDiscErrorStubSlot)(0, 0xFFFFFFFFu);
        }
        if (pad0->repeat & 0x40) {
            gMovieVolume--;
        }
        if (pad0->repeat & 0x80) {
            gMovieVolume++;
        }
    }
    if (gMoviePlayer == NULL) {
        s32 name = gMovieTable.movies[gMovieIndex].name;
        s32 arg = gMovieTable.movies[gMovieIndex].unk7;
        s32 stereo = gMovieTable.movies[gMovieIndex].monoFormat;
        s32 format = gMovieTable.movies[gMovieIndex].format;

        gMovieVolume = gMovieTable.movies[gMovieIndex].volume;
        MovieStart(name, arg, stereo, format);
    }
    if (**(s32 **)0x104014 > 0 && (pad0->pressed & 4) && gMoviePlayer != NULL) {
        gMoviePaused = gMoviePaused != 1;
        gMoviePlayer->vtbl->pause(gMoviePlayer, gMoviePaused);
    }
    if (stop == 0 && (pad1->pressed & 8) && gMovieKeepDisplay == 0) {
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
        (*(void (**)(char *, char *, s32))sprintfSlot)(gMovieDebugText, STR_0010C890, **(s32 **)0x104018);
        (*(void (**)(s32, char *))njPrintCSlot)(0x20001, gMovieDebugText);
        (*(void (**)(char *, char *, s32, s32))sprintfSlot)(gMovieDebugText, STR_0010C8A8, D_0010CBA0, D_0010CBB8);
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
        (*(void (**)(char *, char *, s32))sprintfSlot)(gMovieDebugText, STR_0010C938, D_0010CBA0);
        (*(void (**)(s32, char *))njPrintCSlot)(0x20008, gMovieDebugText);
        value = njCalcTexture(0);
        (*(void (**)(char *, char *, s32))sprintfSlot)(gMovieDebugText, STR_0010C950, value);
        (*(void (**)(s32, char *))njPrintCSlot)(0x20009, gMovieDebugText);
    }
    StaffRollDraw();
    func_001097D8();
    movUpdate();
    return stop ? -1 : 0;
}
