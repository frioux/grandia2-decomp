/* The movie player object: what the main executable (src/main/mov_api.c)
 * hands out and the movie program drives. */
#ifndef MOVIE_API_H
#define MOVIE_API_H

#include "common.h"

typedef struct MoviePlayerVtbl MoviePlayerVtbl;

typedef struct {
    MoviePlayerVtbl *vtbl;
} MoviePlayer;

struct MoviePlayerVtbl {
    u8 pad0[0x14];
    void (*destroy)(MoviePlayer *);
    void (*start)(MoviePlayer *, s32 name);
    void (*stop)(MoviePlayer *);
    s32 (*getStatus)(MoviePlayer *);
    void (*getTime)(MoviePlayer *, s32 *samples, s32 *rate);
    void (*pause)(MoviePlayer *, s32);
    void (*setVolume)(MoviePlayer *, s32);
};

/* what the player is created from */
typedef struct {
    s32 type;
    s32 maxBitsPerSecond;
    s32 width;
    s32 height;
    s32 frameBuffers;
    void *work;
    s32 workSize;
    s32 unk1C;          /* 1; never read by the player */
    s32 blend;          /* not 0: the picture is drawn blended */
} MoviePlayerParams;

#endif
