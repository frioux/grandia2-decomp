#include "common.h"
#include "slots.h"

typedef struct {
    u8 pad0[8];
    f32 pos[3];
    s32 ang[3];
} Model001D80C0;

typedef struct {
    u8 pad0[0x20];
    s32 heading;
    Model001D80C0 *model;
} Chr001D80C0;

typedef struct {
    u8 pad0[0x54];
    void *trail;
} Sub001D80C0;

typedef struct {
    u16 unk0;
    s16 count;
} Motion001D80C0;

typedef struct {
    u8 pad0[6];
    u16 unk6;
    u16 flags;
    u8 padA[2];
    Model001D80C0 *model;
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
    Sub001D80C0 *sub;
    u8 pad50[0x50];
    Motion001D80C0 *motions[4];
} Act001D80C0;

extern Chr001D80C0 *PartyMemberGet(s32 index);
extern s16 gPartyCount;
extern void FieldPolarOffset(f32 *out, f32 dist, f32 pitch, f32 yaw);
extern s32 ChrTenantMoveToward(Act001D80C0 *o, f32 *pos, s32 arg2, s32 arg3);

s32 ChrTenantOpChaseLeader(void *arg0, Act001D80C0 *o, s32 mode, s32 arg3) {
    f32 unused[2][4];
    f32 v[4];
    Chr001D80C0 *t;
    Model001D80C0 *m;
    f32 yaw;
    f32 dist;

    if (o->state != 6) {
        o->state = 6;
        if (mode == 1) {
            t = PartyMemberGet(gPartyCount - 1);
        } else {
            t = PartyMemberGet(0);
        }
        switch (mode) {
        case 0:
            m = t->model;
            o->pos[0] = m->pos[0];
            o->pos[1] = m->pos[1] + 64.0f;
            o->pos[2] = m->pos[2];
            break;
        case 1:
            m = t->model;
            o->pos[0] = m->pos[0];
            o->pos[1] = m->pos[1] + 64.0f;
            o->pos[2] = m->pos[2];
            break;
        case 2:
            yaw = t->heading * 360.0 / 65536.0 * -1.0 - 135.0;
            dist = njSqrt(45000.0f);
            FieldPolarOffset(v, dist, 90.0f, yaw);
            m = t->model;
            o->pos[0] = m->pos[0] + v[0];
            o->pos[1] = m->pos[1] + 64.0f;
            o->pos[2] = m->pos[2] + v[2];
            break;
        case 3:
            yaw = t->heading * 360.0 / 65536.0 * -1.0 + 135.0;
            dist = njSqrt(45000.0f);
            FieldPolarOffset(v, dist, 90.0f, yaw);
            m = t->model;
            o->pos[0] = m->pos[0] + v[0];
            o->pos[1] = m->pos[1] + 64.0f;
            o->pos[2] = m->pos[2] + v[2];
            break;
        }
    }
    o->angle = o->value * 360.0 / 65536.0;
    return ChrTenantMoveToward(o, o->pos, arg3, 1);
}
