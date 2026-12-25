#include "common.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern u8 D_0010806C[];
extern s32 func_011B32E0(s32);

void func_011B2B70(s32 a0) {
    s32 v4;
    s32 v8;
    s32 vC;
    v4 = ((M(s32, a0, 0x118)) + 28);
    if (*(s32 *)v4 > 0) {
        switch (*(s32 *)v4) {
        case 1:
            M(f32, v4, 0xc) = (M(f32, v4, 0xc) + M(f32, v4, 0x18));
            M(f32, v4, 0x10) = (M(f32, v4, 0x10) + M(f32, v4, 0x1c));
            M(f32, v4, 0x14) = (M(f32, v4, 0x14) + M(f32, v4, 0x20));
            M(f32, v4, 0x1c) = (M(f32, v4, 0x1c) - 0.5f);
            M(f32, v4, 0x28) = (M(f32, v4, 0x28) - M(f32, v4, 0x8));
            if (M(f32, v4, 0x28) <= 0.0f) {
                (*(s32 (**)(s32, s32))D_0010806C)(a0, 0);
                M(f32, v4, 0x4) = 0.9375f;
                M(s32, v4, 0x28) = 0;
                (*(s32 *)v4)++;
            }
            break;
        case 2:
            M(f32, v4, 0x28) = (M(f32, v4, 0x28) + 1.0f);
            if (16.0f < M(f32, v4, 0x28)) {
                (*(s32 *)v4)++;
            }
            break;
        case 3:
            M(f32, v4, 0x28) = (M(f32, v4, 0x28) + 1.0f);
            if (48.0f < M(f32, v4, 0x28)) {
                (*(s32 *)v4)++;
            }
            break;
        case 4:
            M(f32, v4, 0x4) = (M(f32, v4, 0x4) - 0.03125f);
            if (M(f32, v4, 0x4) <= 0.0f) {
                *(s32 *)v4 = 0;
            }
            break;
        }
        if (*(s32 *)v4 < 3) {
            func_011B32E0(a0);
        }
    }
    vC = (v4 + 44);
    v8 = 0;
    for (; v8 < 16; v8 = (v8 + 1), vC = (vC + 36)) {
        if (*(s32 *)vC <= 0) continue;
        M(f32, vC, 0xc) = (M(f32, vC, 0xc) + M(f32, vC, 0x18));
        M(f32, vC, 0x14) = (M(f32, vC, 0x14) + M(f32, vC, 0x20));
        if (*(s32 *)vC == 1) {
            M(f32, vC, 0x10) = (M(f32, vC, 0x10) + M(f32, vC, 0x1c));
            M(f32, vC, 0x1c) = (M(f32, vC, 0x1c) - 0.7f);
            M(f32, vC, 0x4) = (M(f32, vC, 0x4) - 0.125f);
            if (M(f32, vC, 0x4) <= 0.0f) {
                *(s32 *)vC = 0;
            }
        } else {
            if (48.0f < M(f32, vC, 0x10)) {
                M(f32, vC, 0x18) = (M(f32, vC, 0x18) * 0.91f);
                M(f32, vC, 0x20) = (M(f32, vC, 0x20) * 0.91f);
                M(f32, vC, 0x10) = (M(f32, vC, 0x10) + M(f32, vC, 0x1c));
            } else {
                M(f32, vC, 0x18) = (M(f32, vC, 0x18) * 0.98f);
                M(f32, vC, 0x20) = (M(f32, vC, 0x20) * 0.98f);
                M(f32, vC, 0x8) = (M(f32, vC, 0x8) - 0.0125f);
                M(f32, vC, 0x10) = (M(f32, vC, 0x10) - 0.5f);
            }
            if (-4.0f < M(f32, vC, 0x1c)) {
                M(f32, vC, 0x1c) = (M(f32, vC, 0x1c) - 0.5f);
            }
        }
        if (!(*(s32 *)v4)) {
            *(s32 *)vC = 0;
        }
    }
}
