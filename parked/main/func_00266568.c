/* score 3700: a real version; registers of the corner sums differ. */
#include "common.h"

typedef struct  {
    s16 w;
    s16 h;
    s16 cx;
    s16 cy;
    s16 u0;
    s16 v0;
    s16 u1;
    s16 v1;
    s32 unk10;
} Frame;
typedef struct  {
    u8 pad0[0xC];
    f32 sx;
    f32 sy;
    s32 angle;
    s32 unk18;
    Frame *frames;
} Sprite;
typedef struct  {
    Sprite *sprite;
    s32 unk4;
    s32 flags;
} Object;
typedef struct  {
    f32 x;
    f32 y;
    f32 z;
} Point;
typedef struct  {
    f32 x;
    f32 y;
    f32 z;
    f32 u;
    f32 v;
    u32 color;
} Corner;
extern double sin(double);
extern double cos(double);

void thSpriteCalcCorners(Object *obj, Point *pos, s32 index, Corner *out, u32 color) {
    Sprite *sprite = obj->sprite;
    Frame *f = &sprite->frames[index];
    f32 w = f->w * sprite->sx;
    f32 h = f->h * sprite->sy;
    u16 x0;
    u16 x1;
    u16 x2;
    u16 x3;
    u16 y0;
    u16 y1;
    u16 y2;
    u16 y3;
    if ((obj->flags & 1) && (sprite->angle != 0)) {
        f32 a = (sprite->angle * (3.141592 * 2)) / 65536.0;
        f32 c = cos(a);
        f32 s = sin(a);
        f32 top = -(f->cy * sprite->sy);
        f32 left = -(f->cx * sprite->sx);
        f32 bottom = top + h;
        f32 right = left + w;
        x0 = ((u16) ((s32) ((left * c) - (top * s)))) + pos->x;
        x1 = ((u16) ((s32) ((left * c) - (bottom * s)))) + pos->x;
        x2 = ((u16) ((s32) ((right * c) - (top * s)))) + pos->x;
        x3 = ((u16) ((s32) ((right * c) - (bottom * s)))) + pos->x;
        y0 = ((u16) ((s32) ((left * s) + (top * c)))) + pos->y;
        y1 = ((u16) ((s32) ((left * s) + (bottom * c)))) + pos->y;
        y3 = ((u16) ((s32) ((right * s) + (bottom * c)))) + pos->y;
        y2 = ((u16) ((s32) ((right * s) + (top * c)))) + pos->y;
    } else {
        y0 = pos->y - (f->cy * sprite->sy);
        x0 = pos->x - (f->cx * sprite->sx);
        x1 = x0;
        y2 = y0;
        x3 = x0 + w;
        y3 = y0 + h;
        x2 = x3;
        y1 = y3;
    }
    out[0].x = x0;
    out[0].y = y0;
    out[0].u = f->u0 * 0.00392157f;
    out[0].z = pos->z;
    out[0].v = f->v0 * 0.00392157f;
    out[0].color = color;
    out[1].y = y1;
    out[1].v = f->v1 * 0.00392157f;
    out[1].z = pos->z;
    out[2].y = y2;
    out[1].color = color;
    out[2].x = x2;
    out[2].z = pos->z;
    out[1].u = f->u0 * 0.00392157f;
    out[1].x = x1;
    out[2].color = color;
    out[3].u = f->u1 * 0.00392157f;
    out[3].z = pos->z;
    out[2].v = f->v0 * 0.00392157f;
    out[3].x = x3;
    out[3].y = y3;
    do {
    }
    while (0);
    out[3].v = f->v1 * 0.00392157f;
    out[2].u = f->u1 * 0.00392157f;
    out[3].color = color;
}
