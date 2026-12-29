#include "common.h"
#include "slots.h"

typedef struct {
    s32 state;
    s32 unk4;
    s32 unk8;
    u8 padC[7];
    u8 unk13;
    s32 unk14;
    s32 unk18;
} Unk16CC10;

extern Unk16CC10 D_16CC10;
extern void func_00117960(void);

#define SET_STATE ((void (**)(s32, s32))njColorBlendingModeSlot)

void func_00117890(void) {
    if (D_16CC10.state != 0) {
        if (D_16CC10.unk4 >= D_16CC10.unk8 && D_16CC10.unk13 == 0) {
            D_16CC10.state = 0;
            return;
        }
        SET_STATE[0](0, D_16CC10.unk14);
        SET_STATE[0](1, D_16CC10.unk18);
        if (D_16CC10.state == 1) {
            func_00117960();
        }
        SET_STATE[0](0, 8);
        SET_STATE[0](1, 6);
    }
}

typedef struct  {
    s32 unk0;
    s32 time;
    s32 duration;
    u8 from[4];
    u8 to[4];
} Fade00117960;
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
extern Fade00117960 D_0016CC10;

void func_00117960(void) {
    Corner00117960 corner[4];
    Color00117960 color;
    f32 t = ((f32) D_0016CC10.time) / ((f32) D_0016CC10.duration);
    f32 rest = 1.0f - t;
    color.c.a = (s32) ((D_0016CC10.from[3] * rest) + (D_0016CC10.to[3] * t));
    color.c.r = (s32) ((D_0016CC10.from[2] * rest) + (D_0016CC10.to[2] * t));
    color.c.g = (s32) ((D_0016CC10.from[1] * rest) + (D_0016CC10.to[1] * t));
    color.c.b = (s32) ((D_0016CC10.from[0] * rest) + (D_0016CC10.to[0] * t));
    corner[0].x = corner[1].x = 0.0f;
    corner[0].y = corner[2].y = 0.0f;
    corner[2].x = corner[3].x = 640.0f;
    corner[1].y = corner[3].y = 480.0f;
    corner[0].z = corner[1].z = corner[2].z = corner[3].z = 50.0f / 61.0f;
    corner[0].color = corner[1].color = corner[2].color = corner[3].color = color.all;
    ((s32 (*)(Corner00117960 *, s32, s32)) (*((s32 *) 0x1005E4)))(corner, 4, 1);
}
