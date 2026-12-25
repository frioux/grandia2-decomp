#include "common.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

void func_01024D90(s32 a0) {
    s32 v4;
    s32 v8;
    v4 = ((M(s32, a0, 0x118)) + 152);
    v8 = 0;
    while (v8 < 64) {
        if (M(f32, v4, 0x4) <= 0.0f) {
        } else if (!((*(s32 *)v4) & 0x100)) {
            *(s32 *)v4 = ((*(s32 *)v4) | 0x300);
            M(f32, v4, 0x8) = 1.5f;
            M(f32, v4, 0x4) = 0.7f;
        }
        v8 = (v8 + 1);
        v4 = (v4 + 36);
    }
}
