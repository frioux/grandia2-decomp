/* Parked: score 170 (levers). */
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
    s32 unk8;
    s32 unkC;
    f32 width;
    f32 height;
    f32 scale;
} Screen00114D80;

extern s32 D_00161884;
extern s32 D_00161894;
extern s32 btlMoviePlayer;
extern Screen00114D80 btlMovieView;

void func_00114D80(void) {
    Params00114D80 params;
    if ((D_00161894 == 0) && (D_00161884 == 0)) {
        (*((void (**)(void *, s32, s32)) memsetSlot))(&params, 0, sizeof(params));
        params.unk0 = 0x38;
        params.unkC = 2;
        params.unk4 = 0;
        params.unk8 = 1;
        do {
        }
        while (0);
        (*((void (**)(void *)) func_00256A20_2Slot))(&params);
        btlMovieView.unk0 = 0xFF;
        D_00161894 = 1;
        btlMovieView.width = 640.0f;
        btlMovieView.height = 480.0f;
        btlMovieView.scale = 1.0f;
        btlMoviePlayer = 0;
        do {
            btlMovieView.unk4 = 0;
        }
        while (0);
        btlMovieView.unk8 = 0;
        btlMovieView.unkC = 0;
    }
}
