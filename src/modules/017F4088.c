#include "common.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

s32 func_017F4088(s32 a0) {
    s32 v4;
    s32 v8;
    v4 = 0;
    v8 = 0;
    while (v8 < 8) {
        if (M(s32, a0, 0x4)) {
            v4 = (v4 + 1);
        }
        v8 = (v8 + 1);
        a0 = (a0 + 0x27c);
    }
    return v4;
}
