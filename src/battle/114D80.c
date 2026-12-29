#include "common.h"
#include "slots.h"

typedef struct {
    s32 unk0;
    s32 unk4;
    s32 unk8;
    s32 unkC;
    s32 pad10[4];
} Params00114D80;

typedef struct {
    s32 unk0;
    s32 unk4;
    f32 x;
    f32 y;
    f32 width;
    f32 height;
    f32 scale;
} MovieView;

extern s32 btlAbortStatus;
extern s32 btlMovieReady;
extern void *btlMoviePlayer;
extern MovieView btlMovieView;

static inline void MovieViewReset(f32 width, f32 height) {
    btlMovieView.unk0 = 0xFF;
    btlMovieReady = 1;
    btlMovieView.scale = 1.0f;
    btlMovieView.width = width;
    btlMovieView.height = height;
    btlMoviePlayer = NULL;
    btlMovieView.x = 0.0f;
    btlMovieView.y = 0.0f;
    btlMovieView.unk4 = 0;
}

/* Starts the movie system, once, for use in the battle. */
void BtlMovieInit(void) {
    Params00114D80 params;

    if (btlMovieReady == 0 && btlAbortStatus == 0) {
        (*(void (**)(void *, s32, s32))memsetSlot)(&params, 0, sizeof(params));
        params.unk0 = 0x38;
        params.unkC = 2;
        params.unk4 = 0;
        params.unk8 = 1;
        ((s32 (*)(void *))*(s32 *)func_00256A20_2Slot)(&params);
        MovieViewReset(640.0f, 480.0f);
    }
}
