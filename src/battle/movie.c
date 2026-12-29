/* Movies in the battle: played by the main executable's movie library on a
 * rectangle in front of the picture, and the debug menu's page for them. */
#include "common.h"
#include "slots.h"
#include "btl_dbg.h"
#include "btl_files.h"
#include "btl_movie.h"
#include "btl_unit.h"

/* MoviePlayerVtbl.getStatus */
#define MOVIE_PLAYING 2
#define MOVIE_AT_END 3
#define MOVIE_FAILED 4

/* where and how the movie is drawn */
typedef struct {
    s32 brightness;         /* 0 to 255 */
    s32 darkness;           /* +0x4: how much of what is behind it shows less */
    f32 x;
    f32 y;
    f32 width;              /* +0x10 */
    f32 height;
    f32 depth;              /* +0x18 */
} MovieView;

typedef struct {
    s32 colorMode;
    s32 frameMode;
    s32 count;
    s32 maxStreams;
    s32 unk10[4];
} MovieLibraryParams;

typedef struct {
    s32 file;
    s32 type;
} DebugMovie;

extern MoviePlayer *btlMoviePlayer;
extern MoviePlayerParams btlMovieParams;
extern MovieView btlMovieView;
extern s32 btlMovieErrorCount;
extern char btlMovieErrorText[0x100];
extern s32 dbgBtlMovieLoopWait; /* frames since the start was asked for, 0: it is shown */
extern DebugMovie dbgBtlMovieList[];

extern void BtlFreeMemory(void);

static inline void MovieViewReset(f32 width, f32 height) {
    btlMovieView.brightness = 0xFF;
    btlMovieReady = 1;
    btlMovieView.depth = 1.0f;
    btlMovieView.width = width;
    btlMovieView.height = height;
    btlMoviePlayer = NULL;
    btlMovieView.x = 0.0f;
    btlMovieView.y = 0.0f;
    btlMovieView.darkness = 0;
}

/* Starts the movie library, once, for use in the battle. */
void BtlMovieInit(void) {
    MovieLibraryParams params;

    if (btlMovieReady == 0 && btlAbortStatus == 0) {
        memset(&params, 0, sizeof(params));
        params.colorMode = 0x38;
        params.maxStreams = 2;
        params.frameMode = 0;
        params.count = 1;
        movLibraryInit(&params);
        MovieViewReset(640.0f, 480.0f);
    }
}

void BtlMovieExit(void) {
    if (btlMovieReady != 0) {
        if (btlMoviePlayer != NULL) {
            btlMoviePlayer->vtbl->stop(btlMoviePlayer);
            btlMoviePlayer->vtbl->destroy(btlMoviePlayer);
            BattleFree(btlMovieParams.work);
            btlMoviePlayer = NULL;
        }
        movDestroy();
        btlMovieReady = 0;
    }
}

/* Each frame: feeds the movie and ends it when it is over. */
void BtlMovieUpdate(void) {
    s32 status;

    if (btlMovieReady != 0) {
        func_00256BB8();
        movUpdate();
        if (btlMoviePlayer != NULL) {
            status = btlMoviePlayer->vtbl->getStatus(btlMoviePlayer);
            if (status == MOVIE_AT_END || status == MOVIE_FAILED) {
                btlMoviePlayer->vtbl->stop(btlMoviePlayer);
                btlMoviePlayer->vtbl->destroy(btlMoviePlayer);
                BattleFree(btlMovieParams.work);
                btlMoviePlayer = NULL;
            }
        }
    }
}

void BtlMovieErrorCallback(MoviePlayer **player, char *message) {
    btlMovieErrorCount++;
    strncpy(btlMovieErrorText, message, sizeof(btlMovieErrorText));
}

/* Nothing calls it: gives the memory back after two of the library's errors. */
void BtlMovieFreeCallback(s32 unused, s32 error) {
    if (error == -0x17 || error == -0x21) {
        BtlFreeMemory();
    }
}

/* Gets a movie ready; it is not drawn until movSetVisible. */
void BtlMoviePlay(s32 file, s32 type) {
    if (btlMovieReady != 0 && btlAbortStatus == 0) {
        if (btlMoviePlayer != NULL) {
            BattleFree(btlMovieParams.work);
            btlMoviePlayer->vtbl->stop(btlMoviePlayer);
            btlMoviePlayer->vtbl->destroy(btlMoviePlayer);
        }
        memset(&btlMovieParams, 0, sizeof(btlMovieParams));
        btlMovieParams.type = 2;
        btlMovieParams.unk1C = 1;
        btlMovieParams.maxBitsPerSecond = 300 * 1024 * 8;
        btlMovieParams.unk20 = type;
        switch (type) {
        case 0:
        case 1:
        case 2:
            btlMovieParams.width = 320;
            break;
        default:
            btlMovieParams.width = 256;
            break;
        }
        btlMovieParams.height = 240;
        btlMovieParams.frameBuffers = 4;
        btlMovieParams.workSize = movWorkSize(&btlMovieParams);
        btlMovieParams.work = BattleAlloc(btlMovieParams.workSize);
        btlMoviePlayer = movCreate(&btlMovieParams);
        if (btlMoviePlayer == NULL) {
            while (1) {
            }
        }
        func_00256A70(btlMoviePlayer, 0);
        movSetErrorCallback(BtlMovieErrorCallback, &btlMoviePlayer);
        btlMoviePlayer->vtbl->pause(btlMoviePlayer, 1);
        movSetVisible(btlMoviePlayer, 0);
        btlMoviePlayer->vtbl->start(btlMoviePlayer, file);
    }
}

