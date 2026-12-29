/* score 250. The frame step in the first case is scheduled differently. */
#include "common.h"

typedef struct Part {
    s32 unk0;
    u32 flags;
    s32 unk8;
    f32 y;
    u8 pad10[8];
    s32 rot;
    u8 pad1C[0x16];
    u16 drawFlags;
    u8 pad34[2];
    u8 frame;
} Part;

typedef struct Gimmick {
    u8 unk0[4];
    s8 kind;
    s8 open;
    u8 pad6[0xA];
    Part *model;
} Gimmick;

Part *ChrModelGetPartByIndex(void *, s32);

/* Plays one frame of a gimmick giving way; says whether it has finished. */
s32 FldTreasureTakeStep(Gimmick *g, s32 t) {

    s32 kind = g->kind;
    s32 open = g->open;

    switch (kind) {
    case 0:
        if (open == 0) {
            if (t < 20) {
                Part *p = g->model;
                p->y += 5.0f;
                p->drawFlags |= 0x2000;
                p->rot += 0xE38;
                if (p->frame < 10) {
                    p->frame = 0;
                } else {
                    p->frame -= 10;
                }
                return 0;
            }
        } else if (open == 1) {
            if (t < 20) {
                Part *p = ChrModelGetPartByIndex(g->model, 1);
                p->flags &= ~2;
                if (p != 0) {
                    p->rot -= 0x333;
                }
                return 0;
            }
        }
        break;
    case 1:
        if (open == 0) {
            if (t < 20) {
                Part *p = g->model;
                p->y += 5.0f;
                p->rot += 0xE38;
                if (p->frame < 10) {
                    p->frame = 0;
                } else {
                    p->frame -= 10;
                }
                return 0;
            }
        } else {
            Part *p = ChrModelGetPartByIndex(g->model, 1);
            if (t < 20) {
                p->flags ^= 8;
                return 0;
            }
            p->flags |= 8;
            return 1;
        }
        break;
    }
    return 1;
}
