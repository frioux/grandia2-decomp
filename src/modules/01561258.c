#include "common.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern s32 func_01562950(s32);

void func_01561258(s32 a0) {
    s32 v4;
    s32 v8;
    v8 = (a0 + 8);
    v4 = 0;
    for (; v4 < 12; v4 = (v4 + 1), v8 = (v8 + 68)) {
        if (*(s32 *)v8 <= 0) continue;
        switch (*(s32 *)v8) {
        case 1:
            M(s32, v8, 0x4)--;
            if (M(s32, v8, 0x4) <= 0) {
                (*(s32 *)v8)++;
            }
            break;
        case 2:
        case 3:
            M(f32, v8, 0x28) = (M(f32, v8, 0x28) + 0.03125f);
            if (1.0f <= M(f32, v8, 0x28)) {
                M(f32, v8, 0x28) = 1.0f;
            }
            if (*(s32 *)v8 == 2) {
                if (0.5f <= M(f32, v8, 0x28)) {
                    (*(s32 *)v8)++;
                }
            } else {
                M(f32, v8, 0x8) = (M(f32, v8, 0x8) + 0.015625f);
            }
            if (1.0f <= M(f32, v8, 0x8)) {
                M(f32, v8, 0x8) = 1.0f;
                (*(s32 *)v8)++;
            }
            M(f32, v8, 0x30) = (1.0f - ((1.0f - M(f32, v8, 0x28)) * (1.0f - M(f32, v8, 0x28))));
            M(f32, v8, 0x34) = M(f32, v8, 0x28);
            M(f32, v8, 0x38) = M(f32, v8, 0x30);
            M(f32, v8, 0x3c) = M(f32, v8, 0x30);
            M(s32, v8, 0x18) = ((M(s32, v8, 0x18)) - 0x100);
            break;
        case 4:
            M(f32, v8, 0xc) = (M(f32, v8, 0xc) - 0.010416667f);
            if (M(f32, v8, 0xc) <= 0.0f) {
                M(s32, v8, 0xc) = 0;
                (*(s32 *)v8)++;
            }
            M(s32, v8, 0x18) = ((s32)(((f32)(M(s32, v8, 0x18))) - (M(f32, v8, 0xc) * 256.0f)));
        case 5:
            break;
        case 6:
            if (M(s32, v8, 0x40)) {
                func_01562950(M(s32, v8, 0x40));
            }
            M(f32, v8, 0x8) = (M(f32, v8, 0x8) - 0.0125f);
            if (M(f32, v8, 0x8) <= 0.0f) {
                M(s32, v8, 0x8) = 0;
                *(s32 *)v8 = 0;
            }
            M(f32, v8, 0x28) = M(f32, v8, 0x8);
            M(f32, v8, 0x30) = (M(f32, v8, 0x30) - 0.0125f);
            M(f32, v8, 0x34) = (M(f32, v8, 0x34) - 0.0125f);
            M(f32, v8, 0x38) = (M(f32, v8, 0x38) - 0.0125f);
            M(f32, v8, 0x3c) = (M(f32, v8, 0x3c) - 0.0125f);
            break;
        }
        M(f32, v8, 0x2c) = (M(f32, v8, 0x2c) + 0.04f);
        if (1.0f < M(f32, v8, 0x2c)) {
            M(f32, v8, 0x2c) = (M(f32, v8, 0x2c) - 1.0f);
        }
    }
}
