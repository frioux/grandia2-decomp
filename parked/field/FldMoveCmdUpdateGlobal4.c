#pragma nosched
/* score 2020. The colour unpacking and the pointer registers differ. */
#include "common.h"

typedef struct Part {
    u8 pad0[0x32];
    u16 flags;
    u8 pad34[0x38];
    f32 alpha;
    f32 r;
    f32 g;
    f32 b;
} Part;
typedef struct Anim {
    Part *part;
    s32 color;
    f32 from;
    f32 to;
    s16 time;
} Anim;
typedef struct Gimmick {
    u8 unk0[3];
    s8 kind;
    s8 state;
    u8 flags;
    u8 pad6[6];
    Anim anim;
} Gimmick;

inline static void SetColor(Part *p, s32 c, f32 a) {
    f32 r;
    f32 g;
    f32 b;
    p->flags |= 0x40;
    r = c & 0xFF;
    c >>= 8;
    g = c & 0xFF;
    c >>= 8;
    b = c & 0xFF;
    p->alpha = a;
    p->b = r;
    p->g = g;
    p->r = b;
}

void FldMoveCmdUpdateGlobal4(Gimmick *g) {
    switch (g->kind) {
        case 1: {
            Anim *a = &g->anim;
            Part *p = a->part;
            s32 state = g->state;
            if (state == 0) {
                if (!(p->flags & 0x40)) {
                    g->state++;
                    SetColor(p, a->color, a->from);
                }
            } else
                if ((a->time == 0) || (state == 2)) {
                p->flags &= ~0x40;
                g->state = 3;
            } else {
                f32 d = a->time;
                a->time--;
                p->alpha += (a->to - p->alpha) / d;
            }
            break;
        }
        case 2: {
            Anim *a = &g->anim;
            Part *p = a->part;
            s32 state = g->state;
            if (state == 0) {
                g->state++;
                do {
                    if (!(p->flags & 0x40)) {
                        SetColor(p, a->color, a->from);
                    }
                }
                while (0);
            } else
                if ((a->time == 0) || (state == 1)) {
                p->flags &= ~0x40;
                g->state = 3;
            } else {
                f32 sign = 1.0f;
                f32 to;
                f32 from;
                f32 v;
                to = a->to;
                if (g->flags & 0x10) {
                    sign = -1.0f;
                }
                from = a->from;
                v = p->alpha;
                v += sign * ((to - from) * 0.25f);
                if (to <= v) {
                    g->flags |= 0x10;
                    from = a->from;
                }
                if (v <= from) {
                    g->flags &= ~0x10;
                }
                p->alpha = v;
                a->time--;
            }
            break;
        }
    }
}
