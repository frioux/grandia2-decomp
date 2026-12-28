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
    u8 pad0[0x5C];
    f32 value;
} Valued;

/* "one of two values the script keeps", in place of a value's float bits */
#define TWEEN_CURRENT 0x7FFFFFFF
#define TWEEN_KEPT_A 0x7FFFFFFB
#define TWEEN_KEPT_B 0x7FFFFFFA

extern f32 func_002112B0(s32);
extern f32 D_00248FF4;
extern f32 D_00249064;

/* Sets up a scripted change of one value. */
void func_00211DC0(Tween *tween, TweenSource *source, Valued *current) {
    if (source->from == TWEEN_CURRENT) {
        tween->from = current->value;
    } else {
        tween->from = func_002112B0(source->from);
    }
    if (source->to == TWEEN_KEPT_A) {
        tween->to = D_00248FF4;
    } else if (source->to == TWEEN_KEPT_B) {
        tween->to = D_00249064;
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
