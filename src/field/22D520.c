#include "common.h"

typedef struct {
    f32 x;
    f32 y;
    u8 pad8[0x20];
} S23B398;

typedef struct {
    s16 first;
    s16 second;
} S249810;

extern S23B398 gMiniGameQuads[];
extern S249810 gMiniGameWins;
extern s16 gMiniGameLevel;
extern void MiniGameQuadDraw(S23B398 *);

void MiniGameDrawMarks(void) {
    s32 i;

    for (i = 0; i < 5; i++) {
        MiniGameQuadDraw(&gMiniGameQuads[i]);
    }
    if (gMiniGameLevel != 0) {
        if (gMiniGameWins.first > 0) {
            gMiniGameQuads[9].x = 177.0f;
            gMiniGameQuads[9].y = 340.0f;
            MiniGameQuadDraw(&gMiniGameQuads[9]);
        }
        if (gMiniGameWins.first >= 2) {
            gMiniGameQuads[9].x = 209.0f;
            MiniGameQuadDraw(&gMiniGameQuads[9]);
        }
    }
    if (gMiniGameWins.second > 0) {
        gMiniGameQuads[9].x = 177.0f;
        gMiniGameQuads[9].y = 40.0f;
        MiniGameQuadDraw(&gMiniGameQuads[9]);
    }
    if (gMiniGameWins.second >= 2) {
        gMiniGameQuads[9].x = 209.0f;
        MiniGameQuadDraw(&gMiniGameQuads[9]);
    }
}
