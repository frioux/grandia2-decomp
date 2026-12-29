/* The screen fade: start, step and the quad it draws. */
#include "common.h"
#include "battle.h"
#include "slots.h"
#include "btl_actor.h"

#define SET_STATE ((void (**)(s32, s32))njColorBlendingModeSlot)

typedef struct {
    s32 state;
    s32 time;
    s32 duration;
    u8 from[4];
    u8 to[4];
    s32 unk14;
    s32 unk18;
} BtlFade;

typedef union  {
    u32 all;
    struct  {
        u8 b;
        u8 g;
        u8 r;
        u8 a;
    } c;
} Color00117960;

typedef struct  {
    f32 x;
    f32 y;
    f32 z;
    u32 color;
} Corner00117960;

extern BtlFade btlFade;

void BtlFadeDrawQuad(void);

void BtlFadeInit(void) {
    btlFade.state = 0;
    btlFade.unk14 = 8;
    btlFade.unk18 = 6;
}

void BtlFadeStart(s32 a, s32 b, s32 c, s32 d) {
    btlFade.state = a;
    *(s32 *)btlFade.to = c;
    btlFade.duration = d;
    *(s32 *)btlFade.from = b;
    btlFade.time = 0;
}

void BtlFadeUpdate(void) {
    if (btlFade.time < btlFade.duration) {
        btlFade.time++;
    }
}

void BtlFadeDraw(void) {
    if (btlFade.state != 0) {
        if (btlFade.time >= btlFade.duration && btlFade.to[3] == 0) {
            btlFade.state = 0;
            return;
        }
        SET_STATE[0](0, btlFade.unk14);
        SET_STATE[0](1, btlFade.unk18);
        if (btlFade.state == 1) {
            BtlFadeDrawQuad();
        }
        SET_STATE[0](0, 8);
        SET_STATE[0](1, 6);
    }
}

void BtlFadeDrawQuad(void) {
    Corner00117960 corner[4];
    Color00117960 color;
    f32 t = ((f32) btlFade.time) / ((f32) btlFade.duration);
    f32 rest = 1.0f - t;
    color.c.a = (s32) ((btlFade.from[3] * rest) + (btlFade.to[3] * t));
    color.c.r = (s32) ((btlFade.from[2] * rest) + (btlFade.to[2] * t));
    color.c.g = (s32) ((btlFade.from[1] * rest) + (btlFade.to[1] * t));
    color.c.b = (s32) ((btlFade.from[0] * rest) + (btlFade.to[0] * t));
    corner[0].x = corner[1].x = 0.0f;
    corner[0].y = corner[2].y = 0.0f;
    corner[2].x = corner[3].x = 640.0f;
    corner[1].y = corner[3].y = 480.0f;
    corner[0].z = corner[1].z = corner[2].z = corner[3].z = 50.0f / 61.0f;
    corner[0].color = corner[1].color = corner[2].color = corner[3].color = color.all;
    ((s32 (*)(Corner00117960 *, s32, s32)) (*((s32 *) 0x1005E4)))(corner, 4, 1);
}
