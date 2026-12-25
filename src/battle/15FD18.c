#include "common.h"
#include "battle.h"

extern s32 func_0015FAC8();
extern void (**D_001661C0)(void);

s32 func_0015FD18(void) {
    s32 r = func_0015FAC8();
    __asm__("");
    return r;
}

void func_0015FD38(void) {
    while (*D_001661C0 != 0) {
        ++D_001661C0;
        (*(D_001661C0 - 1))();
    }
}
