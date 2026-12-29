/*
 * The movie program: looks up the movie asked for, sets up the display and
 * the player, runs it, and says which program comes next.
 */
#include "common.h"
#include "movie_player.h"
#include "slots.h"
#include "sys_vars.h"
#include "programs.h"

#define MOVIE_COUNT 128
#define MOVIE_NUMBER_MASK 0x7FFF
#define MOVIE_KEEP_DISPLAY 0x8000 /* in the argument: another program's picture stays up */

/* what the movie library is started with */
typedef struct {
    s32 unk0;
    s32 unk4;
    s32 unk8;
    s32 unkC;
    s32 unk10[4];
} MovieLibraryConfig;

extern u16 gMovieKeepDisplay;
extern s32 gMovieResult;
extern s32 gMovieShowInfo;
extern s32 D_0010CBA0[];
extern s32 D_0010CBB8[];
extern s32 *D_0010BC84; /* a block of hardware registers */
extern u8 gMovieTexInfo[];
extern u8 gMovieTexMemList[];
extern u8 gMovieTexNames[];
extern void *gMovieTexBuffer;
extern s32 gMovieTexLoadResult;
extern u16 gMovieBlankTexture[];
extern s32 gMovieErrorCount;
extern char gMovieErrorMessage[];
extern s32 gMovieVsyncCount;

extern void __main(void);
extern s32 MovieUpdate(void);
void MovieInitDisplay(void);
void MovieInitLibrary(void);
void MovieShutdownDisplay(void);
void MovieDiscErrorCallback(s32 handle, s32 error);
void MovieVsyncCallback(void);

/* plays the movie whose number is in the low bits of the argument; bit 15 keeps the display */
s32 MovieMain(s32 argument) {
    s32 i;
    __main();
    (*(void  (**)(char *))scePrintfSlot)(STR_0010C810);
    gMovieShowInfo = 0;
    gMovieIndex = argument & MOVIE_NUMBER_MASK;
    gMovieKeepDisplay = argument & MOVIE_KEEP_DISPLAY;
    for (i = 0; i < MOVIE_COUNT; i++) {
        if (gMovieTable.movies[i].id == gMovieIndex) {
            gMovieIndex = i;
            break;
        }
    }
    if (i == MOVIE_COUNT) {
        return gMovieKeepDisplay != 0 ? PROGRAM_FIELD : PROGRAM_TITLE;
    }
    for (i = 0; i < 128; i++) {
        gMovieBlankTexture[i] = 0;
    }
    if (gMovieTable.movies[gMovieIndex].inBtlDir == 0) {
        (*(void  (**)(char *))gdFsChangeDirSlot)(STR_0010C820);
    } else {
        (*(void  (**)(char *))gdFsChangeDirSlot)(STR_0010C828);
    }
    if (gMovieKeepDisplay == 0) {
        MovieInitDisplay();
    }
    MovieInitLibrary();
    if (sysDemoMode != 0) {
        gStaffRollMovie = 2;
    } else {
        gStaffRollMovie = 0xB;
    }
    if (gMovieTable.movies[gMovieIndex].id == gStaffRollMovie) {
        gMovieTexBuffer = (*(void *(**)(s32))memAllocSlot)(0x100800);
        if (gMovieTexBuffer != NULL) {
            if (gMovieKeepDisplay == 0) {
                (*(void  (**)(void *, s32))njInitTextureSlot)(gMovieTexMemList, 0x10);
                njInitTextureBuffer(gMovieTexBuffer, 0x100800);
            }
            (*(void  (**)(void *, void *, s32, s32, s32))njSetTextureInfoSlot)(gMovieTexInfo, gMovieBlankTexture, 0x101, 8, 8);
            (*(void  (**)(void *, void *, s32, s32))njSetTextureNameSlot)(gMovieTexNames, gMovieTexInfo, 0, TEXATTR_MEMORY);
            (*(void  (**)(void *, char *, s32, s32))njSetTextureNameSlot)(gMovieTexNames + 0xC, STR_0010C830, 1, NJD_TEXATTR_GLOBALINDEX);
            gMovieTexLoadResult = (*(s32  (**)(void *))njLoadTextureSlot)(gMovieTexList);
            if (gMovieTexLoadResult == (-1)) {
                memFree(gMovieTexBuffer);
                syBtExit();
            }
            (*(void  (**)(void *))njSetTextureSlot)(gMovieTexList);
        } else {
            syBtExit();
        }
    } else {
        gMovieTexBuffer = (*(void *(**)(s32))memAllocSlot)(0x1000);
        if (gMovieTexBuffer != NULL) {
            if (gMovieKeepDisplay == 0) {
                (*(void  (**)(void *, s32))njInitTextureSlot)(gMovieTexMemList, 0x10);
                njInitTextureBuffer(gMovieTexBuffer, 0x1000);
            }
            (*(void  (**)(void *, void *, s32, s32, s32))njSetTextureInfoSlot)(gMovieTexInfo, gMovieBlankTexture, 0x101, 8, 8);
            (*(void  (**)(void *, void *, s32, s32))njSetTextureNameSlot)(gMovieTexNames, gMovieTexInfo, 0, TEXATTR_MEMORY);
            (*(void  (**)(void *, void *, s32, s32))njSetTextureNameSlot)(gMovieTexNames + 0xC, gMovieTexInfo, 1, TEXATTR_MEMORY);
            gMovieTexLoadResult = (*(s32  (**)(void *))njLoadTextureSlot)(gMovieTexList);
            if (gMovieTexLoadResult == (-1)) {
                memFree(gMovieTexBuffer);
                syBtExit();
            }
            (*(void  (**)(void *))njSetTextureSlot)(gMovieTexList);
        } else {
            syBtExit();
        }
    }
    if (gMovieTable.movies[gMovieIndex].monoFormat == 0) {
        for (i = 0; i < 6; i++) {
            D_0010CBA0[i] = D_0010BC84[i];
        }
        for (i = 0; i < 6; i++) {
            D_0010BC84[i] = 0;
        }
        for (i = 0; i < 6; i++) {
            D_0010CBB8[i] = D_0010BC84[i];
        }
    }
    for (;;) {
        sdUpdate();
        if (MovieUpdate() < 0) {
            break;
        }
        vmsLcdUpdateBoot();
        njWaitVSync();
    }
    njWaitVSync();
    if (gMoviePlayer != NULL) {
        gMoviePlayer->vtbl->stop(gMoviePlayer);
        gMoviePlayer->vtbl->destroy(gMoviePlayer);
        memFree(gMoviePlayerParams.work);
        gMoviePlayer = NULL;
        movUpdate();
        vmsLcdUpdateBoot();
        njWaitVSync();
    }
    ((volatile s32 *) D_0010BC84)[0] = 0xF1F;
    ((volatile s32 *) D_0010BC84)[5] = 0xF0F;
    ((volatile s32 *) D_0010BC84)[4] = 0xF1F;
    ((volatile s32 *) D_0010BC84)[1] = 0xF0F;
    ((volatile s32 *) D_0010BC84)[2] = 0xF1F;
    ((volatile s32 *) D_0010BC84)[3] = 0xF0F;
    /* matching quirk: this slot read through an s32 */
    ((void (*)(void)) (*((s32 *) movDestroySlot)))();
    if (gMovieTable.movies[gMovieIndex].id == gStaffRollMovie) {
        memFree(gMovieTexBuffer);
        (*(s32  (**)(void *))njReleaseTextureSlot)(gMovieTexList);
    } else {
        memFree(gMovieTexBuffer);
        (*(s32  (**)(void *))njReleaseTextureSlot)(gMovieTexList);
    }
    if (gMovieKeepDisplay == 0) {
        MovieShutdownDisplay();
    }
    njWaitVSync();
    if (gMovieKeepDisplay != 0) {
        gMovieResult = (u8) gMovieResult;
        if (gMovieResult == 3) {
            gMovieResult = NEXT_PROGRAM(PROGRAM_FIELD, 2);
        }
    } else {
        gMovieResult = (gMovieResult >> 8) & 0xFF;
        if (argument == 1) {
            gMovieResult = NEXT_PROGRAM(PROGRAM_TITLE, 0x4B);
        }
    }
    if (gMovieResult == 0xFF) {
        gMovieResult = -1;
    }
    return gMovieResult;
}

