#pragma oldas
#include "common.h"

extern void func_00231788(s32, s32, s32, s32);

void func_00231718(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    s32 ones = arg2 % 10;

    func_00231788(arg0, arg1, arg2 / 10, arg3);
    func_00231788(arg0 + 0x1F, arg1, ones, arg3);
}

typedef struct  {
    f32 x;
    f32 y;
    f32 z;
    f32 s;
    f32 t;
    u32 colour;
} S231788Vertex;

void func_00231788(s32 x, s32 y, s32 digit, s32 mode) {
    S231788Vertex quad[4];
    s32 size;
    if (digit < 8) {
        quad[0].t = 0.0f;
        quad[3].t = 0.125f;
    } else {
        quad[0].t = 0.25f;
        quad[3].t = 0.375f;
    }
    if (digit >= 8) {
        digit -= 8;
    }
    quad[0].s = digit * 0.125;
    quad[3].s = (digit * 0.125) + 0.125;
    switch (mode) {
        case 0:
            size = 0x20;
            break;
        case 1:
            size = 0x40;
            y += 4;
            quad[0].t = quad[0].t + 0.5;
            quad[3].t = quad[3].t + 0.625;
            break;
        case 2:
            size = 0x20;
            quad[0].t = quad[0].t + 0.5;
            quad[3].t = quad[3].t + 0.625;
            break;
    }
    quad[0].x = x;
    quad[0].y = y;
    quad[0].z = 0.5f;
    quad[0].colour = 0xFFFFFFFF;
    quad[1].x = x;
    quad[1].y = y + size;
    quad[1].z = 0.5f;
    quad[1].s = quad[0].s;
    quad[1].t = quad[3].t;
    quad[1].colour = 0xFFFFFFFF;
    quad[2].x = x + 27;
    quad[2].y = y;
    quad[2].z = 0.5f;
    quad[2].s = quad[3].s;
    quad[2].t = quad[0].t;
    quad[2].colour = 0xFFFFFFFF;
    quad[3].x = x + 27;
    quad[3].y = y + size;
    quad[3].z = 0.5f;
    quad[3].colour = 0xFFFFFFFF;
    ((void (*)(S231788Vertex *, s32, s32, s32)) (*((s32 *) 0x10061C)))(quad, 4, 0x64, 1);
}
