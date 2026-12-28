/* score 1830 - near miss, registers or instruction order differ */
#include "common.h"
#include "slots.h"

typedef struct  {
    f32 x;
    f32 y;
    f32 z;
    s32 color;
} S22A810Vert;
typedef struct  {
    u8 pad0[3];
    s8 kind;
    u8 state;
    s8 amount;
} S22A810;
extern S22A810Vert *D_0023A3D4;

inline static void Strip(S22A810Vert *v, f32 y) {
    v[0].color = 0;
    v[1].color = 0;
    v[2].color = 0;
    v[3].color = 0;
    v[0].x = 0.0f;
    v[0].y = y;
    v[0].z = 0.75f;
    v[1].x = 0.0f;
    v[1].y = y + 240.0f;
    v[1].z = 0.75f;
    v[2].x = 640.0f;
    v[2].y = y;
    v[2].z = 0.75f;
    v[3].x = 640.0f;
    v[3].y = y + 240.0f;
    v[3].z = 0.75f;
    (*((void (**)(S22A810Vert *, s32, s32)) njDrawPolygonSlot))(v, 4, 0);
}

void func_00229EB0(S22A810 *gauge) {
    S22A810Vert *v;
    f32 width;
    f32 amount;
    f32 dir;
    f32 y0;
    f32 y1;
    f32 top;
    f32 bottom;
    s32 kind;
    amount = gauge->amount;
    kind = gauge->kind;
    width = amount * 20.0f;
    v = D_0023A3D4;
    if (240.0f <= width) {
        width = 240.0f;
        gauge->state = 2;
    }
    y1 = 240.0f;
    if (kind & 1) {
        dir = -1.0f;
        y0 = 0.0f;
    } else {
        dir = 1.0f;
        y0 = -240.0f;
        y1 = 480.0f;
    }
    if (amount == 0.0f) {
        top = y0;
        bottom = y1;
    } else {
        bottom = y1 - (width * dir);
        do {
        }
        while (0);
        top = y0 + (width * dir);
    }
    Strip(v, top);
    do {
        Strip(v, bottom);
    }
    while (0);
}
