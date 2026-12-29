/* Score 60: one load is a slot early. */
#include "common.h"
#include "slots.h"

typedef struct {
    u8 pad0[8];
    f32 pos[3];
    s32 ang[3];
} Model001D8AE8;

typedef struct {
    u8 pad0[0x20];
    s32 heading;
    Model001D8AE8 *model;
} Chr001D8AE8;

typedef struct {
    u8 pad0[0x54];
    void *trail;
} Sub001D8AE8;

typedef struct {
    u16 unk0;
    s16 count;
} Motion001D8AE8;

typedef struct {
    u8 pad0[6];
    u16 unk6;
    u16 flags;
    u8 padA[2];
    Model001D8AE8 *model;
    u8 pad10[4];
    f32 unk14, unk18, unk1C, unk20;
    s32 value;
    s32 unk28;
    f32 unk2C;
    s32 unk30;
    s32 angle;
    f32 pos[3];
    s8 area;
    s8 state;
    u8 pad46[2];
    s16 timer;
    u8 pad4A[2];
    Sub001D8AE8 *sub;
    u8 pad50[0x50];
    Motion001D8AE8 *motions[4];
} Act001D8AE8;

extern void FieldPolarOffset(f32 dist, f32 pitch, f32 yaw, f32 *out);
extern s32 ChrTenantMoveToward(Act001D8AE8 *o, f32 *pos, s32 arg2, s32 arg3);

s32 ChrTenantOpWalkRandomNear(void *arg0, Act001D8AE8 *o, s32 range, s32 arg3) {
    f32 v[4];
    f32 unused[4];
    f32 dist = range;
    Model001D8AE8 *m;
    s32 r;
    s32 r2;

    if (o->state != 0xA) {
        s32 a;

        m = o->model;
        o->state = 0xA;
        o->unk28 = 0;
        o->unk30 = 0;
        o->unk1C = o->unk2C = (arg3 << 1) + 0x40;
        a = 180 - (s32)(m->ang[1] * 360.0 / 65536.0);
        r2 = syRand() % 90 - 44;
        o->angle = a - r2;
        o->flags = (o->flags & 0xFBFF) | 0x2000;
    } else {
        o->flags |= 0x400;
    }
    FieldPolarOffset(dist, 90.0f, o->angle, v);
    o->pos[0] = o->model->pos[0] + v[0] * dist;
    o->pos[1] = 0;
    o->pos[2] = o->model->pos[2] + v[2] * dist;
    ChrTenantMoveToward(o, o->pos, dist, 1);
    if (dist == 1.0f || dist == 0.0f) {
        o->unk20 = o->unk18 = 0.1f;
    }
    if (r == 0) {
        o->state = 0;
        o->flags = (o->flags & 0xDFFF) | 0x400;
        o->timer = 0;
        o->unk6 &= 0xFFFD;
    }
    return r;
}
