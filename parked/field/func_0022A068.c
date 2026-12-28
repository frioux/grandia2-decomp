/* score 1700 - near miss, registers or instruction order differ */
#include "common.h"

typedef struct  {
    f32 x;
    f32 y;
    f32 z;
    s32 color;
} S22A810Vert;
typedef void (*Draw)(S22A810Vert *, s32, s32);
typedef struct  {
    u8 pad0[3];
    s8 kind;
    u8 state;
    s8 amount;
} S22A810;
extern S22A810Vert *D_0023A3D4;

inline static void Strip(S22A810Vert *v, f32 x, s32 color, Draw *draw) {
    v[0].color = color;
    v[1].color = color;
    v[2].color = color;
    v[3].color = color;
    v[0].x = x;
    v[0].y = 0.0f;
    v[0].z = 0.75f;
    v[1].x = x;
    v[1].y = 480.0f;
    v[1].z = 0.75f;
    v[2].x = x + 320.0f;
    v[2].y = 0.0f;
    v[2].z = 0.75f;
    v[3].x = x + 320.0f;
    v[3].y = 480.0f;
    v[3].z = 0.75f;
    ((void (*)(S22A810Vert *, s32, s32)) *(s32 *) draw)(v, 4, 1);
}

void func_0022A068(S22A810 *gauge) {
    S22A810Vert *v;
    f32 width;
    f32 amount;
    f32 dir;
    f32 x0;
    f32 x1;
    f32 left;
    f32 right;
    s32 kind;
    s32 alpha;
    s32 color;
    amount = gauge->amount;
    kind = gauge->kind;
    width = amount * 20.0f;
    v = D_0023A3D4;
    if (320.0f <= width) {
        width = 320.0f;
        gauge->state = 2;
    }
    x1 = 320.0f;
    if (kind & 1) {
        dir = -1.0f;
        x0 = 0.0f;
    } else {
        dir = 1.0f;
        x0 = -320.0f;
        x1 = 640.0f;
    }
    if (amount == 0.0f) {
        left = x0;
        right = x1;
    } else {
        left = x0 + (width * dir);
        right = x1 - (width * dir);
    }
    alpha = 255.0f - (amount * 15.0f);
    if (alpha < 0) {
        alpha = 0;
    }
    color = alpha << 24;
    {
        Draw *draw = (Draw *) 0x1005E4;
        Strip(v, left, color, draw);
        Strip(v, right, color, draw);
    }
}
