/* score 95 - near miss, registers or instruction order differ */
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
    f32 dx;
    f32 dy;
} S23B2F8;
extern S23B2F8 D_0023B2F8[];
extern S22A810Vert *D_0023A3D4;

void func_00229D58(S22A810 *gauge) {
    S22A810Vert *v;
    f32 left;
    f32 top;
    float new_var;
    f32 sx;
    f32 sy;
    f32 bx;
    f32 by;
    f32 width;
    f32 amount;
    s32 row;
    amount = gauge->amount;
    width = amount * 20.0f;
    row = ((gauge->kind * 4) & 4) + (gauge->frame & 3);
    sx = D_0023B2F8[row].x;
    sy = D_0023B2F8[row].y;
    bx = D_0023B2F8[row].dx;
    by = D_0023B2F8[row].dy;
    left = 0.0f;
    v = D_0023A3D4;
    if (640.0f <= width) {
        width = 640.0f;
        gauge->state = 2;
    }
    if (amount == left) {
        left = bx;
        top = by;
    } else {
        left = bx + (width * sx);
        top = by + ((width * sy) * 0.75f);
    }
    v[0].color = 0;
    new_var = top + 480.0f;
    v[1].color = 0;
    v[2].color = 0;
    v[3].color = 0;
    v[0].x = left;
    v[0].y = top;
    v[0].z = 0.75f;
    v[1].x = left;
    v[1].y = new_var;
    v[1].z = 0.75f;
    v[2].x = left + 640.0f;
    v[2].y = top - 480.0f;
    v[2].z = 0.75f;
    v[3].x = left + 1280.0f;
    v[3].y = top;
    v[3].z = 0.75f;
    ((void (*)(S22A810Vert *, s32, s32)) (*((s32 *) 0x1005E4)))(v, 4, 0);
}
