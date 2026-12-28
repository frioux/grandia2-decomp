#include "common.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern u8 D_0010805C[];
extern u8 D_001080A4[];
extern u8 D_001080FC[];
extern u8 D_00108140[];
extern u8 D_00108160[];
extern u8 D_00108190[];
extern u8 D_001081A4[];
extern u8 D_00108224[];
extern u8 D_001082F8[];
extern u8 D_00108338[];
extern u8 D_0010833C[];
extern u8 D_0010836C[];
extern s32 func_012F0138(s32);
extern s32 func_012F01F0(s32);
extern s32 func_012F0E08(s32, s32);
extern s32 func_012F14D8();
extern s32 func_012F1938();

void func_012F05D8(s32 a0) {
    s32 v4;
    s32 v8;
    s32 vC;
    s32 v10;
    s32 v14;
    s32 v18;
    s32 v1C;
    f32 v20[4];
    v4 = M(s32, a0, 0x120);
    v8 = M(s32, a0, 0x118);
    vC = (s32)((u8 *)&((struct { u8 b[0x254]; } *)(*(s32 *)D_001082F8))[M(s32, a0, 0x58)]);
    switch (M(s32, a0, 0x50)) {
    case 0:
        switch (M(s32, a0, 0x54)) {
        case 0:
            if (!((*(s32 (**)(s32))D_00108160)(a0))) {
                return;
            } else {
                M(s32, a0, 0x118) = (*(s32 (**)(s32))D_001080FC)(0x1740);
                v8 = M(s32, a0, 0x118);
                M(s32, v8, 0x134) = 1;
                M(f32, v8, 0x138) = ((f32)(((struct { u8 pad[0x100]; struct { s16 a; u8 p[58]; } e[1]; } *)v4)->e[M(s32, a0, 0x74)].a));
                M(s32, v8, 0x13c) = *(s32 *)(*(s32 *)D_00108338);
                v10 = (v8 + 0x140);
                v14 = (v8 + 0x1740);
                while (((u32)v10 < v14)) {
                    M(s32, v10, 0x20) = 0;
                    v10 = (v10 + 44);
                }
                v18 = *(s32 *)D_001082F8;
                v1C = *(s32 *)(*(s32 *)D_00108338);
                while (v1C) {
                    if (v1C & 1) {
                        M(f32, v18, 0x108) = -1.0f;
                    }
                    v1C = ((u32)v1C >> 1);
                    v18 = (v18 + 0x254);
                }
                (*(s32 (**)(s32, s32, s32, s32))D_0010805C)(0, 128, a0, func_012F1938);
                M(s32, a0, 0x54)++;
            }
            break;
        case 1:
            func_012F01F0(a0);
            if (!(M(s32, v8, 0x134))) {
                M(s32, a0, 0x50)++;
                M(s32, a0, 0x54) = 0;
            }
            break;
        }
        break;
    case 1:
        switch (M(s32, a0, 0x54)) {
        case 0:
            M(s32, a0, 0x28) = M(s32, v4, 0x2c);
            M(s32, a0, 0x2c) = M(s32, v4, 0x40);
            M(s32, a0, 0x30) = M(s32, a0, 0x34) = M(s32, v4, 0x54);
            M(f32, a0, 0x38) = M(f32, a0, 0x40) = 0.0f;
            M(f32, a0, 0x44) = (((f32)((u32)(M(s32, M(s32, a0, 0x28), 0x4)))) - 1.0f);
            M(s32, a0, 0x54)++;
        case 1:
            if ((*(s32 (**)(s32, s32, f32, f32, s32))D_001080A4)(a0, (vC + 128), ((((f32)(M(s32, a0, 0x15c))) * 9.6f) * (*(s32 *)(*(s32 *)D_0010833C) == 12 ? M(f32, a0, 0x24c) : 0.01f)), 3.5e+02f, 0)) {
                M(s32, a0, 0x50)++;
                M(s32, a0, 0x54) = 0;
            }
            break;
        }
        break;
    case 2:
        switch (M(s32, a0, 0x54)) {
        case 0:
            M(s32, a0, 0x28) = *(s32 *)v8;
            M(s32, a0, 0x2c) = M(s32, v8, 0x4);
            M(s32, a0, 0x30) = M(s32, a0, 0x34) = M(s32, v8, 0x8);
            M(f32, a0, 0x38) = M(f32, a0, 0x40) = 0.0f;
            M(f32, a0, 0x44) = (((f32)((u32)(M(s32, M(s32, a0, 0x28), 0x4)))) - 1.0f);
            M(f32, a0, 0x40) = M(f32, a0, 0x44);
            M(s32, a0, 0x34) = 0;
            M(s32, a0, 0x104) = func_012F14D8;
            M(s32, a0, 0x54)++;
        case 1:
        case 2:
            if ((*(s32 (**)(s32, s32, s32))D_00108190)(a0, 3, 0)) {
                if (M(s32, a0, 0x54) == 1) {
                    (*(s32 (**)(s32, s32))D_00108140)(0x57a, 0);
                }
                M(s32, v8, 0x134)++;
                M(s32, a0, 0x54)++;
            }
            func_012F0E08(a0, v8);
            break;
        case 3:
            func_012F0E08(a0, v8);
            break;
        case 4:
            if (M(f32, a0, 0x38) == M(f32, a0, 0x40)) {
                M(s32, a0, 0x28) = M(s32, v4, 0x28);
                M(s32, a0, 0x2c) = M(s32, v4, 0x3c);
                M(s32, a0, 0x30) = M(s32, a0, 0x34) = M(s32, v4, 0x50);
                M(f32, a0, 0x38) = M(f32, a0, 0x40) = 0.0f;
                M(f32, a0, 0x44) = (((f32)((u32)(M(s32, M(s32, a0, 0x28), 0x4)))) - 1.0f);
                M(s32, a0, 0x54)++;
                M(s32, a0, 0x4c) = 0;
            }
            break;
        case 5:
            if (M(s32, a0, 0x4c) == 32) {
                M(s32, a0, 0x104) = 0;
                (*(s32 (**)(s32, s32, s32, s32))D_0010805C)(1, 64, 0, 0);
                M(s32, a0, 0x4c) = 0;
                M(s32, a0, 0x50)++;
                M(s32, a0, 0x54) = 0;
            }
            break;
        }
        break;
    case 3:
        if (M(s32, a0, 0x4c) >= 4) {
            if (*(s32 *)(*(s32 *)D_0010836C) < 101) {
                (*(s32 (**)(s32, s32))D_001081A4)(((u8 *)v20), 1);
                M(f32, a0, 0x8c) = v20[0];
                M(f32, a0, 0x94) = v20[1];
            }
            (*(s32 (**)(s32))D_00108224)(a0);
            func_012F0138(a0);
        }
        break;
    }
}
