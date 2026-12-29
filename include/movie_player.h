#ifndef MOVIE_PLAYER_H
#define MOVIE_PLAYER_H

/* GR2MOVIE.BIN, the program that plays the movies through the movie
   library's player. */

#include "common.h"
#include "field_draw.h"

/* one of the 128 movies the program knows */
typedef struct {
    u16 volume; /* of the movie before this one in the table, see MovieUpdate */
    u16 unk2;
    s32 name;       /* the file's name */
    u8 id;          /* the number the movie is asked for by */
    u8 monoFormat;  /* 0: one channel */
    u8 unkA;
    u8 unkB;
    u8 inBtlDir; /* the file is in \BTL, not \LOGO */
    u8 format;   /* picture size, see MovieStart */
    u16 endResult;  /* what MovieMain returns when the movie ends */
    u16 skipResult; /* and when it is skipped */
    u8 pad12[2];
} MovieEntry;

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
    s32 unk1C;
    s32 unk20;
} MoviePlayerParams;

/* a line of the staff roll, faded in and out over its stretch of the movie */
typedef struct {
    s16 state; /* 0 waiting, 1 fading in, 2 shown, 3 fading out, -1 end of list */
    s32 start; /* hundredths of a second */
    s32 end;
    u16 texture; /* which rectangle of the staff roll picture */
    u16 unkE;
    s16 x;
    s16 y;
    f32 fadeIn;
    f32 fadeOut;
    f32 alpha;
} StaffRollLine;

typedef struct {
    f32 a, r, g, b;
} StaffRollArgb;

extern MovieEntry gMovieTable[];
extern MoviePlayer *gMoviePlayer;
extern MoviePlayerParams gMoviePlayerParams;
extern s32 gMovieIndex;
extern u8 gStaffRollMovie;
extern u8 gMovieTexList[];

void MovieSplitTime(s32 rate, s32 samples, s32 *hours, s32 *minutes, s32 *seconds, s32 *centis);

#endif
