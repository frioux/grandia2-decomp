#include "common.h"

typedef struct {
    s32 unk0;
    s32 owner;
    u8 pad[0x38];
} E;
extern E dbgWidgets[];
extern void dbgWidgetDraw(E *);

void dbgWidgetsDraw(s32 owner) {
    s32 i;

    for (i = 0; i < 0x80; i++) {
        if (dbgWidgets[i].owner == owner) {
            dbgWidgetDraw(&dbgWidgets[i]);
        }
    }
}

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

static __inline__ s32 Round(f32 t) {
    return (t >= 0.0f) ? (t + 0.5f) : (t - 0.5f);
}

void dbgSliderDrag(Slider *s) {
    s32 old;
    s32 at;
    s32 span;
    u32 range;
    f32 pos;

    if (!(dbgPointer.held & 1)) {
        s->flags = (s->flags & (~0x80)) ^ 2;
        return;
    }
    old = s->value;
    if (s->flags & 0x10) {
        at = ((dbgPointer.y / dbgCellHeight) - s->owner->y) - s->y;
        span = s->max - s->min;
        range = s->height - 1;
        pos = (f32)at / (f32)range;
        pos *= span;
        s->value = Round(pos) + s->min;
    } else {
        at = ((dbgPointer.x / dbgCellWidth) - s->owner->x) - s->x;
        span = s->max - s->min;
        range = s->width - 1;
        pos = (f32)at / (f32)range;
        pos *= span;
        s->value = Round(pos) + s->min;
    }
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
