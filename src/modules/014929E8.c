#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)


void func_014929E8(s32 a0) {
    s32 v4;
    s32 v8;
    v4 = (a0 + 0x61c);
    v8 = 0;
    while (v8 < 0x140) {
        if (*(s32 *)v4 >= 0) {
            M(f32, v4, 0x14) = (M(f32, v4, 0x14) - M(f32, v4, 0x18));
            M(f32, v4, 0x4) = (M(f32, v4, 0x4) + (njSin(M(s32, v4, 0x10)) * M(f32, v4, 0x14)));
            M(f32, v4, 0xc) = (M(f32, v4, 0xc) + (njCos(M(s32, v4, 0x10)) * M(f32, v4, 0x14)));
            if (*(s32 *)v4 >= 13) {
                M(f32, v4, 0x8) = (M(f32, v4, 0x8) + ((f32)((*(s32 *)v4) - 12)));
            }
            (*(s32 *)v4)++;
            if (*(s32 *)v4 >= 32) {
                *(s32 *)v4 = -1;
            }
        }
        v8 = (v8 + 1);
        v4 = (v4 + 28);
    }
}
