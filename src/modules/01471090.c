#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern u8 D_00108364[];

void func_01471090(s32 a0) {
    f32 v4;
    switch (*(s32 *)a0) {
    case 0:
        break;
    case 1:
        M(s32, a0, 0x4) = 0;
        (*(s32 *)a0)++;
        break;
    case 2:
        if (M(s32, a0, 0x4) == 0x154) {
            M(s32, a0, 0x4) = 0;
            (*(s32 *)a0)++;
        } else {
            M(s32, a0, 0x4)++;
        }
        break;
    case 3:
        if (M(s32, a0, 0x4) < 221) {
            v4 = njSin(((((M(s32, a0, 0x4)) * 0x4000) / 220) + 0x4000));
            M(f32, a0, 0x8) = (v4 * 3e+03f);
            v4 = (1.0f - v4);
            func_0012BD10(v4, v4, v4);
            M(s32, a0, 0x4)++;
        } else {
            (*(s32 *)a0)++;
        }
        break;
    }
    M(f32, *(s32 *)D_00108364, 0x14) = M(f32, a0, 0x8);
    M(f32, *(s32 *)D_00108364, 0x1c) = M(f32, a0, 0xc);
}
