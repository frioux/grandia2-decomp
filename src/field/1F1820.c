#include "common.h"

typedef struct MotModel {
    u8 pad0[0x44];
    f32 speed;
} MotModel;

typedef struct MotChr {
    u8 pad0[8];
    u16 flags;
    u8 padA[0x1A];
    s32 angle;
} MotChr;

typedef struct MotEnemy {
    u8 pad0[8];
    u16 flags;
    u8 padA[0x16];
    s32 angle;
} MotEnemy;

typedef struct OccEntry {
    s16 timer;
    s16 state;
    u8 pad4[0x12];
    u16 flags;
    u8 pad18[8];
} OccEntry;

typedef struct OccWalk {
    s16 kind;
    s16 id;
    s16 unk4;
    s16 unk6;
    s16 mot;
    s16 turning;
    s16 turn;
    s16 unkE;
    s32 unk10;
    f32 endSpeed;
    MotModel *model;
    f32 turnStep;
    f32 length;
    f32 frame;
} OccWalk;

MotChr *func_001D51C8(s16);
MotEnemy *func_0020D248(s16);
MotEnemy *func_001CEE38(s16);
void func_001E7620(MotModel *, s32);
void func_001E7630(MotModel *, f32);
void func_001E7800(MotModel *, s32, s32);

void func_001F1820(OccEntry *o) {
    OccWalk *s = (OccWalk *)((u8 *)(o) + 0x20);
    MotModel *m = s->model;
    MotChr *e = 0;
    MotEnemy *f = 0;
    s32 n;

    switch (((OccWalk *)((u8 *)(o) + 0x20))->kind) {
    case 1:
        e = func_001D51C8(s->id);
        break;
    case 2:
    case 3:
        if (s->kind == 2) {
            f = func_0020D248(s->id);
        } else {
            f = func_001CEE38(s->id);
        }
        break;
    }
    s->frame += m->speed;
    if (s->length < s->frame) {
        if (s->turn != 0) {
            if (e != 0) {
                e->angle += (s32)((double)s->turn * 65536.0 / 360.0);
            } else if (f != 0) {
                f->angle += (s32)((double)s->turn * 65536.0 / 360.0);
            }
        }
        if (o->flags & 0x200) {
            if (s->endSpeed >= 0.099) {
                m->speed = s->endSpeed;
            }
        }
        n = s->mot;
        if (n != 0) {
            if (s->unk4 > 0) {
                n = (s16)(s->mot | 0x80);
            }
        } else {
            n = 1;
            if (e != 0) {
                e->flags &= ~0x40;
            }
            if (f != 0) {
                f->flags &= ~0x40;
            }
        }
        func_001E7620(m, n);
        func_001E7630(m, 0.0f);
        func_001E7800(m, 0x1000, 1);
        o->timer = 0;
    } else {
        func_001E7630(m, s->frame);
        if (s->turning != 0) {
            if (e != 0) {
                e->angle += (s32)(s->turnStep * 65536.0 / 360.0);
            } else if (f != 0) {
                f->angle += (s32)(s->turnStep * 65536.0 / 360.0);
            }
        }
        o->timer = 1;
    }
}