/* counts the player library's errors and keeps the last message */
void MovieErrorCallback(s32 handle, char *message) {
    gMovieErrorCount++;
    strncpy(gMovieErrorMessage, message, 0x100);
}

/* shuts the display down on the drive errors that mean the disc is gone */
void MovieDiscErrorCallback(s32 handle, s32 error) {
    if (error == -0x17 || error == -0x21) {
        MovieShutdownDisplay();
    }
}

void MovieVsyncCallback(void) {
    gMovieVsyncCount += 1;
}

/* sets the video mode and vertex buffers for a movie */
void MovieInitDisplay(void) {
    s32 height = 0x38;
    f32 scale;

    njSetBorderColor(0);
    switch (syCblCheckBroadcast()) {
    case 1:
        scale = 1.0f;
        height = 1;
        break;
    case 0:
        scale = 0.91f;
        break;
    case 2:
        scale = 1.09f;
        height = 0x3A;
        break;
    }
    njSetAspect(1.0f, scale);
    njChangeSystem(height, 5, 2);
    if (gMovieKeepDisplay == 0) {
        njInitVertexBuffer(0xFFF3CB00, 0, 0x30D40, 0, 0);
        njInitPrint(0, 0, 0);
        (*(void (**)(s32))njPrintSizeSlot)(0xC);
    }
    njSetConstantAttr(0xFFFFFFFFu, 0x602000);
    (*(void (**)(void *, s32))gdFsEntryErrFuncSlot)(MovieDiscErrorCallback, 0);
    (*(void (**)(void *))njSetVSyncFunctionSlot)(MovieVsyncCallback);
    njSetBackColor(0, 0, 0);
}

/* starts the movie library */
void MovieInitLibrary(void) {
    MovieLibraryConfig request;

    memset(&request, 0, sizeof(request));
    request.unk0 = 0x38;
    request.unk4 = 5;
    request.unk8 = 2;
    request.unkC = 2;
    ((s32 (*)(MovieLibraryConfig *))*(s32 *)func_00256A20_2Slot)(&request);
}

/* removes the callbacks and releases the textures */
void MovieShutdownDisplay(void) {
    njSetVSyncFunction(0);
    gdFsEntryErrFunc(0, 0);
    /* matching quirk: the disc tests which movie this is, then does the same either way */
    if (gMovieTable.movies[gMovieIndex].id == gStaffRollMovie) {
        IpPanelUpdate();
    } else {
        IpPanelUpdate();
    }
    func_00258FB8();
}
