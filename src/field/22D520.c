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

extern S23B398 D_0023B398[];
extern S249810 D_249810;
extern s16 D_0023B382;
extern void MiniGameQuadDraw(S23B398 *);

void func_0022D520(void) {
    s32 i;

    for (i = 0; i < 5; i++) {
        MiniGameQuadDraw(&D_0023B398[i]);
    }
    if (D_0023B382 != 0) {
        if (D_249810.first > 0) {
            D_0023B398[9].x = 177.0f;
            D_0023B398[9].y = 340.0f;
            MiniGameQuadDraw(&D_0023B398[9]);
        }
        if (D_249810.first >= 2) {
            D_0023B398[9].x = 209.0f;
            MiniGameQuadDraw(&D_0023B398[9]);
        }
    }
    if (D_249810.second > 0) {
        D_0023B398[9].x = 177.0f;
        D_0023B398[9].y = 40.0f;
        MiniGameQuadDraw(&D_0023B398[9]);
    }
    if (D_249810.second >= 2) {
        D_0023B398[9].x = 209.0f;
        MiniGameQuadDraw(&D_0023B398[9]);
    }
}
