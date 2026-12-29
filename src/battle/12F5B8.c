#include "common.h"

extern void BattleFree(void *);
extern void FxTraceStripFree(s32);
extern s32 fxUnitTraces;

void FxTraceStopAll(s32 arg0) {
    void **temp_s1;
    void *temp_s0;
    temp_s1 = (s32 *) ((arg0 * 4) + ((u8 *) (&fxUnitTraces)));
    temp_s0 = *temp_s1;
    if (temp_s0 != 0) {
        FxTraceStripFree(*((s32 *) (((u8 *) temp_s0) + 0x24)));
        FxTraceStripFree(*((s32 *) (((u8 *) temp_s0) + 0x28)));
        BattleFree(*temp_s1);
        *temp_s1 = 0;
    }
}

typedef struct {
    f32 x, y, z;
} Vec0012F618;

typedef struct {
    s32 steps;
    Vec0012F618 eye;        /* +0x4 */
    s32 roll;               /* +0x10 */
    Vec0012F618 at;         /* +0x14 */
    f32 frame;              /* +0x20 */
} Move0012F618;

typedef struct {
    s32 unk0;
    u32 frames;             /* +0x4 */
} Anim0012F618;

typedef struct {
    u8 pad0[0x28];
    Anim0012F618 *anim;     /* +0x28 */
    u8 pad2C[0xC];
    f32 frame;              /* +0x38 */
    u8 pad3C[0x44];
    Vec0012F618 eye;        /* +0x80 */
    u8 pad8C[0x1C];
    s32 roll;               /* +0xA8 */
    u8 padAC[8];
    Vec0012F618 at;         /* +0xB4 */
} View0012F618;

extern void FxTraceRecordPoints(Move0012F618 *, View0012F618 *, s32);

/* Takes the view to where `move` says, in that many steps. */
void FxTraceUnitUpdate(Move0012F618 *move, View0012F618 *view) {
    Vec0012F618 eye;
    Vec0012F618 at;
    s32 roll;
    f32 frame;
    f32 t;
    s32 i;
    s32 turn;

    if (move->steps == 1) {
        FxTraceRecordPoints(move, view, 1);
        return;
    }
    eye = view->eye;
    roll = view->roll;
    frame = view->frame;
    at = view->at;
    for (i = 1; i < move->steps; i++) {
        t = (f32)i / (f32)move->steps;
        view->eye.x = (eye.x - move->eye.x) * t + move->eye.x;
        view->eye.y = (eye.y - move->eye.y) * t + move->eye.y;
        view->eye.z = (eye.z - move->eye.z) * t + move->eye.z;
        turn = (roll & 0xFFFF) - (move->roll & 0xFFFF);
        if (turn > 0x8000) {
            turn -= 0x10000;
        } else if (turn < -0x8000) {
            turn += 0x10000;
        }
        view->roll = (f32)turn * t + (f32)move->roll;
        view->at.x = (at.x - move->at.x) * t + move->at.x;
        view->at.y = (at.y - move->at.y) * t + move->at.y;
        view->at.z = (at.z - move->at.z) * t + move->at.z;
        if (move->frame <= frame) {
            view->frame = (frame - move->frame) * t + move->frame;
        } else {
            view->frame = t * 0.5f + move->frame;
            if ((f32)view->anim->frames - 1.0f < view->frame) {
                view->frame = (f32)view->anim->frames - 1.0f;
            }
        }
        FxTraceRecordPoints(move, view, 0);
    }
    view->eye = eye;
    move->eye = view->eye;
    view->roll = roll;
    move->roll = roll;
    view->at = at;
    move->at = view->at;
    view->frame = frame;
    move->frame = frame;
    FxTraceRecordPoints(move, view, 1);
}
