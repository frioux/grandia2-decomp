/* Movies in the battle (src/battle/movie.c). */
#ifndef BTL_MOVIE_H
#define BTL_MOVIE_H

#include "common.h"
#include "movie_player.h"
#include "slots.h"

/* the movie library, through the main executable's table */
#define MOV(ret, args, slot) ((ret (*)args)*(s32 *)slot)
#define movLibraryInit MOV(s32, (void *), func_00256A20_2Slot)
#define movWorkSize MOV(s32, (MoviePlayerParams *), func_002564F0_2Slot)
#define movCreate MOV(MoviePlayer *, (MoviePlayerParams *), func_00256558_2Slot)
#define movSetErrorCallback \
    MOV(void, (void (*)(MoviePlayer **, char *), MoviePlayer **), func_00256750_2Slot)
#define movSetVisible MOV(void, (MoviePlayer *, s32), movSetVisibleSlot)
#define movSetBrightness MOV(void, (MoviePlayer *, s32), movSetBrightnessSlot)
#define movSetDarkness MOV(void, (MoviePlayer *, s32), movSetDarknessSlot)
#undef movSetPositionFn
#define movSetPositionFn MOV(void, (MoviePlayer *, f32, f32), movSetPositionSlot)
#define movSetSize MOV(void, (MoviePlayer *, f32, f32), movSetSizeSlot)
#define movSetDepth MOV(void, (MoviePlayer *, f32), movSetDepthSlot)
#define movSetCorner MOV(void, (MoviePlayer *, s32 corner, f32 x, f32 y, f32 depth), func_00256BA0_2Slot)
/* does nothing */
#define func_00256A70 MOV(void, (MoviePlayer *, s32), func_00256A70_2Slot)

extern void BtlMovieInit(void);
extern void BtlMovieExit(void);
extern void BtlMovieUpdate(void);
extern void BtlMoviePlay(s32 file, s32 type);

#endif
