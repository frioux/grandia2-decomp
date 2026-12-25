#include "common.h"

typedef struct {
    s32 type;
    s32 unk4[3];
    s32 x, y;
    s32 unk18[6];
    struct S *bar;
} E;
struct S {
    s32 unk0[6];
    s32 max;
    s32 step;
    s32 x, y;
};
extern E *func_00292BC8(s32, s32, s32, s32, s32, s32, s32, s32);
extern void func_00294100(s32, s32, s32, s32, s32, struct S *, s32);

E *func_00292CE8(s32 a, s32 b, s32 c, s32 d, s32 e, struct S *s) {
    E *t = func_00292BC8(a, b, c, d, e, s->unk0[0], 0, 0);

    s->step = c;
    s->max = b - 1;
    s->x = t->x + 2;
    s->y = t->y;
    func_00294100(a, b - 1, c, t->x + 2, t->y, s, 1);
    t->bar = s;
    t->type = 1;
    return t;
}
