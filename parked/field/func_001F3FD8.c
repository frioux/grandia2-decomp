/* score 355. The part pointer is copied to another register before use. */
#include "common.h"

typedef struct Part {
    s32 unk0;
    u32 flags;
    u8 pad8[0x10];
    s32 rot;
} Part;

typedef struct Gimmick {
    u8 unk0[4];
    s8 kind;
    s8 open;
    s16 flag;
    u16 state;
    u8 padA[6];
    void *model;
    u8 pad14[8];
} Gimmick;

typedef struct Gimmicks {
    s32 count;
    Gimmick items[1];
} Gimmicks;

extern Gimmicks *gFldTreasureList;

s32 SaveFlagTest(s32);
Part *ChrModelGetPartByIndex(void *, s32);

static inline void Shut(Part *p) {
    p->flags &= ~2;
    p->rot -= 0x4000;
}

void func_001F3FD8(void) {
    s32 i;

    for (i = 0; i < gFldTreasureList->count; i++) {
        Gimmick *g = &gFldTreasureList->items[i];

        if (g->kind >= 2) {
            g->state = 3;
        } else if (SaveFlagTest(g->flag) != 0) {
            g->state = 0;
            switch (g->kind) {
            case 0:
                if (g->open == 1) {
                    g->state = 3;
                    Shut(ChrModelGetPartByIndex(g->model, 1));
                }
                break;
            case 1:
                if (g->open == 1) {
                    Part *p;

                    g->state = 3;
                    p = ChrModelGetPartByIndex(g->model, 1);
                    p->flags |= 8;
                }
                break;
            }
            g->state |= 8;
        }
    }
}
