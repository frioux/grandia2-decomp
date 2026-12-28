/* score 185 - near miss, registers or instruction order differ */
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

void func_0022A810(S22A810 *obj) {
    S22A810Vert *p;
    f32 amount = obj->amount;
    int new_var;
    f32 width = amount * 40.0f;
    s32 row = ((obj->kind << 1) & 2) + (obj->frame & 1);
    f32 scale = D_0023B2D8[row].x;
    f32 base = D_0023B2D8[row].y;
    f32 top = 0.0f;
    f32 left;
    f32 right;
    f32 bottom;
    p = D_0023A3D4;
    if (640.0f <= width) {
        width = 640.0f;
        obj->state = 2;
    }
    if (amount != top) {
        left = base + (width * scale);
    } else {
        left = base;
    }
    bottom = top + 480.0f;
    p[0].color = 0;
    p[1].color = 0;
    p[2].color = 0;
    p[3].color = 0;
    p[3].x = left + 640.0f;
    p[3].y = top + 480.0f;
    p[3].z = 0.75f;
    p[0].x = left;
    p[0].y = 0.0f;
    p[0].z = 0.75f;
    p[1].x = left;
    p[1].y = top + 480.0f;
    p[1].z = 0.75f;
    p[2].x = left + 640.0f;
    p[2].y = 0.0f;
    p[2].z = 0.75f;
    right = left + 640.0f;
    p[0].color = 0;
    p[1].color = 0;
    p[2].color = 0;
    p[3].color = 0;
    p[3].x = right;
    p[3].y = bottom;
    p[3].z = 0.75f;
    p[0].x = left;
    p[0].y = 0.0f;
    p[0].z = 0.75f;
    p[1].x = left;
    p[1].y = bottom;
    p[1].z = 0.75f;
    p[2].x = right;
    p[2].y = 0.0f;
    p[2].z = 0.75f;
    p[0].color = 0;
    p[1].color = 0;
    p[2].color = 0;
    p[3].color = 0;
    p[3].x = (right = left + 640.0f);
    p[3].y = (bottom = top + 480.0f);
    p[3].z = 0.75f;
    p[0].x = left;
    p[0].y = 0.0f;
    p[0].z = 0.75f;
    p[1].x = left;
    p[1].y = bottom;
    p[1].z = 0.75f;
    p[2].x = right;
    p[2].y = 0.0f;
    new_var = 2;
    p[new_var].z = 0.75f;
    right = left + 640.0f;
    bottom = top + 480.0f;
    p[0].color = 0;
    p[1].color = 0;
    p[2].color = 0;
    p[3].color = 0;
    p[3].x = right;
    p[3].y = bottom;
    p[3].z = 0.75f;
    p[0].x = left;
    p[0].y = 0.0f;
    p[0].z = 0.75f;
    p[1].x = left;
    p[1].y = bottom;
    p[1].z = 0.75f;
    p[2].x = right;
    p[2].y = 0.0f;
    p[2].z = 0.75f;
    ((void (*)(S22A810Vert *, s32, s32)) (*((s32 *) 0x1005E4)))(p, 4, 0);
}
