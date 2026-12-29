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
extern S23B2F8 gWipeDiagonalTable[];
extern S22A810Vert *gFieldWorkBuffer;

void WipeDrawDiagonal(S22A810 *gauge) {
    S22A810Vert *v;
    f32 amount = gauge->amount;
    f32 width = amount * 20.0f;
    s32 row = ((gauge->kind * 4) & 4) + (gauge->frame & 3);
    f32 sx = gWipeDiagonalTable[row].x;
    f32 sy = gWipeDiagonalTable[row].y;
    f32 bx = gWipeDiagonalTable[row].dx;
    f32 by = gWipeDiagonalTable[row].dy;
    f32 left = 0.0f;
    f32 top;
    f32 bottom;
    top = left;
    v = gFieldWorkBuffer;
    if (640.0f <= width) {
        width = 640.0f;
        gauge->state = 2;
    }
    if (amount == top) {
        left = bx;
        top = by;
    } else {
        left = bx + (width * sx);
        top = by + ((width * sy) * 0.75f);
    }
    v[0].color = 0;
    v[1].color = 0;
    bottom = top + 480.0f;
    v[2].color = 0;
    v[3].color = 0;
    v[0].x = left;
    v[0].y = top;
    v[0].z = 0.75f;
    v[1].x = left + 640.0f;
    v[1].y = bottom;
    v[1].z = 0.75f;
    v[2].x = left + 640.0f;
    v[2].y = top - 480.0f;
    v[2].z = 0.75f;
    v[3].x = left + 1280.0f;
    v[3].y = top;
    v[3].z = 0.75f;
    ((void (*)(S22A810Vert *, s32, s32)) (*((s32 *) 0x1005E4)))(v, 4, 0);
}
