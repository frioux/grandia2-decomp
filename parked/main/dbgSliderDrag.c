/* score 40: the maximum and the slider length are loaded in the other order. */
#include "common.h"
/* G: 8 */

#pragma cc 991111-01
typedef struct  {
    u8 pad0[0x10];
    s32 x;
    s32 y;
} Owner;
typedef struct Slider {
    s32 unk0;
    Owner *owner;
    s32 x;
    s32 y;
    u32 width;
    u32 height;
    u8 pad18[8];
    s32 flags;
    u8 pad24[8];
    void (*changed)(struct Slider *);
    u8 pad30[4];
    s32 min;
    s32 max;
    s32 value;
} Slider;
typedef struct  {
    s16 x;
    s16 y;
    u16 held;
    u16 unk6;
    u16 pressed;
    u16 unkA;
    u16 unkC;
} Pad;
extern Pad dbgPointer;
extern s32 dbgCellWidth;
extern s32 dbgCellHeight;

static __inline__ s32 Scale(Slider *s, s32 at, u32 range) {
    s32 lo = s->min;
    s32 hi = s->max;
    s32 span = hi - lo;
    f32 t = ((f32)at) / ((f32)range);

    t *= span;
    return ((s32)((t >= 0.0f) ? (t + 0.5f) : (t - 0.5f))) + lo;
}

void dbgSliderDrag(Slider *s) {
    s32 old;
    if (!(dbgPointer.held & 1)) {
        s->flags = (s->flags & (~0x80)) ^ 2;
        return;
    }
    old = s->value;
    do {
        if (s->flags & 0x10) {
            s->value = Scale(s, ((dbgPointer.y / dbgCellHeight) - s->owner->y) - s->y, s->height - 1);
        } else {
            s->value = Scale(s, ((dbgPointer.x / dbgCellWidth) - s->owner->x) - s->x, s->width - 1);
        }
    }
    while (0);
    if (s->value < s->min) {
        s->value = s->min;
    } else
        if (s->max < s->value) {
        s->value = s->max;
    }
    if ((s->changed != 0) && (old != s->value)) {
        s->changed(s);
    }
}
