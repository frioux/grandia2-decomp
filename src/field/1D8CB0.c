#include "common.h"

typedef struct {
    u8 pad0[8];
    f32 pos[3];
} Model001D8CB0;

typedef struct {
    u8 pad0[0x24];
    Model001D8CB0 *model;
} Chr001D8CB0;

typedef struct {
    u8 pad0[0x24];
    s32 value;
    u8 pad28[0xC];
    s32 angle;
    f32 pos[3];
    u8 pad44;
    s8 state;
    u8 pad46[2];
    s16 timer;
} Act001D8CB0;

extern Chr001D8CB0 *PartyMemberGet(s32 index);
extern s32 ChrTenantMoveToward(Act001D8CB0 *act, f32 *pos, s32 arg2, s32 arg3);
extern s16 gPartyCount;

s32 ChrTenantOpWalkToLeader(void *arg0, Act001D8CB0 *o, s32 arg2, s32 frames) {
    Model001D8CB0 *m;


    if (o->timer > 0) {
        o->timer--;
    } else if (o->state == 11) {
        o->state = 0;
        return 0;
    } else {
        o->state = 11;
        o->timer = frames;
    }
    m = PartyMemberGet(gPartyCount - 1)->model;
    o->pos[0] = m->pos[0];
    o->pos[1] = m->pos[1];
    o->pos[2] = m->pos[2];
    o->angle = o->value * 360.0 / 65536.0;
    return ChrTenantMoveToward(o, o->pos, arg2, 1);
}
