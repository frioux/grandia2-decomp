#include "common.h"

extern s32 mcScreenState;
extern s32 sceMcSync(s32, s32 *, void *);
extern s32 func_002541C0(s32);
extern s32 func_00254550(s32, s32, s32, s32);

void func_002544E0(void) {
}

s32 func_002544E8(s32 a) {
    s32 s[2];

    if (mcScreenState != 0) {
        func_002541C0(a);
        return -1;
    }
    s[0] = 0;
    {
        s32 r = sceMcSync(1, s, (void *)((u32)s | 4));
        s32 y = s[1];

        return func_00254550(a, r, s[0], y);
    }
}