/* The debug menu's page that plays a movie and moves it about. */
void DbgBtlMoviePage(void) {
    f32 step;
    s32 status;

    DBG_MOVE_CURSOR(9) else if (btlPads[1].pressed & (PAD_LEFT | PAD_RIGHT)) {
        DBG_STEP(step)
        switch (btlDebugCursor) {
        case 0:
            if (btlMovieReady == 0) {
                BtlMovieInit();
            } else {
                BtlMovieExit();
            }
            break;
        case 1:
            if (step < 0.0f) {
                if (--btlDebugUnit < 0) {
                    btlDebugUnit = 0;
                }
            } else {
                if (++btlDebugUnit > 0) {
                    btlDebugUnit = 0;
                }
            }
            break;
        case 2:
            btlMovieView.brightness += step;
            if (btlMovieView.brightness < 0) {
                btlMovieView.brightness = 0;
            } else if (btlMovieView.brightness > 0xFF) {
                btlMovieView.brightness = 0xFF;
            }
            break;
        case 3:
            btlMovieView.darkness += step;
            if (btlMovieView.darkness < 0) {
                btlMovieView.darkness = 0;
            } else if (btlMovieView.darkness > 0xFF) {
                btlMovieView.darkness = 0xFF;
            }
            break;
        case 4:
            btlMovieView.x += step;
            break;
        case 5:
            btlMovieView.y += step;
            break;
        case 6:
            btlMovieView.depth += step * 10.0f;
            if (btlMovieView.depth < 1.0f) {
                btlMovieView.depth = 1.0f;
            }
            break;
        case 7:
            btlMovieView.width += step;
            break;
        case 8:
            btlMovieView.height += step;
            break;
        }
        if (btlMoviePlayer != NULL) {
            movSetBrightness(btlMoviePlayer, btlMovieView.brightness);
            movSetDarkness(btlMoviePlayer, btlMovieView.darkness);
            movSetCorner(btlMoviePlayer, 0, btlMovieView.x, btlMovieView.y, btlMovieView.depth);
            movSetCorner(btlMoviePlayer, 1, btlMovieView.x + btlMovieView.width, btlMovieView.y, btlMovieView.depth);
            movSetCorner(btlMoviePlayer, 2, btlMovieView.x, btlMovieView.y + btlMovieView.height, btlMovieView.depth);
            movSetCorner(btlMoviePlayer, 3, btlMovieView.x + btlMovieView.width,
                         btlMovieView.y + btlMovieView.height, btlMovieView.depth);
        }
    }
    if (btlMovieReady == 0) {
        btlDebugCursor = 0;
    }
    if (btlPads[1].pressed & PAD_A) {
        switch (btlDebugCursor) {
        case 0:
            if (btlMovieReady == 0) {
                BtlMovieInit();
            } else {
                BtlMovieExit();
            }
            break;
        case 1:
            BtlMoviePlay(dbgBtlMovieList[btlDebugUnit].file, dbgBtlMovieList[btlDebugUnit].type);
            dbgBtlMovieLoopWait = 1;
            break;
        }
    }
    njPrint(AT(1, 7), STR_00167420);
    DbgBtlPrintCursor(1, btlDebugCursor + 9);
    if (btlMovieReady == 0) {
        njPrint(AT(3, 9), STR_00167430);
    } else {
        njPrint(AT(3, 9), STR_00167450);
        njPrint(AT(3, 10), STR_00167468, btlDebugUnit, dbgBtlMovieList[btlDebugUnit].file);
        njPrint(AT(3, 11), STR_00167478, btlMovieView.brightness);
        njPrint(AT(3, 12), STR_00167488, btlMovieView.darkness);
        njPrint(AT(3, 13), STR_00167498, btlMovieView.x);
        njPrint(AT(3, 14), STR_001674A8, btlMovieView.y);
        njPrint(AT(3, 15), STR_001674B8, btlMovieView.depth);
        njPrint(AT(3, 16), STR_001674C8, btlMovieView.width);
        njPrint(AT(3, 17), STR_001674D8, btlMovieView.height);
    }
    if (btlMoviePlayer != NULL) {
        status = btlMoviePlayer->vtbl->getStatus(btlMoviePlayer);
        if (dbgBtlMovieLoopWait > 0 && status == MOVIE_PLAYING) {
            if (++dbgBtlMovieLoopWait >= 16) {
                btlMoviePlayer->vtbl->pause(btlMoviePlayer, 0);
                movSetBrightness(btlMoviePlayer, btlMovieView.brightness);
                movSetDarkness(btlMoviePlayer, btlMovieView.darkness);
                movSetPositionFn(btlMoviePlayer, btlMovieView.x, btlMovieView.y);
                movSetSize(btlMoviePlayer, btlMovieView.width, btlMovieView.height);
                movSetDepth(btlMoviePlayer, btlMovieView.depth);
                movSetVisible(btlMoviePlayer, 1);
                dbgBtlMovieLoopWait = 0;
            }
        }
    }
}
