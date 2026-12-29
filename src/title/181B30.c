#include "common.h"
#include "slots.h"

typedef struct {
    f32 x;
    f32 y;
} Point;

typedef struct {
    u8 unk0[8];
    f32 x;
    f32 top;
    f32 bottom;
} Mode;

extern Mode titleScreenScale[];
extern s32 titleScreenScaleIndex;

void ScreenUnscalePoint(s32 arg0, s32 arg1, Point *point) {
    (*(void (**)(void))njProjectScreenSlot)();
    {
        f32 x = point->x;
        f32 y = point->y;

        x /= titleScreenScale[titleScreenScaleIndex].x;
        y /= titleScreenScale[titleScreenScaleIndex].bottom;
        point->x = x;
        point->y = y;
    }
}
