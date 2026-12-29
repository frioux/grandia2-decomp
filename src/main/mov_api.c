/*
 * The movie player as the rest of the game sees it: a player object with a
 * table of methods, like the Dreamcast movie library's, over mov_player.c.
 * The first argument of a method is the player.
 */
#include "movie_api.h"

typedef void (*MovieMethod)(void);

typedef struct {
    MovieMethod methods[17];
} MovieMethods;

#define MOV_NONE 0xFFFFFFFF /* not created */
#define MOV_STOPPED 0
#define MOV_STARTING 1
#define MOV_PLAYING 2
#define MOV_ENDED 3

extern u32 movPlayerStatus; /* MOV_* */
extern MovieMethods **movPlayerHandlePtr;
extern MovieMethods *movPlayerHandle;
extern MovieMethods movPlayerWork;
extern MoviePlayerParams movConfig;
extern s32 movGsPage;
extern s32 movPicture;
extern s32 movPictureWidth;
extern s32 movBlendMode;
extern f32 movDepth;
extern s32 movVisible;
extern f32 movBrightness;
extern f32 movDarknessScale;
extern f32 movVertexColor[4][4];
extern f32 movVertexColorScale[4][4];
extern void (*movSizeCallback)(s32, s32, s32, s32);
extern s32 movSizeCallbackArg;
extern u32 gsFrameCount;

extern char *gdFsGetCurrentDir(void);
extern char *strcpy(char *, const char *);
extern char *strcat(char *, const char *);
extern u32 strlen(const char *);
extern s32 toupper(s32);
extern s32 movPlay(const char *path, s32 stereo, s32 page);
extern void movStop();
extern void movRequestAbort(void);
extern void movSetPause(s32 pause);
extern void movUpdateColors(void);
extern s32 movPlayerUpdate(void);
extern void movPlayerGetTime(s32 *samples, s32 *rate);
extern void movPlayerSetPosition(f32 x, f32 y);
extern void movPlayerSetSize(f32 width, f32 height);
extern void movPlayerSetDepth(f32 depth);
extern void movPlayerSetVisible(s32 visible);
extern s32 movVblank(s32 field);
extern void movReleaseFrame(void);
extern void movGetSize(s32 *width, s32 *height);
extern void movDrawFrame(s32 picture, s32 width, s32 height);
extern void __th_PolygonEntry(s32, s32, f32 *, s32, u64);

s32 movIsActive(void);
s32 movIsPlaying(void);
void movResetColors(void);

/* the empty functions are the methods and library calls that do nothing here */
void func_00256350(void) {
}

void func_00256358(void) {
}

void func_00256360(void) {
}

void func_00256368(void) {
}

void func_00256370(void) {
}

void func_00256378(void) {
}

/* Starts the named file of the current directory. */
void movStartFile(MoviePlayer *player, char *name) {
    char path[0x20];
    u32 i;
    strcpy(path, gdFsGetCurrentDir());
    strcat(path, name);
    for (i = 0; i < (strlen(path) + 1); i++) {
        path[i] = toupper(path[i]);
    }
    movPlay(path, (movConfig.type ^ 1) == 0, movGsPage);
    movPlayerStatus = MOV_STARTING;
}

void movRequestStop(void) {
    movRequestAbort();
}

s32 movIsActive(void) {
    return movPlayerStatus - MOV_STARTING < 2U;
}

s32 movIsPlaying(void) {
    return movPlayerStatus == MOV_PLAYING;
}

s32 movGetStatus(void) {
    return movPlayerStatus;
}

void movGetTime(MoviePlayer *player, s32 *samples, s32 *rate) {
    movPlayerGetTime(samples, rate);
}

void movPause(MoviePlayer *player, s32 pause) {
    movSetPause(pause);
}

void func_00256498(void) {
}

void func_002564A0(void) {
}

void func_002564A8(void) {
}

void func_002564B0(void) {
}

void func_002564B8(void) {
}

void func_002564C0(void) {
}

void func_002564C8(void) {
}

void func_002564D0(void) {
}

void func_002564D8(void) {
}

void func_002564E0(void) {
}

void func_002564E8(void) {
}

s32 func_002564F0(void) {
    return 0;
}

void func_002564F8(void) {
}

/* All four corners' colours white. */
void movResetColors(void) {
    f32 (*color)[4] = movVertexColor;
    f32 (*scale)[4] = movVertexColorScale;
    s32 i;

    for (i = 3; i >= 0; i--) {
        (*scale)[0] = 1.0f;
        (*color)[0] = 1.0f;
        (*scale)[1] = 1.0f;
        (*color)[1] = 1.0f;
        (*scale)[2] = 1.0f;
        (*color)[2] = 1.0f;
        (*scale)[3] = 1.0f;
        (*color)[3] = 1.0f;
        scale++;
        color++;
    }
    movUpdateColors();
}

/* Fills in the player's methods and puts the picture at the top left. */
MovieMethods **movCreate(MoviePlayerParams *config) {
    MovieMethods *table;
    movConfig = *config;
    {
        s32 flag;
        /* matching quirk: stored twice and assigned through movPlayerStatus,
         * for the order the disc stores in */
        movPlayerStatus = 0;
        flag = movConfig.unk20;
        table = *movPlayerHandlePtr;
        movBlendMode = flag;
        table->methods[0] = func_00256350;
        table->methods[1] = func_00256358;
        table->methods[2] = func_00256360;
        table->methods[3] = func_00256368;
        table->methods[4] = func_00256370;
        table->methods[5] = func_00256378;
        table->methods[6] = movStartFile;
        table->methods[7] = movRequestStop;
        table->methods[8] = movGetStatus;
        table->methods[9] = movGetTime;
        table->methods[10] = movPause;
        table->methods[11] = func_00256498;
        table->methods[12] = func_002564A0;
        table->methods[13] = func_002564A8;
        table->methods[14] = func_002564B0;
        table->methods[15] = func_002564B8;
        table->methods[16] = func_002564C0;
        movBlendMode = flag;
    }
    movSizeCallback = (void (*)(s32, s32, s32, s32))(movPlayerStatus = MOV_STOPPED);
    movPlayerSetPosition(0.0f, 0.0f);
    movPlayerSetSize(config->width, config->height);
    movPlayerSetDepth(0.0f);
    movPlayerSetVisible(1);
    movResetColors();
    return movPlayerHandlePtr;
}

