#include "common.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern u8 btlUnitsPtr[];

void func_019D7D68(s32 a0) {
    s32 v4;
    s32 v8;
    s32 vC;
    s32 v10;
    s32 v14;
    v4 = M(s32, a0, 0x118);
    v8 = ((M(s32, a0, 0x118)) + 20);
    vC = 0;
    for (; vC < 4; vC = (vC + 1), v8 = (v8 + 12)) {
        if (*(s32 *)v8 <= 0) continue;
        v10 = (s32)((u8 *)&((struct { u8 b[0x254]; } *)(*(s32 *)btlUnitsPtr))[*(s32 *)v8]);
        if (M(f32, v10, 0x84) < 0.0f) {
            if (M(f32, v8, 0x4) < 1.0f) {
                M(f32, v8, 0x4) = (M(f32, v8, 0x4) + 0.03125f);
                if (1.0f < M(f32, v8, 0x4)) {
                    M(f32, v8, 0x4) = 1.0f;
                }
                M(f32, v10, 0xc) = M(f32, v8, 0x4);
            }
            M(f32, v10, 0x84) = (M(f32, v10, 0x84) + 1.0f);
            if (0.0f < M(f32, v10, 0x84)) {
                M(s32, v10, 0x84) = 0;
            }
        } else {
            if (0.0f < M(f32, v8, 0x4)) {
                M(f32, v8, 0x4) = (M(f32, v8, 0x4) - 0.03125f);
                M(f32, v8, 0x8) = (M(f32, v8, 0x8) + 0.03125f);
            }
            M(f32, v10, 0x38) = (M(f32, v10, 0x38) + 0.5f);
            if (M(f32, v10, 0x38) > (((f32)((u32)(M(s32, M(s32, v10, 0x28), 0x4)))) - 1.0f)) {
                v14 = M(s32, v10, 0x120);
                M(s32, v10, 0x28) = M(s32, v14, 0x28);
                M(s32, v10, 0x2c) = M(s32, v14, 0x3c);
                M(s32, v10, 0x30) = M(s32, v10, 0x34) = M(s32, v14, 0x50);
                M(f32, v10, 0x38) = M(f32, v10, 0x40) = 0.0f;
                M(f32, v10, 0x44) = (((f32)((u32)(M(s32, M(s32, v10, 0x28), 0x4)))) - 1.0f);
                *(s32 *)v8 = 0;
            }
        }
    }
}
