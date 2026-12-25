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
extern E *func_00292BC8(s32, s32, s32, s32, s32, s32, s32, s32);

E *func_00292CB0(s32 a, s32 b, s32 c, s32 d, s32 e, s32 f, s32 g, s32 h, s32 i) {
    E *t = func_00292BC8(a, b, c, d, e, f, g, i);

    t->unk24 = h;
    t->type = 0;
    return t;
}
