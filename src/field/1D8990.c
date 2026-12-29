#include "common.h"
#include "slots.h"

typedef struct {
    u8 pad0[8];
    f32 pos[3];
    s32 ang[3];
} Model001D8990;

typedef struct {
    u8 pad0[0x20];
    s32 heading;
    Model001D8990 *model;
} Chr001D8990;

typedef struct {
    u8 pad0[0x54];
    void *trail;
} Sub001D8990;

typedef struct {
    u16 unk0;
    s16 count;
} Motion001D8990;

typedef struct {
    u8 pad0[6];
    u16 unk6;
    u16 flags;
    u8 padA[2];
    Model001D8990 *model;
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
    Sub001D8990 *sub;
    u8 pad50[0x50];
    Motion001D8990 *motions[4];
} Act001D8990;

extern void FieldPolarOffset(f32 *out, f32 dist, f32 pitch, f32 yaw);
extern s32 ChrTenantMoveToward(Act001D8990 *o, f32 *pos, s32 arg2, s32 arg3);

s32 ChrTenantOpWalkRandomDir(void *arg0, Act001D8990 *o, s32 range, s32 frames) {
    f32 v[4];
    f32 unused[4];
    f32 dist;
    s32 r2;
    Model001D8990 *m;

    if (o->timer > 0) {
        o->timer--;
    } else if (o->state == 9) {
        o->state = 0;
        return 0;
    } else {
        s32 a;

        o->state = 9;
        o->timer = frames;
        a = 180 - (s32)(o->model->ang[1] * 360.0 / 65536.0);
        r2 = syRand() % 180 - 89;
        o->angle = a - r2;
    }
    dist = range;
    FieldPolarOffset(v, dist, 90.0f, o->angle);
    m = o->model;
    o->pos[0] = m->pos[0] + v[0] * dist;
    o->pos[1] = m->pos[1];
    o->pos[2] = m->pos[2] + v[2] * dist;
    ChrTenantMoveToward(o, o->pos, range, 1);
    return 1;
}