void func_00256750(void) {
}

void movSetSizeCallback(MoviePlayer *player, void (*callback)(s32, s32, s32, s32), s32 argument) {
    movSizeCallback = callback;
    movSizeCallbackArg = argument;
    movPictureWidth = -1;
}

void func_00256778(void) {
}

/* Once a frame, at the swap: draws the picture that is due. */
void movDrawPicture(void) {
    s32 width, height;

    if (movIsActive() != 0) {
        movReleaseFrame();
    }
    if (movIsPlaying() != 0) {
        movPicture = movVblank(gsFrameCount & 1);
    } else {
        movPicture = 0;
    }
    if (movIsActive() != 0 && movPicture != 0) {
        movGetSize(&width, &height);
        movDrawFrame(movPicture, width, height);
    }
}

/* draw the background polygon, tell the callback of a new size, follow the state */
void movUpdate(void) {
    s32 width;
    s32 height;
    s32 next;
    s32 two = 2; /* a variable: the disc keeps it in a saved register */

    __th_PolygonEntry(0, 0xD, &movDepth, 0, movBlendMode ? two : 0);
    if (movPlayerStatus - MOV_STARTING < 2U) {
        if (movSizeCallback != 0 && movPlayerStatus == two) {
            movPlayerGetTime(&width, &height);
            if (movPictureWidth != width) {
                movPictureWidth = width;
                movSizeCallback(movSizeCallbackArg, width, width * height, height);
            }
        }
        next = movPlayerUpdate();
        if (next == 0) {
            movPlayerStatus = MOV_ENDED;
        } else if (next == 2) {
            movPlayerStatus = MOV_STARTING;
        } else {
            movPlayerStatus = MOV_PLAYING;
        }
    }
}

void func_00256900(void) {
}

void func_00256908(void) {
}

void movDestroy(void) {
    if (movPlayerStatus != MOV_NONE) {
        movStop();
        movPlayerStatus = MOV_NONE;
    }
}

void func_00256958(void) {
}

void func_00256960(void) {
}

void func_00256968(void) {
}

void func_00256970(void) {
}

void func_00256978(void) {
}

void func_00256980(void) {
}

void func_00256988(void) {
}

void func_00256990(void) {
}

void func_00256998(void) {
}

void func_002569A0(void) {
}

void func_002569A8(void) {
}

void func_002569B0(void) {
}

void func_002569B8(void) {
}

void func_002569C0(void) {
}

void func_002569C8(void) {
}

void func_002569D0(void) {
}

void func_002569D8(void) {
}

void func_002569E0(void) {
}

void func_002569E8(void) {
}

void func_002569F0(void) {
}

void func_002569F8(void) {
}

s32 movIsVisible(void) {
    return movVisible;
}

void func_00256A10(void) {
}

void func_00256A18(void) {
}

void movPlayerInit(void) {
    movPlayerHandle = &movPlayerWork;
    movPlayerHandlePtr = &movPlayerHandle;
    movSizeCallback = 0;
    movPicture = 0;
}

void func_00256A50(void) {
}

void movReset(void) {
    movPlayerStatus = MOV_NONE;
    movResetColors();
}

void func_00256A70(void) {
}

void func_00256A78(void) {
}

void func_00256A80(void) {
}

void func_00256A88(void) {
}

void movSetBrightness(MoviePlayer *player, s32 value) {
    movBrightness = value / 255.0f;
    movUpdateColors();
}

void movSetDarkness(MoviePlayer *player, s32 value) {
    movDarknessScale = (255 - value) / 255.0f;
    movUpdateColors();
}

void movSetBlendMode(MoviePlayer *player, s32 mode) {
    movBlendMode = mode;
}

void func_00256AF8(void) {
}

void movSetPosition(MoviePlayer *player, f32 x, f32 y) {
    movPlayerSetPosition(x, y);
}

void movSetSize(MoviePlayer *player, f32 width, f32 height) {
    movPlayerSetSize(width, height);
}

void movSetDepth(MoviePlayer *player, f32 depth) {
    movPlayerSetDepth(depth + 100.0f);
}

void func_00256B20(void) {
}

void func_00256B28(void) {
}

void func_00256B30(void) {
}

/* One corner's colour, given as alpha, red, green, blue. */
void movSetVertexColor(MoviePlayer *player, s32 corner, f32 a, f32 r, f32 g, f32 b) {
    movVertexColor[corner][3] = a;
    movVertexColor[corner][0] = r;
    movVertexColor[corner][1] = g;
    movVertexColor[corner][2] = b;
    movUpdateColors();
}

void movSetVertexColorScale(MoviePlayer *player, s32 corner, f32 a, f32 r, f32 g, f32 b) {
    movVertexColorScale[corner][3] = a;
    movVertexColorScale[corner][0] = r;
    movVertexColorScale[corner][1] = g;
    movVertexColorScale[corner][2] = b;
    movUpdateColors();
}

void func_00256B98(void) {
}

void func_00256BA0(void) {
}

void func_00256BA8(void) {
}

void movSetVisible(MoviePlayer *player, s32 visible) {
    movPlayerSetVisible(visible);
}
