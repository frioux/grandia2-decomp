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

extern const Mode titleScreenScale[];
extern s32 titleScreenScaleIndex;


typedef struct {
    u8 unk0[4];
    Point min;
    Point max;
} Box;

void SetScreenScaled(Box *box) {
    box->min.x *= titleScreenScale[titleScreenScaleIndex].x;
    box->max.x *= titleScreenScale[titleScreenScaleIndex].x;
    box->min.y *= titleScreenScale[titleScreenScaleIndex].top;
    box->max.y *= titleScreenScale[titleScreenScaleIndex].top;
    (*(void (**)(Box *))njSetScreenSlot)(box);
}
