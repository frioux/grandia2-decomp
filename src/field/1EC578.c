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

MotModel *func_0020DD80(s16);
MotChr *func_001D51C8(s16);
MotChr *func_0020D248(s16);
MotChr *func_001CEE38(s16);
void func_001E3F18(OccEntry *);
void func_001E7620(MotModel *, s32);
void func_001E7800(MotModel *, s32, s32);
f32 func_001E7798(MotModel *);
void func_001E7630(MotModel *, f32);

void func_001EC578(OccEntry *o) {
    OccMot *s = (OccMot *)((u8 *)(o) + 0x20);
    MotModel *m;
    MotChr *e;

    switch (((OccMot *)((u8 *)(o) + 0x20))->target) {
    case 0:
        m = func_0020DD80(s->id);
        if (m == 0) {
            func_001E3F18(o);
            return;
        }
        break;
    case 1:
        e = func_001D51C8(s->id);
        {
            MotModel *t;
            if (e == 0 || (t = e->model) == 0) {
                func_001E3F18(o);
                return;
            }
            m = t;
        }
        e->flags |= 0x40;
        break;
    case 2:
    case 3:
        if (s->target == 2) {
            e = func_0020D248(s->id);
        } else {
            e = func_001CEE38(s->id);
        }
        if (e == 0) {
            func_001E3F18(o);
            return;
        }
        m = e->model2;
        e->flags |= 0x40;
        break;
    default:
        func_001E3F18(o);
        return;
    }
    if (o->flags & 0x800) {
        {
            s32 n;
            if (s->unk4 > 0) {
                n = (s16)(s->mot | 0x80);
            } else {
                n = s->mot;
            }
            func_001E7620(m, n);
        }
        func_001E7800(m, 0x400, 1);
        func_001E7800(m, 0x1000, 1);
        if (o->flags & 0x100) {
            func_001E7800(m, 0x200, 1);
            func_001E7800(m, 0x800, 0);
        } else {
            func_001E7800(m, 0x200, 0);
            func_001E7800(m, 0x800, 1);
        }
        s->length = func_001E7798(m);
        if (o->flags & 0x200) {
            s->frame = s->length;
            func_001E7800(m, 0x200, 1);
            func_001E7800(m, 0x800, 0);
        } else {
            s->frame = 0;
        }
        func_001E7630(m, s->frame);
        if (s->loops != 0) {
            o->timer = (s->length + 1.0f) * s->loops - 1.0f;
        } else {
            o->timer = s->length + 1.0f;
        }
        o->timer = o->timer / m->speed;
    } else {
        {
            s32 n;
            if (s->unk4 > 0) {
                n = (s16)(s->mot | 0x80);
            } else {
                n = s->mot;
            }
            func_001E7620(m, n);
        }
        func_001E7800(m, 0xC00, 1);
        func_001E7800(m, 0x1000, 0);
        if (o->flags & 0x100) {
            func_001E7800(m, 0x200, 1);
        } else {
            func_001E7800(m, 0x200, 0);
        }
        s->length = func_001E7798(m);
        if (o->flags & 0x200) {
            s->frame = s->length;
            func_001E7800(m, 0x200, 1);
        } else {
            s->frame = 0;
        }
        func_001E7630(m, s->frame);
        s->model = m;
        s->loop = 1;
        o->timer = 1;
    }
}
