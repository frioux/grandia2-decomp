#include "common.h"

typedef struct {
    f32 x;
    f32 y;
    f32 z;
} Vec;

/* one step of a scripted movement: two values and how to go between them */
typedef struct {
    f32 from;
    f32 to;
    s32 unk8;
    s32 unkC;
    s32 unk10;
    f32 distance;
    s32 unk18;
    s32 unk1C;
    s32 unk20;
    s32 unk24;
} Tween;

typedef struct {
    s32 unk0;
    s32 from;
    s32 to;
    s32 unkC;
    s32 unk10;
    s32 unk14;
} TweenSource;

typedef struct {
    u8 pad0[4];
    Vec angles;
} Turned;

typedef struct {
    u8 pad0[0x24];
    void *object;
} Actor;

/* "from here" and "to the leader", in place of a value's float bits */
#define TWEEN_CURRENT 0x7FFFFFFF
#define TWEEN_LEADER 0x7FFFFFFD

extern f32 func_002112B0(s32);
extern Actor *func_001CEE38(s32);
extern void func_0020F620(void *, Vec *);

/* Sets up a scripted turn about one axis. */
void func_00211E90(Tween *tween, s32 axis, TweenSource *source, Turned *current) {
    Vec other;

    if (source->from == TWEEN_CURRENT) {
        switch (axis) {
        case 0:
            tween->from = current->angles.x;
            break;
        case 1:
            tween->from = current->angles.y;
            break;
        case 2:
            tween->from = current->angles.z;
            break;
        }
    } else {
        tween->from = func_002112B0(source->from);
    }
    if (source->to == TWEEN_LEADER) {
        func_0020F620(func_001CEE38(0)->object, &other);
        switch (axis) {
        case 0:
            tween->to = other.x;
            break;
        case 1:
            tween->to = other.y + 180.0;
            break;
        case 2:
            tween->to = other.z;
            break;
        }
    } else {
        tween->to = func_002112B0(source->to);
    }
    tween->unk8 = source->unkC;
    tween->unkC = source->unk10;
    tween->unk10 = source->unk14;
    tween->unk18 = 1;
    tween->distance = tween->to - tween->from;
    tween->unk20 = 1;
    tween->unk1C = 0;
    *(f32 *) &tween->unk24 = 0.0f;
}

typedef struct {
    f32 from;
    f32 to;
    s32 unk8;
    s32 unkC;
    s32 unk10;
    f32 delta;
    s32 unk18;
    s32 unk1C;
    s32 unk20;
    s32 unk24;
} S212000;

typedef struct {
    s32 unk0;
    s32 from;
    s32 to;
    s32 unkC;
    s32 unk10;
    s32 unk14;
} S212000In;

typedef struct {
    u8 pad0[0x20];
    s32 unk20;
} S212000Src;

void CamScrPersInterpStart(S212000 *out, S212000In *in, S212000Src *src) {
    if (in->from == 0x7FFFFFFF) {
        out->from = src->unk20 * 360.0 / 65536.0;
    } else {
        out->from = func_002112B0(in->from);
    }
    out->to = func_002112B0(in->to);
    out->unk8 = in->unkC;
    out->unkC = in->unk10;
    out->unk10 = in->unk14;
    out->unk18 = 1;
    out->delta = out->to - out->from;
    out->unk20 = 1;
    out->unk1C = 0;
    *(f32 *)&out->unk24 = 0.0f;
}
