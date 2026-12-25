#include "common.h"

typedef struct {
    u16 w;
    u8 b2;
    u8 b3;
    u8 b4;
    u8 b5;
    u8 b6;
    u8 b7;
} Color;

extern s32 D_00187B38;
extern char D_0018CDA8[];

s32 func_0017B0E0(s32 arg0, s32 x, s32 y) {
    Color to;
    Color from;

    (*(void (**)(Color *))0x1017D4)(&from);
    to.w = from.w;
    to.b2 = from.b2;
    to.b3 = from.b3;
    to.b4 = from.b4;
    to.b5 = from.b5;
    to.b6 = from.b6;
    to.b7 = from.b7;
    if ((*(s32 (**)(s32, char *, s32, s32, Color *, u32))0x100280)(arg0, D_0018CDA8, x, y, &to,
                                                               0x800000FF) != 0) {
        return -1;
    }
    return D_00187B38 = 2;
}
