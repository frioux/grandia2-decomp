#include "common.h"

extern s32 thCnkDrawType;
extern s32 thShapeNodeIndex;
extern s32 thCurrentEasyLightPacket;
extern s32 thCurrentLightPacket;
extern s32 __th_get_pkt_light_e_idx(s32);
extern s32 __th_get_pkt_light_em_pt(s32);
extern s32 __th_get_pkt_light_ga_pt(void);
extern void njMultiMatrix(void *, void *);
extern void thMtxCopy(void *, void *);

void thCnkLightSet(s32 type) {
    thCnkDrawType = type;
    thShapeNodeIndex = 0;
    switch (type) {
    case 22:
    case 30:
        thCurrentEasyLightPacket = __th_get_pkt_light_e_idx(type);
        break;
    case 24:
        thCurrentLightPacket = __th_get_pkt_light_ga_pt();
        break;
    case 32:
    case 34:
        thCurrentLightPacket = __th_get_pkt_light_em_pt(type);
        break;
    }
}

void thMtxMultiplyRev(void *arg0, void *arg1) {
    u8 sp[64];
    thMtxCopy(sp, arg0);
    njMultiMatrix(arg1, sp);
    thMtxCopy(arg0, arg1);
}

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
    f32 z, u0, v0, u1, v1;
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
        f32 top, left, bottom, right;
        left = -(f->cx * sprite->sx);
        top = -(f->cy * sprite->sy);
        bottom = top + h;
        right = left + w;
        x0 = (u16) (s32) (left * c - top * s);
        x1 = (u16) (s32) (left * c - bottom * s);
        x2 = (u16) (s32) (right * c - top * s);
        x3 = (u16) (s32) (right * c - bottom * s);
        y0 = (u16) (s32) (left * s + top * c);
        y1 = (u16) (s32) (left * s + bottom * c);
        y2 = (u16) (s32) (right * s + top * c);
        y3 = (u16) (s32) (right * s + bottom * c);
        x0 += pos->x;
        x1 += pos->x;
        x2 += pos->x;
        x3 += pos->x;
        y0 += pos->y;
        y1 += pos->y;
        y2 += pos->y;
        y3 += pos->y;
    } else {
        x0 = pos->x - (f->cx * sprite->sx);
        y0 = pos->y - (f->cy * sprite->sy);
        x1 = x0;
        y2 = y0;
        x3 = x0 + w;
        y3 = y0 + h;
        x2 = x3;
        y1 = y3;
    }
    u0 = f->u0 * 0.00392157f;
    v0 = f->v0 * 0.00392157f;
    u1 = f->u1 * 0.00392157f;
    v1 = f->v1 * 0.00392157f;
    z = pos->z;
    out[0].x = x0;
    out[0].y = y0;
    out[0].z = z;
    out[0].u = u0;
    out[0].v = v0;
    out[0].color = color;
    out[1].x = x1;
    out[1].y = y1;
    out[1].z = z;
    out[1].u = u0;
    out[1].v = v1;
    out[1].color = color;
    out[2].x = x2;
    out[2].y = y2;
    out[2].z = z;
    out[2].u = u1;
    out[2].v = v0;
    out[2].color = color;
    out[3].x = x3;
    out[3].y = y3;
    out[3].z = z;
    out[3].u = u1;
    out[3].v = v1;
    out[3].color = color;
}
