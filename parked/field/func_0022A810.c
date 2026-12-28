#include "common.h"

typedef struct {
    f32 x;
    f32 y;
    f32 z;
    s32 color;
} S22A810Vert;

typedef struct {
    u8 pad0[2];
    u8 frame;
    s8 kind;
    u8 state;
    s8 amount;
} S22A810;

typedef struct {
    f32 x;
    f32 y;
} S23B2D8;

extern S23B2D8 D_0023B2D8[][2];
extern S22A810Vert *D_0023A3D4;

void func_0022A810(S22A810 *gauge) {
    S22A810Vert *v;
    f32 x;
    f32 y;
    f32 width;
    f32 amount;
    S23B2D8 *at;

    amount = gauge->amount;
    width = amount * 40.0f;
    at = &D_0023B2D8[(gauge->kind * 2 & 2) + (gauge->frame & 1)][0];
    x = at->x;
    y = at->y;
    v = D_0023A3D4;
    if (640.0f <= width) {
        width = 640.0f;
        gauge->state = 2;
    }
    if (amount != 0.0f) {
        x = y + width * x;
    } else {
        x = y;
    }
    v[0].color = 0;
    v[1].color = 0;
    v[2].color = 0;
    v[3].color = 0;
    v[3].x = x + 640.0f;
    v[3].y = 480.0f;
    v[3].z = 0.75f;
    v[0].x = x;
    v[0].y = 0.0f;
    v[0].z = 0.75f;
    v[1].x = x;
    v[1].y = 480.0f;
    v[1].z = 0.75f;
    v[2].x = x + 640.0f;
    v[2].y = 0.0f;
    v[2].z = 0.75f;
    (*(void (**)(S22A810Vert *, s32, s32))0x1005E4)(v, 4, 0);
}
