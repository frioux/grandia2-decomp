/* score 1000: the two dragging branches share less of their tail than here. */
#include "common.h"
#pragma cc 991111-01
/* G: 8 */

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
    u32 flags;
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
extern Pad D_003F9F20;
extern s32 D_00401924;
extern s32 D_00401928;

inline static s32 Scale(s32 at, u32 range, s32 lo, s32 hi) {
    s32 span = hi - lo;
    f32 t = (((f32) at) / ((f32) range)) * span;
    return ((s32) ((t >= 0.0f) ? (t + 0.5f) : (t - 0.5f))) + lo;
}

void func_00291EE8(Slider *s) {
    s32 old;
    s32 temp_new;
    temp_new = s->flags;
    if (!(D_003F9F20.held & 1)) {
        s->flags = (temp_new & (~0x80)) ^ 2;
        return;
    }
    old = s->value;
    if (temp_new & 0x10) {
        do {
            s->value = Scale(((D_003F9F20.y / D_00401928) - s->owner->y) - s->y, s->height - 1, s->min, s->max);
        }
        while (0);
    } else {
        s->value = Scale(((D_003F9F20.x / D_00401924) - s->owner->x) - s->x, s->width - 1, s->min, s->max);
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
