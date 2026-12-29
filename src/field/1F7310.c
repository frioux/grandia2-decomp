#include "common.h"
#pragma oldas
#include "field_movecmd.h"

typedef struct Part {
    u8 pad0[0x32];
    u16 flags;
    u8 pad34[0x38];
    f32 alpha;
    f32 r;
    f32 g;
    f32 b;
} Part;

/* Give a part a colour of its own. */
#define PART_SET_COLOR(p, rgb, a) \
    color = (rgb);                \
    (p)->flags |= 0x40;           \
    (p)->alpha = (a);             \
    v = color & 0xFF;             \
    (p)->b = v;                   \
    color >>= 8;                  \
    v = color & 0xFF;             \
    (p)->g = v;                   \
    color >>= 8;                  \
    v = color & 0xFF;             \
    (p)->r = v

/* One frame of fading a part's colour in, or of making it glow. */
void FldMoveCmdUpdateGlobal4(FldMoveCmd *cmd) {
    FldMoveCmdFade *f;
    Part *p;
    s32 color;
    f32 v;
    f32 alpha;

    switch (cmd->type) {
    case 1:
        f = &cmd->u.fade;
        p = f->part;
        if (cmd->state == 0) {
            if (!(p->flags & 0x40)) {
                cmd->state++;
                PART_SET_COLOR(p, f->color, f->from);
            }
        } else if (f->time == 0 || cmd->state == 2) {
            p->flags &= ~0x40;
            cmd->state = 3;
        } else {
            alpha = p->alpha;
            alpha += (f->to - alpha) / f->time;
            p->alpha = alpha;
            f->time--;
        }
        break;
    case 2:
        f = &cmd->u.fade;
        p = f->part;
        if (cmd->state == 0) {
            cmd->state++;
            if (!(p->flags & 0x40)) {
                PART_SET_COLOR(p, f->color, f->from);
            }
        } else if (f->time == 0 || cmd->state == 2) {
            p->flags &= ~0x40;
            cmd->state = 3;
        } else {
            f32 sign = 1.0f;

            if (cmd->flags & 0x10) {
                sign = -1.0f;
            }
            alpha = p->alpha;
            alpha += sign * ((f->to - f->from) * 0.25f);
            if (f->to <= alpha) {
                cmd->flags |= 0x10;
            }
            if (alpha <= f->from) {
                cmd->flags &= ~0x10;
            }
            p->alpha = alpha;
            f->time--;
        }
        break;
    }
}
