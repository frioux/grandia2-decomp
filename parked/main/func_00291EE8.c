/* score 45: the registers of the maximum and the span are swapped. */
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

inline static s32 Scale(s32 at, s32 lo, s32 hi, u32 range) {
    s32 span = hi - lo;
    f32 t = ((f32) at) / ((f32) range);
    t *= span;
    return ((s32) ((t >= 0.0f) ? (t + 0.5f) : (t - 0.5f))) + lo;
}

void func_00291EE8(Slider *s) {
    s32 old;
    if (!(dbgPointer.held & 1)) {
        s->flags = (s->flags & (~0x80)) ^ 2;
        return;
    }
    old = s->value;
    do {
        if (s->flags & 0x10) {
            s->value = Scale(((dbgPointer.y / dbgCellHeight) - s->owner->y) - s->y, s->min, s->max, s->height - 1);
        } else {
            s->value = Scale(((dbgPointer.x / dbgCellWidth) - s->owner->x) - s->x, s->min, s->max, s->width - 1);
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
