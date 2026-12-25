#include "common.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

void func_017F1490(s32 a0) {
    s32 v4;
    v4 = 0;
    while (v4 < 8) {
        M(s32, a0, 0x4) = 0;
        v4 = (v4 + 1);
        a0 = (a0 + 0x27c);
    }
}
