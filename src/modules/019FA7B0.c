#include "common.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern u8 D_0010190C[];
extern u8 D_0010805C[];
extern u8 D_001080EC[];
extern u8 D_001080FC[];
extern u8 D_00108190[];
extern u8 D_001081A0[];
extern u8 D_001081A4[];
extern u8 D_001081AC[];
extern u8 D_001082F8[];
extern u8 D_0010836C[];
extern s32 func_019F3FD8(s32);
extern s32 func_019F4360(s32);
extern s32 func_019F4440(s32);
extern s32 func_019F9EF8(s32);
extern s32 func_019FA5C0(s32);
extern s32 func_019FB100();
extern s32 func_019FB878(s32);
extern s32 func_019FB968(s32);
extern s32 func_019FC0E0(s32);
extern s32 func_019FC1F0(s32);
extern s32 func_019FC2A8(s32);
extern s32 func_019FC430();
extern s32 func_019FC5A8();
extern s32 func_019FC760();

void func_019FA7B0(s32 a0) {
    s32 v4;
    s32 v8;
    s32 vC;
    f32 v10[4];
    v4 = M(s32, a0, 0x118);
    v8 = M(s32, a0, 0x120);
    switch (M(s32, a0, 0x50)) {
    case 0:
        switch (M(s32, a0, 0x54)) {
        case 0:
            if (!(func_019F3FD8(a0))) return;
            (*(s32 (**)(s32, s32, s32, s32))D_0010805C)(0, 64, a0, func_019FC430);
            M(s32, a0, 0x118) = (*(s32 (**)(s32))D_001080FC)(0x39c);
            v4 = M(s32, a0, 0x118);
            M(s32, v4, 0x394) = 0;
            M(s32, v4, 0x5c) = 0;
            (*(s32 (**)(s32, s32, s32, f32))D_001080EC)(0, 1, 32, 0.25f);
            vC = 0;
            while (vC < 4) {
                if (M(s32, (s32)((u8 *)&((struct { u8 b[0x254]; } *)(*(s32 *)D_001082F8))[vC]), 0x48) >= 64) {
                    M(s32, (s32)((u8 *)&((struct { u8 b[0x254]; } *)(*(s32 *)D_001082F8))[vC]), 0x8) = ((M(s32, (s32)((u8 *)&((struct { u8 b[0x254]; } *)(*(s32 *)D_001082F8))[vC]), 0x8)) | 16);
                    ((struct { u8 pad[76]; struct { s32 a; } e[1]; } *)v4)->e[vC].a = 1;
                }
                vC = (vC + 1);
            }
            M(s32, a0, 0x8) = ((M(s32, a0, 0x8)) | 16);
            M(s32, v4, 0x48) = M(s32, a0, 0x58);
            vC = 0;
            while (vC < 32) {
                ((struct { u8 pad[128]; struct { s32 a; u8 p[20]; } e[1]; } *)v4)->e[vC].a = 0;
                vC = (vC + 1);
            }
            M(s32, v4, 0x380) = 0;
            M(s32, v4, 0x398) = 1;
            M(s32, a0, 0x54)++;
        case 1:
            (*(s32 (**)(s32, s32, s32))D_001081AC)(a0, 32, 0x100);
            func_019F9EF8(a0);
            if (!(M(s32, v4, 0x398))) {
                M(s32, a0, 0x50)++;
                M(s32, a0, 0x54) = 0;
            }
            break;
        }
        break;
    case 1:
        switch (M(s32, a0, 0x54)) {
        case 0:
            if (M(s32, a0, 0x58) != *(s32 *)a0) {
                vC = (s32)((u8 *)&((struct { u8 b[0x254]; } *)(*(s32 *)D_001082F8))[M(s32, v4, 0x48)]);
                M(s32, a0, 0xa8) = ((s32)((((double)((*(f32 (**)(f32, f32))D_0010190C)((M(f32, vC, 0x80) - M(f32, a0, 0x80)), (M(f32, vC, 0x88) - M(f32, a0, 0x88))))) * 65536.0) / 6.283184));
            }
            M(s32, a0, 0x28) = *(s32 *)v4;
            M(s32, a0, 0x2c) = 0;
            M(s32, a0, 0x30) = M(s32, a0, 0x34) = M(s32, v4, 0x4);
            M(f32, a0, 0x38) = M(f32, a0, 0x40) = 0.0f;
            M(f32, a0, 0x44) = (((f32)((u32)(M(s32, M(s32, a0, 0x28), 0x4)))) - 1.0f);
            M(f32, a0, 0x40) = M(f32, a0, 0x44);
            M(s32, a0, 0x34) = 0;
            M(s32, v4, 0x394) = 1;
            M(s32, a0, 0x104) = func_019FB100;
            M(s32, a0, 0x54)++;
        case 1:
            if ((*(s32 (**)(s32, s32, s32))D_00108190)(a0, 3, 0)) {
                (*(s32 (**)(s32, s32, s32, s32))D_0010805C)(0, 32, a0, func_019FC5A8);
                M(s32, a0, 0x54)++;
            }
            break;
        case 2:
            if ((*(s32 (**)(s32, s32, s32))D_00108190)(a0, 3, 0)) {
                (*(s32 (**)(s32, s32, s32, s32))D_0010805C)(0, 18, a0, func_019FC760);
                M(s32, a0, 0x54)++;
            }
            break;
        case 3:
            if ((*(s32 (**)(s32, s32, s32))D_00108190)(a0, 3, 0)) {
                func_019FB878(a0);
                M(s32, a0, 0x54)++;
            }
            break;
        case 4:
            if (!(M(s32, v4, 0x5c))) {
                (*(s32 (**)(s32, f32))D_001081A0)(a0, (M(f32, a0, 0x44) + 0.5f));
                M(f32, a0, 0x44) = (((f32)((u32)(M(s32, M(s32, a0, 0x28), 0x4)))) - 1.0f);
                M(f32, a0, 0x40) = M(f32, a0, 0x44);
                M(s32, a0, 0x34) = 0;
                M(s32, a0, 0x54)++;
            }
            break;
        case 5:
            if ((*(s32 (**)(s32, s32, s32))D_00108190)(a0, 3, 0)) {
                func_019FC1F0(a0);
                M(s32, a0, 0x54)++;
            }
            break;
        case 6:
            if (M(f32, a0, 0x38) == M(f32, a0, 0x40)) {
                M(s32, a0, 0x104) = 0;
                (*(s32 (**)(s32, s32, s32, s32))D_0010805C)(1, 64, a0, 0);
                M(s32, a0, 0x28) = M(s32, v8, 0x28);
                M(s32, a0, 0x2c) = M(s32, v8, 0x3c);
                M(s32, a0, 0x30) = M(s32, a0, 0x34) = M(s32, v8, 0x50);
                M(f32, a0, 0x38) = M(f32, a0, 0x40) = 0.0f;
                M(f32, a0, 0x44) = (((f32)((u32)(M(s32, M(s32, a0, 0x28), 0x4)))) - 1.0f);
                M(s32, a0, 0x50)++;
                M(s32, a0, 0x54) = 0;
                M(s32, a0, 0x4c) = 0;
            }
            break;
        }
        break;
    case 2:
        if (M(s32, a0, 0x4c) >= 4) {
            if (*(s32 *)(*(s32 *)D_0010836C) < 101) {
                (*(s32 (**)(s32, s32))D_001081A4)(((u8 *)v10), 1);
                M(f32, a0, 0x8c) = v10[0];
                M(f32, a0, 0x94) = v10[1];
            }
            M(s32, a0, 0xc0) = 1;
            M(f32, a0, 0xc8) = (((f32)(((struct { u8 pad[0x104]; struct { s16 a; u8 p[58]; } e[1]; } *)v8)->e[M(s32, a0, 0x74)].a)) * 0.0001f);
            func_019F4440(a0);
            func_019F4360(a0);
            func_019FA5C0(a0);
        }
        return;
    }
    func_019FB968(a0);
    func_019FC0E0(a0);
    func_019FC2A8(a0);
}
