#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)


void func_011B52B8(s32 a0) {
    s32 v4;
    s32 v8;
    v4 = ((M(s32, a0, 0x118)) + 0x80c);
    v8 = 0;
    while (v8 < 24) {
        if (*(s32 *)v4 >= 0) {
            if (*(s32 *)v4 < 16) {
                M(f32, v4, 0x8) = ((njSin(((*(s32 *)v4) * 0x400)) * M(f32, v4, 0x18)) + 75.0f);
                M(f32, v4, 0x10) = (M(f32, v4, 0x10) * 0.95f);
                M(f32, v4, 0x14) = (M(f32, v4, 0x14) * 0.95f);
            } else {
                if (*(s32 *)v4 == 16) {
                    M(s32, v4, 0x18) = 0;
                }
                M(f32, v4, 0x18) = (M(f32, v4, 0x18) + ((M(f32, v4, 0x8) * 0.2f) * 0.0033333334f));
                M(f32, v4, 0x14) = (M(f32, v4, 0x14) + 0.2f);
                M(f32, v4, 0x8) = (M(f32, v4, 0x8) + M(f32, v4, 0x18));
            }
            M(f32, v4, 0x4) = (M(f32, v4, 0x4) + M(f32, v4, 0x10));
            M(f32, v4, 0xc) = (M(f32, v4, 0xc) + M(f32, v4, 0x14));
            (*(s32 *)v4)++;
            if (*(s32 *)v4 >= 49) {
                *(s32 *)v4 = -1;
            }
        }
        v8 = (v8 + 1);
        v4 = (v4 + 28);
    }
}
