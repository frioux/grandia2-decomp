/* score 1465 - 4 instructions fewer than the disc, so the shape of the code differs */
#include "common.h"

typedef struct {
    u8 unk0;
    u8 unk1;
    u8 side;
    s8 row;
    u8 state;
    s8 value;
} S229C38;

typedef struct {
    f32 scale;
    f32 y;
} S23B2D8;

typedef struct {
    f32 x;
    f32 y;
    f32 z;
    s32 color;
} S229Vert;

extern S23B2D8 D_0023B2D8[];
extern S229Vert *D_0023A3D4;

void func_00229C38(S229C38 *obj) {
    f32 v = obj->value;
    f32 w = v * 20.0f;
    f32 scale;
    f32 y;
    S229Vert *p;
    f32 x0 = 0.0f;
    f32 x1;
    f32 y1;
    S23B2D8 *e;

    e = &D_0023B2D8[(obj->side & 1) + ((obj->row << 1) & 2)];
    y = e->y;
    scale = e->scale;
    p = D_0023A3D4;
    if (640.0f <= w) {
        w = 640.0f;
        obj->state = 2;
    }
    if (v != x0) {
        y = y + w * scale;
    }
    x1 = x0 + 480.0f;
    y1 = y + 640.0f;
    p[0].color = 0;
    p[1].color = 0;
    p[2].color = 0;
    p[3].color = 0;
    p[3].x = y1;
    p[3].y = x1;
    p[3].z = 0.75f;
    p[0].x = y;
    p[0].y = 0.0f;
    p[0].z = 0.75f;
    p[1].x = y;
    p[1].y = x1;
    p[1].z = 0.75f;
    p[2].x = y1;
    p[2].y = 0.0f;
    p[2].z = 0.75f;
    (*(void (**)(S229Vert *, s32, s32))0x1005E4)(p, 4, 0);
}
