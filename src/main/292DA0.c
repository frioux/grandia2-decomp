#include "common.h"

typedef struct {
    s32 type;
    s32 unk4[3];
    s32 unk10;
    s32 unk14;
    s32 unk18[2];
    s32 flags;
    s32 unk24;
    s32 unk28[3];
    s32 unk34;
    s32 unk38;
    s32 unk3C;
} E;
extern E *func_00292BC8(); /* seven or eight arguments */
extern void func_00292A78(s32 *, s32 *, E *);

E *func_00292DA0(s32 a, s32 b, s32 c, s32 d, s32 e, s32 on, s32 g) {
    E *t = func_00292BC8(a, b, c, d, e, g, 0);

    if (on != 0) {
        t->flags |= 6;
    }
    t->type = 2;
    t->unk24 = 1;
    func_00292A78(&t->unk10, &t->unk14, t);
    return t;
}

E *func_00292E10(s32 a, s32 b, s32 c, s32 d, s32 e, s32 f, char *g, s32 h, s32 i) {
    E *t;

    *g = 0;
    t = func_00292BC8(a, b, c, d, e, (s32)g, 0, i);
    t->type = 3;
    t->unk24 = f;
    t->unk38 = h;
    t->unk34 = 0;
    t->unk3C = 0;
    return t;
}
