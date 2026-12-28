#include "common.h"

typedef struct OccEntry {
    s16 timer;
    s16 state;
    u8 pad4[0x12];
    u16 flags;
    u8 pad18[8];
} OccEntry;

typedef struct OccMsg {
    u16 msg;
    u16 pad2;
    f32 pos[3];
} OccMsg;

typedef struct MsgModel {
    u8 pad0[8];
    f32 pos[3];
} MsgModel;

typedef struct MsgChr {
    u8 pad0[0x14];
    f32 vel[3];
    s32 angle;
    MsgModel *model;
} MsgChr;

s32 func_002074E8(void);
void MsgRequest(u16, s32);
MsgChr *func_001CEE38(s32);
f32 func_001F35D8(f32 *, f32 *);

void func_001E7A70(OccEntry *o) {
    OccMsg *s = (OccMsg *)((u8 *)(o) + 0x20);
    MsgChr *e;
    s32 unused[4];

    if (func_002074E8() == 1) {
        return;
    }
    MsgRequest(s->msg, 0);
    if (o->flags & 0x100) {
        e = func_001CEE38(0);
        e->angle = (s32)(func_001F35D8(s->pos, e->model->pos) * 65536.0 / 360.0);
        e->vel[0] = 0;
        e->vel[1] = 0;
        e->vel[2] = 0;
    }
    o->state = 0;
    o->flags &= ~0x30;
}
