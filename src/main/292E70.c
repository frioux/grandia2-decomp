#include "common.h"

typedef struct {
    s32 type;
    s32 unk4[7];
    s32 unk20;
    s32 unk24;
    s32 unk28[3];
    s32 unk34;
    s32 unk38;
    s32 unk3C;
} E;
extern E *dbgWidgetCreate(s32, s32, s32, s32, s32, s32, s32, s32);

void dbgLabelCreate(s32 a, s32 b, s32 c, s32 d) {
    dbgWidgetCreate(a, b, c, 0, 0, d, 0, 0)->type = 4;
}

E *dbgSliderCreate(s32 a, s32 b, s32 c, s32 d, s32 e, s32 f, s32 g, s32 h, s32 i) {
    E *t;
    s32 x, y;

    if (e != 0) {
        x = 1;
        y = d;
    } else {
        x = d;
        y = 1;
    }
    t = dbgWidgetCreate(a, b, c, x, y, 0, 0, i);
    t->type = 5;
    {
        s32 flags = t->unk20;

        t->unk20 = flags | 0x20;
        if (e != 0) {
            t->unk20 = flags | 0x30;
        }
    }
    t->unk34 = f;
    t->unk38 = g;
    t->unk3C = h;
    return t;
}
