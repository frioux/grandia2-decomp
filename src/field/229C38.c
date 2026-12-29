#include "common.h"

typedef struct  {
    u8 unk0;
    u8 unk1;
    u8 side;
    s8 row;
    u8 state;
    s8 value;
} S229C38;
typedef struct  {
    f32 scale;
    f32 y;
} S23B2D8;
typedef struct  {
    f32 x;
    f32 y;
    f32 z;
    s32 color;
} S229Vert;
extern S23B2D8 gWipeSlideTable[];
extern S229Vert *gFieldWorkBuffer;

void WipeDrawSlide(S229C38 *obj) {
    S229Vert *p;
    f32 amount = obj->value;
    f32 width = amount * 20.0f;
    s32 row = ((obj->row << 1) & 2) + (obj->side & 1);
    f32 scale = gWipeSlideTable[row].scale;
    f32 base = gWipeSlideTable[row].y;
    f32 top = 0.0f;
    f32 left;

    p = gFieldWorkBuffer;
    if (640.0f <= width) {
        width = 640.0f;
        obj->state = 2;
    }
    if (amount != top) {
        left = base + (width * scale);
    } else {
        left = base;
    }
    p[0].color = 0;
    p[1].color = 0;
    p[2].color = 0;
    p[3].color = 0;
    p[0].x = left;
    p[0].y = top;
    p[0].z = 0.75f;
    p[1].x = left;
    p[1].y = top + 480.0f;
    p[1].z = 0.75f;
    p[2].x = left + 640.0f;
    p[2].y = top;
    p[2].z = 0.75f;
    p[3].x = left + 640.0f;
    p[3].y = top + 480.0f;
    p[3].z = 0.75f;
    ((void (*)(S229Vert *, s32, s32)) (*((s32 *) 0x1005E4)))(p, 4, 0);
}
