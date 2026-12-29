#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)


s32 func_012422F0(s32 a0, s32 a1, s32 a2, s32 a3) {
    s32 v10;
    s32 v14;
    s32 v18;
    s32 v1C;
    v18 = 0;
    v1C = a3;
    v10 = a2;
    v14 = (s32)((u8 *)&((struct { u8 b[40]; } *)a2)[a3]);
    while ((u32)v10 < v14) {
        switch (*(s32 *)v10) {
        case 0:
            if (!(!((M(s32, a1, 0x204c)) & 2) || (v18 > 0))) {
                M(f32, v10, 0xc) = 1.0f;
                M(f32, v10, 0x10) = ((((((f32)syRand()) / 32768.0f) * 0.25f) + 0.75f) * 1.5e+02f);
                M(s32, v10, 0x14) = ((s32)((((f32)syRand()) / 32768.0f) * 65536.0f));
                M(s32, v10, 0x18) = ((((u32)((((f32)syRand()) / 32768.0f) * 4.0f)) * 4) | 51);
                M(f32, v10, 0x1c) = (M(f32, a1, 0x14) + (M(f32, a1, 0x20) * M(f32, a1, 0x34)));
                M(f32, v10, 0x20) = (M(f32, a1, 0x18) + (M(f32, a1, 0x24) * M(f32, a1, 0x34)));
                M(f32, v10, 0x24) = (M(f32, a1, 0x1c) + (M(f32, a1, 0x28) * M(f32, a1, 0x34)));
                M(s32, v10, 0x4) = 20;
                (*(s32 *)v10)++;
                v18 = (v18 + 1);
            } else {
                v1C = (v1C - 1);
            }
            break;
        case 1:
            if (M(s32, v10, 0x4) > 0) {
                M(s32, v10, 0x4)--;
            } else {
                M(f32, v10, 0x8) = 1.0f;
                (*(s32 *)v10)++;
            }
            break;
        case 2:
            if (0.0f < M(f32, v10, 0x8)) {
                M(f32, v10, 0x8) = (M(f32, v10, 0x8) - 0.020833334f);
                M(f32, v10, 0xc) = (2.0f - M(f32, v10, 0x8));
                M(f32, v10, 0x20) = (M(f32, v10, 0x10) * njCos(((s32)(((M(f32, v10, 0x8) * 32768.0f) * 0.5f) + 0.5f))));
            } else {
                *(s32 *)v10 = 0;
            }
            break;
        }
        v10 = (v10 + 40);
    }
    return v1C;
}
