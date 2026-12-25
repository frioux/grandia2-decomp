#include "common.h"

typedef struct {
    u8 pad0[4];
    s32 unk4;
    u8 id;
    u8 pad9[0x14 - 9];
} Movie;

extern Movie D_0010B280[];
extern s32 D_0010CB88;
extern u8 D_0010CB9A;

void func_00108998(void) {
    (*(void (**)(s32))0x100A3C)(0);
    (*(void (**)(s32, s32))0x10032C)(0, 0);
    if (D_0010B280[D_0010CB88].id == D_0010CB9A) {
        (*(void (**)(void))0x10065C)();
    } else {
        (*(void (**)(void))0x10065C)();
    }
    (*(void (**)(void))0x100654)();
}
