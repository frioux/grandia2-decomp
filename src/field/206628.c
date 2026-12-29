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

extern s32 D_002395C4;
extern s32 func_00204360();

s32 func_00206628(s32 arg0, s32 x, s32 y) {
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
    if ((*(s32 (**)(s32, char *, s32, s32, Color *, u32))0x100280)(arg0, STR_00244AF8, x, y, &to,
                                                               0x800000FF) != 0) {
        return -1;
    }
    return D_002395C4 = 2;
}

s32 func_002066E8(void) {
    volatile unsigned int new_var; /* matching quirk */
    ;
    return (long long) (func_00204360() + 0x14);
}
