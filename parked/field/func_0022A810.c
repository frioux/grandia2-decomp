/* score 955 - 3 instructions fewer than the disc, so the shape of the code differs */
#include "common.h"

typedef struct  {
    f32 x;
    f32 y;
    f32 z;
    s32 color;
} S22A810Vert;
typedef struct  {
    u8 pad0[2];
    u8 frame;
    s8 kind;
    u8 state;
    s8 amount;
} S22A810;
typedef struct  {
    f32 x;
    f32 y;
} S23B2D8;
extern S23B2D8 D_0023B2D8[];
extern S22A810Vert *D_0023A3D4;

void func_0022A810(S22A810 *gauge) {
    S22A810Vert *v;
    f32 left;
    f32 top;
    f32 scale;
    f32 base;
    f32 width;
    f32 amount;
    s32 row;
    amount = gauge->amount;
    width = amount * 40.0f;
    row = ((gauge->kind * 2) & 2) + (gauge->frame & 1);
    scale = D_0023B2D8[row].x;
    base = D_0023B2D8[row].y;
    top = 0.0f;
    v = D_0023A3D4;
    if (640.0f <= width) {
        width = 640.0f;
        gauge->state = 2;
    }
    left = base;
    if (amount != top) {
        left = base + (width * scale);
    }
    v[0].color = 0;
    v[1].color = 0;
    v[2].color = 0;
    v[3].color = 0;
    v[3].x = left + 640.0f;
    v[3].y = top + 480.0f;
    do {
    }
    while (0);
    v[3].z = 0.75f;
    v[0].x = left;
    v[0].y = 0.0f;
    v[0].z = 0.75f;
    v[1].x = left;
    v[1].y = top + 480.0f;
    v[1].z = 0.75f;
    v[2].x = left + 640.0f;
    v[2].y = 0.0f;
    v[2].z = 0.75f;
    (*((void (**)(S22A810Vert *, s32, s32)) 0x1005E4))(v, 4, 0);
}
