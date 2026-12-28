#include "common.h"

s32 printf(const char *, ...);
s32 func_0027CB00(volatile u32 *, s32, s32);
extern u8 D_003FE9F8[];
s32 func_0027CB00(volatile u32 *arg0, s32 arg1, s32 arg2) {
    s32 v;
    s32 w;

    if (arg1 == 1) {
        return (*arg0 >> 8) & 1;
    }
    if (arg2 == 0) {
        arg2 = 0x1000000;
    }
    while (*arg0 & 0x100) {
        if (--arg2 < 0) {
            printf(D_003FE9F8);
            v = *arg0;
            if (((u32)v >> 8) & 1) {
                do {
                    w = v & ~0x100;
                    v = w;
                } while (((u32)v >> 8) & 1);
                *arg0 = w;
            }
        }
    }
    return 0;
}
