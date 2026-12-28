#include "common.h"

void func_002A60D8(s32);
void func_002A9E08(s32, s32);
extern s32 D_003FA734;
extern char D_01149D40[];
void func_002A60D8(s32 c) {
    s32 n;

    n = D_003FA734;
    if (n >= 0x7E) {
        D_003FA734 = 0;
        D_01149D40[0x7F] = 0;
        func_002A9E08(D_01149D40, n);
        n = D_003FA734;
    }
    if (c == '\n') {
        D_003FA734 = 0;
        D_01149D40[n] = c;
        D_01149D40[n + 1] = 0;
        func_002A9E08(D_01149D40, n);
        return;
    }
    D_003FA734 = n + 1;
    D_01149D40[n] = c;
}
