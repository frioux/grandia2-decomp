#include "common.h"

typedef struct MotModel {
    u8 pad0[0x32];
    u16 flags;
    u8 pad34[4];
    s16 motion;
    s16 unk3A;
    u8 pad3C[4];
    f32 frame;
    f32 speed;
} MotModel;

typedef struct MotChr {
    u8 pad0[8];
    u16 flags;
    u16 actFlags;
    MotModel *model;
    u8 pad10[0x14];
    MotModel *model2;
} MotChr;

typedef struct OccEntry {
    s16 timer;
    s16 state;
    u8 pad4[0x12];
    u16 flags;
    u8 pad18[8];
} OccEntry;

typedef struct OccMot {
    s16 target;
    s16 id;
    s16 unk4;
    s16 mot;
    s16 loops;
    s16 blend;
    f32 length;
    MotModel *model;
    f32 frame;
    s16 loop;
} OccMot;

MotChr *func_001D51C8(s16);
MotChr *func_0020D248(s16);
MotChr *func_001CEE38(s16);
void func_001E7630(MotModel *, f32);
void func_001E7800(MotModel *, s32, s32);

void func_001EC8F0(OccEntry *o) {
    OccMot *s = (OccMot *)((u8 *)(o) + 0x20);
    MotModel *m;
    MotChr *e;
    s32 n;

    m = s->model;
    if (o->flags & 0x800) {
        return;
    }
    if (s->unk4 > 0) {
        n = (s16)(s->mot | 0x80);
    } else {
        n = s->mot;
    }
    if (m->motion != n) {
        o->timer = 0;
        return;
    }
    if (m->frame != s->frame) {
        o->timer = 0;
        return;
    }
    o->timer = 1;
    if (s->frame < s->length) {
        if (!(m->flags & 0x100)) {
            s->frame += m->speed;
            if (s->frame > s->length) {
                s->frame = s->length;
            }
        }
    } else if (s->loops == 0) {
        s->frame -= s->length;
    } else if (s->loop < s->loops) {
        s->loop++;
        s->frame = 0;
    } else if (!(o->flags & 0x100)) {
        o->timer = 0;
    } else if (!(m->flags & 0x200)) {
        o->timer = 0;
    }
    func_001E7630(m, s->frame);
    if (o->timer != 0) {
        return;
    }
    switch (s->target) {
    case 0:
        func_001E7800(m, 0x400, 0);
        break;
    case 1: {
        MotChr *c = func_001D51C8(s->id);
        c->flags &= ~0x40;
        break;
    }
    case 2:
    case 3:
        if (s->target == 2) {
            e = func_0020D248(s->id);
        } else {
            e = func_001CEE38(s->id);
        }
        e->flags &= ~0x40;
        break;
    }
    func_001E7800(m, 0x1000, 1);
    func_001E7800(m, 0x800, 1);
    func_001E7800(m, 0x100, 0);
    func_001E7800(m, 0x200, 0);
    NO_TAIL_CALL();
}
