#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)


void func_01492EA8(s32 a0) {
    s32 v4;
    s32 v8;
    v4 = (a0 + 0x291c);
    v8 = 0;
    while (v8 < 192) {
        if (*(s32 *)v4 >= 0) {
            if (*(s32 *)v4 < 16) {
                M(f32, v4, 0x8) = ((njSin(((*(s32 *)v4) * 0x400)) * M(f32, v4, 0x18)) + 75.0f);
                M(f32, v4, 0x10) = (M(f32, v4, 0x10) * 0.9f);
                M(f32, v4, 0x14) = (M(f32, v4, 0x14) * 0.9f);
            } else {
                if (*(s32 *)v4 == 16) {
                    M(s32, v4, 0x18) = 0;
                }
                M(f32, v4, 0x18) = (M(f32, v4, 0x18) + ((M(f32, v4, 0x8) * 0.2f) * 0.0025f));
                M(f32, v4, 0x14) = (M(f32, v4, 0x14) + 0.4f);
                M(f32, v4, 0x8) = (M(f32, v4, 0x8) + M(f32, v4, 0x18));
            }
            M(f32, v4, 0x4) = (M(f32, v4, 0x4) + M(f32, v4, 0x10));
            M(f32, v4, 0xc) = (M(f32, v4, 0xc) + M(f32, v4, 0x14));
            (*(s32 *)v4)++;
            if (*(s32 *)v4 >= 65) {
                *(s32 *)v4 = -1;
            }
        }
        v8 = (v8 + 1);
        v4 = (v4 + 28);
    }
}
