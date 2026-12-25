#include "common.h"

extern u8 D_0010080C[];
extern u8 D_0010087C[];
extern s32 func_01673BB0(s32, s32);

void func_01674C18(s32 a0) {
    s32 v4;
    s32 v8;
    v8 = (a0 + 56);
    (*(s32 (**)(void))D_0010087C)();
    v4 = 0;
    while (v4 < 16) {
        if (*(s32 *)v8) {
            func_01673BB0(a0, v8);
        }
        v4 = (v4 + 1);
        v8 = (v8 + 60);
    }
    (*(s32 (**)(void))D_0010080C)();
}
