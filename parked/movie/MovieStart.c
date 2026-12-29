// Parked: score 50.
#include "common.h"

typedef struct PlayerVtbl PlayerVtbl;

typedef struct {
    PlayerVtbl *vtbl;
} Player;

struct PlayerVtbl {
    u8 pad0[0x14];
    void (*destroy)(Player *);
    void (*open)(Player *, s32);
    void (*stop)(Player *);
    s32 (*getStatus)(Player *);
    void (*getTime)(Player *, s32 *, s32 *);
    void (*pause)(Player *, s32);
    void (*setVolume)(Player *, s32);
};

typedef struct {
    s32 type;
    s32 unk4;
    s32 width;
    s32 height;
    s32 unk10;
    void *buffer;
    s32 bufferSize;
    s32 unk1C;
    s32 unk20;
} PlayerParams;

extern Player *gMoviePlayer;
extern s32 gMoviePaused;
extern PlayerParams gMoviePlayerParams;

void MovieStart(s32 name, s32 arg1, u8 stereo, u8 mode) {
    f32 x;
    f32 y;
    f32 width;
    f32 height;

    (*(void (**)(char *, s32))0x103E40)(STR_0010C840, name);
    (*(void (**)(void *, s32, s32))0x10199C)(&gMoviePlayerParams, 0, 0x24);
    gMoviePlayerParams.unk20 = arg1;
    if (stereo == 0) {
        gMoviePlayerParams.type = 1;
    } else {
        gMoviePlayerParams.type = 2;
    }
    gMoviePlayerParams.unk1C = 1;
    gMoviePlayerParams.unk4 = 0x3E8000;
    switch (mode) {
    case 0:
        gMoviePlayerParams.width = 320;
        gMoviePlayerParams.height = 240;
        gMoviePlayerParams.unk10 = 3;
        y = 0.0f;
        x = y;
        width = 640.0f;
        height = 480.0f;
        break;
    case 1:
        gMoviePlayerParams.width = 640;
        gMoviePlayerParams.height = 480;
        gMoviePlayerParams.unk10 = 5;
        y = 0.0f;
        x = y;
        width = 640.0f;
        height = 480.0f;
        break;
    case 2:
        gMoviePlayerParams.width = 320;
        gMoviePlayerParams.height = 192;
        gMoviePlayerParams.unk10 = 3;
        x = 0.0f;
        y = 32.0f;
        width = 640.0f;
        height = 384.0f;
        break;
    case 3:
        gMoviePlayerParams.width = 320;
        gMoviePlayerParams.height = 192;
        gMoviePlayerParams.unk10 = 3;
        x = 0.0f;
        y = 48.0f;
        width = 640.0f;
        height = 352.0f;
        break;
    case 4:
        gMoviePlayerParams.width = 640;
        gMoviePlayerParams.height = 240;
        gMoviePlayerParams.unk10 = 5;
        y = 0.0f;
        x = y;
        width = 640.0f;
        height = 480.0f;
        break;
    case 5:
        gMoviePlayerParams.width = 320;
        gMoviePlayerParams.height = 480;
        gMoviePlayerParams.unk10 = 5;
        y = 0.0f;
        x = y;
        width = 640.0f;
        height = 480.0f;
        break;
    case 6:
        gMoviePlayerParams.width = 480;
        gMoviePlayerParams.height = 360;
        gMoviePlayerParams.unk10 = 5;
        y = 0.0f;
        x = y;
        width = 640.0f;
        height = 480.0f;
        break;
    case 7:
    case 8:
        gMoviePlayerParams.width = 640;
        gMoviePlayerParams.height = 192;
        gMoviePlayerParams.unk10 = 5;
        x = 0.0f;
        y = 32.0f;
        width = 640.0f;
        height = 384.0f;
        break;
    case 9:
        gMoviePlayerParams.width = 640;
        gMoviePlayerParams.height = 176;
        gMoviePlayerParams.unk10 = 5;
        x = 0.0f;
        y = 48.0f;
        width = 640.0f;
        height = 352.0f;
        break;
    case 10:
        gMoviePlayerParams.width = 640;
        gMoviePlayerParams.height = 224;
        gMoviePlayerParams.unk10 = 5;
        y = 0.0f;
        x = y;
        width = 640.0f;
        height = 448.0f;
        break;
    }
    gMoviePlayerParams.bufferSize = (*(s32 (**)(PlayerParams *))0x101514)(&gMoviePlayerParams);
    gMoviePlayerParams.buffer = (*(void *(**)(s32))0x1017A8)(gMoviePlayerParams.bufferSize);
    if (gMoviePlayerParams.buffer == NULL) {
        (*(void (**)(void))0x101708)();
    }
    gMoviePlayer = (*(Player *(**)(PlayerParams *))0x10151C)(&gMoviePlayerParams);
    if (gMoviePlayer == NULL) {
        (*(void (**)(void))0x101708)();
    }
    (*(void (**)(Player *, s32))0x1015A8)(gMoviePlayer, 0);
    (*(void (**)(Player *, s32))0x1015B8)(gMoviePlayer, 0xFF);
    (*(void (**)(Player *, s32))0x1015BC)(gMoviePlayer, 0);
    (*(void (**)(Player *, f32, f32))0x1015C8)(gMoviePlayer, x, y);
    (*(void (**)(Player *, f32, f32))0x1015CC)(gMoviePlayer, width, height);
    (*(void (**)(Player *, f32))0x1015D0)(gMoviePlayer, 1.0f);
    gMoviePlayer->vtbl->pause(gMoviePlayer, gMoviePaused);
    gMoviePlayer->vtbl->open(gMoviePlayer, name);
}
