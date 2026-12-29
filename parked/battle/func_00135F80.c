/* Parked: score 415. The table rows are addressed in another order. */
#include "common.h"

typedef struct  {
    f32 x;
    f32 y;
    f32 pad[2];
} Point00135F80;
typedef struct  {
    u8 pad0[0x10];
    f32 x;
    f32 y;
    u8 pad18[8];
    f32 dx;
    f32 dy;
} Frame00135F80;
extern f32 D_00168210[4][9];

void func_00135F80(Point00135F80 *out, Frame00135F80 *frame, f32 time, f32 stretch) {
    s32 i;
    f32 x0;
    f32 y0;
    f32 x1;
    f32 y1;
    if (time < 1.0f) {
        i = 1;
    } else
        if (time < 2.0f) {
        i = 2;
    } else
        if (time < 3.0f) {
        i = 3;
    } else
        if (time < 4.0f) {
        i = 4;
    } else
        if (time < 5.0f) {
        i = 5;
    } else
        if (time < 6.0f) {
        i = 6;
    } else
        if (time < 7.0f) {
        i = 7;
    } else {
        i = 8;
    }
    if (time >= 8.0f) {
        time = 1.0f;
    } else {
        time = ((f32 (*)(f32)) (*((s32 *) 0x100678)))(time);
    }
    y0 = ((D_00168210[1][i] - D_00168210[1][i - 1]) * time) + D_00168210[1][i - 1];
    x0 = D_00168210[0][i - 1] + ((D_00168210[0][i] - D_00168210[0][i - 1]) * time);
    x1 = D_00168210[2][i - 1] + ((D_00168210[2][i] - D_00168210[2][i - 1]) * time);
    y1 = ((D_00168210[3][i] - D_00168210[3][i - 1]) * time) + D_00168210[3][i - 1];
    out[0].x = x0;
    out[0].y = y0;
    out[1].x = x0 + ((x1 - x0) * stretch);
    out[1].y = ((y1 - y0) * stretch) + y0;
    out[1].x += ((frame->x + frame->dx) + 0.0f) + 24.0f;
    out[0].y += ((frame->y + frame->dy) + 4.0f) + 24.0f;
    out[0].x += ((frame->x + frame->dx) + 0.0f) + 24.0f;
    out[1].y += ((frame->y + frame->dy) + 4.0f) + 24.0f;
}
