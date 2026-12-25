#include "common.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern s32 func_017F2078(s32);

void func_017F4118(s32 a0) {
    s32 v4;
    v4 = 0;
    while (v4 < 8) {
        if (M(s32, a0, 0x4)) {
            func_017F2078(a0);
        }
        v4 = (v4 + 1);
        a0 = (a0 + 0x27c);
    }
}
