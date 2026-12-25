#include "common.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern u8 D_00100A4C[];
extern u8 D_0010190C[];
extern u8 D_00101970[];
extern u8 D_0010805C[];
extern u8 D_0010806C[];
extern u8 D_001080A4[];
extern u8 D_001080A8[];
extern u8 D_001080FC[];
extern u8 D_00108190[];
extern u8 D_001081A4[];
extern u8 D_001081AC[];
extern u8 D_001082F8[];
extern u8 D_0010833C[];
extern u8 D_0010836C[];
extern s32 func_018C2AC0(s32);
extern s32 func_018C2E48(s32);
extern s32 func_018C2F28(s32);
extern s32 func_018C7290(s32);
extern s32 func_018C7530(s32);
extern s32 func_018C8338();
extern s32 func_018C8558(s32, s32);
extern s32 func_018C89F0(s32);
extern s32 func_018C8DF8();
extern s32 func_018C8FE0();
extern s32 func_018C9130();

void func_018C75D0(s32 a0) {
    s32 v4;
    s32 v8;
    s32 vC;
    s32 v10;
    s32 pad14;
    s32 pad18;
    s32 pad1C;
    f32 v20[4];
    v4 = M(s32, a0, 0x118);
    v8 = M(s32, a0, 0x120);
    vC = (s32)((u8 *)&((struct { u8 b[0x254]; } *)(*(s32 *)D_001082F8))[M(s32, a0, 0x58)]);
    switch (M(s32, a0, 0x50)) {
    case 0:
        switch (M(s32, a0, 0x54)) {
        case 0:
            if (!(func_018C2AC0(a0))) return;
            (*(s32 (**)(s32, s32, s32, s32))D_0010805C)(0, 64, a0, func_018C8DF8);
            M(s32, a0, 0x118) = (*(s32 (**)(s32))D_001080FC)(0x1798);
            v4 = M(s32, a0, 0x118);
            v10 = 0;
            while (v10 < 128) {
                ((struct { u8 pad[0x194]; struct { s32 a; u8 p[40]; } e[1]; } *)v4)->e[v10].a = 0;
                v10 = (v10 + 1);
            }
            M(s32, v4, 0x190) = -16;
            M(s32, v4, 0x1794) = 1;
            M(s32, a0, 0x54)++;
        case 1:
            (*(s32 (**)(s32, s32, s32))D_001081AC)(a0, 32, 0x100);
            func_018C7290(a0);
            if (!(M(s32, v4, 0x1794))) {
                M(s32, a0, 0x50)++;
                M(s32, a0, 0x54) = 0;
            }
            break;
        }
        break;
    case 1:
        switch (M(s32, a0, 0x54)) {
        case 0:
            M(s32, a0, 0x28) = M(s32, v8, 0x2c);
            M(s32, a0, 0x2c) = M(s32, v8, 0x40);
            M(s32, a0, 0x30) = M(s32, a0, 0x34) = M(s32, v8, 0x54);
            M(f32, a0, 0x38) = M(f32, a0, 0x40) = 0.0f;
            M(f32, a0, 0x44) = (((f32)((u32)(M(s32, M(s32, a0, 0x28), 0x4)))) - 1.0f);
            M(s32, a0, 0x104) = func_018C8338;
            if (((*(f32 (**)(f32))D_00100A4C)((((M(f32, a0, 0x80) - M(f32, vC, 0x80)) * (M(f32, a0, 0x80) - M(f32, vC, 0x80))) + ((M(f32, a0, 0x88) - M(f32, vC, 0x88)) * (M(f32, a0, 0x88) - M(f32, vC, 0x88))))) < 6.5e+02f)) {
                M(s32, a0, 0x54) = 10;
                return;
            } else {
                M(s32, a0, 0x54) = 1;
            }
        case 1:
            if ((*(s32 (**)(s32, s32, f32, f32, s32))D_001080A4)(a0, (vC + 128), ((((f32)(M(s32, a0, 0x15c))) * 9.6f) * (*(s32 *)(*(s32 *)D_0010833C) == 12 ? M(f32, a0, 0x24c) : 0.01f)), 6.5e+02f, 0)) {
                M(s32, a0, 0x50)++;
                M(s32, a0, 0x54) = 0;
            }
            break;
        case 10:
            (*(s32 (**)(s32, s32, s32))D_001081AC)(a0, 32, 0x100);
            (*(s32 (**)(s32, s32, f32, s32))D_001080A8)(a0, ((s32)((((double)((*(f32 (**)(f32, f32))D_0010190C)((M(f32, a0, 0x80) - M(f32, vC, 0x80)), (M(f32, a0, 0x88) - M(f32, vC, 0x88))))) * 65536.0) / 6.283184)), ((((f32)(M(s32, a0, 0x15c))) * 9.6f) * (*(s32 *)(*(s32 *)D_0010833C) == 12 ? M(f32, a0, 0x24c) : 0.01f)), 0);
            if (6.5e+02f <= (*(f32 (**)(f32))D_00100A4C)((((M(f32, a0, 0x80) - M(f32, vC, 0x80)) * (M(f32, a0, 0x80) - M(f32, vC, 0x80))) + ((M(f32, a0, 0x88) - M(f32, vC, 0x88)) * (M(f32, a0, 0x88) - M(f32, vC, 0x88)))))) {
                M(s32, a0, 0x50)++;
                M(s32, a0, 0x54) = 0;
            }
            break;
        }
        break;
    case 2:
        switch (M(s32, a0, 0x54)) {
        case 0:
            if (M(s32, a0, 0x58) != *(s32 *)a0) {
                M(s32, a0, 0xa8) = ((s32)((((double)((*(f32 (**)(f32, f32))D_0010190C)((M(f32, vC, 0x80) - M(f32, a0, 0x80)), (M(f32, vC, 0x88) - M(f32, a0, 0x88))))) * 65536.0) / 6.283184));
            }
            M(s32, a0, 0x28) = M(s32, v8, 0x28);
            M(s32, a0, 0x2c) = M(s32, v8, 0x3c);
            M(s32, a0, 0x30) = M(s32, a0, 0x34) = M(s32, v8, 0x50);
            M(f32, a0, 0x38) = M(f32, a0, 0x40) = 0.0f;
            M(f32, a0, 0x44) = (((f32)((u32)(M(s32, M(s32, a0, 0x28), 0x4)))) - 1.0f);
            M(s32, a0, 0x4c) = 0;
            M(s32, a0, 0x54)++;
        case 1:
            if (M(s32, a0, 0x4c) < 12) {
                if (M(s32, a0, 0x4c) >= 4) {
                    func_018C8558(a0, 1);
                }
            } else if (M(s32, a0, 0x4c) == 14) {
                func_018C8558(a0, 1);
            } else if (M(s32, a0, 0x4c) >= 96) {
                M(s32, a0, 0x54)++;
            }
            break;
        case 2:
            M(s32, a0, 0x28) = *(s32 *)v4;
            M(s32, a0, 0x2c) = 0;
            M(s32, a0, 0x30) = M(s32, a0, 0x34) = M(s32, v4, 0x4);
            M(f32, a0, 0x38) = M(f32, a0, 0x40) = 0.0f;
            M(f32, a0, 0x44) = (((f32)((u32)(M(s32, M(s32, a0, 0x28), 0x4)))) - 1.0f);
            M(f32, a0, 0x40) = M(f32, a0, 0x44);
            M(s32, a0, 0x34) = 0;
            (*(s32 (**)(s32, s32, s32, s32))D_0010805C)(0, 32, a0, func_018C8FE0);
            M(s32, a0, 0x4c) = 0;
            M(s32, a0, 0x54)++;
        case 3:
            if (M(s32, a0, 0x4c) == 40) {
                (*(s32 (**)(s32, s32, s32, s32))D_0010805C)(0, 64, a0, func_018C9130);
            }
        case 4:
            if ((*(s32 (**)(s32, s32, s32))D_00108190)(a0, 1, 0)) {
                M(s32, a0, 0x54)++;
                M(s32, a0, 0x4c) = 0;
            }
            if (M(s32, a0, 0x54) == 4) {
                v10 = 0;
                while (v10 < 4) {
                    if (((((f32)((*(s32 (**)(void))D_00101970)())) / 32768.0f) < 0.9f)) {
                        func_018C8558(a0, 0);
                    } else {
                        func_018C8558(a0, 1);
                    }
                    v10 = (v10 + 1);
                }
                if (M(s32, a0, 0x4c) >= 31) {
                    (*(s32 (**)(s32, s32))D_0010806C)(a0, 0);
                    M(s32, a0, 0x54)++;
                }
            }
            break;
        case 5:
            if (M(f32, a0, 0x38) == M(f32, a0, 0x40)) {
                M(s32, a0, 0x28) = M(s32, v8, 0x28);
                M(s32, a0, 0x2c) = M(s32, v8, 0x3c);
                M(s32, a0, 0x30) = M(s32, a0, 0x34) = M(s32, v8, 0x50);
                M(f32, a0, 0x38) = M(f32, a0, 0x40) = 0.0f;
                M(f32, a0, 0x44) = (((f32)((u32)(M(s32, M(s32, a0, 0x28), 0x4)))) - 1.0f);
                M(s32, a0, 0x54)++;
                M(s32, a0, 0x4c) = 0;
            }
            break;
        case 6:
            if (M(s32, a0, 0x4c) >= 97) {
                M(s32, a0, 0x104) = 0;
                (*(s32 (**)(s32, s32, s32, s32))D_0010805C)(1, 64, a0, 0);
                M(s32, a0, 0x50)++;
                M(s32, a0, 0x54) = 0;
                M(s32, a0, 0x4c) = 0;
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
            M(s32, a0, 0xc0) = 1;
            M(f32, a0, 0xc8) = (((f32)(((struct { u8 pad[0x104]; struct { s16 a; u8 p[58]; } e[1]; } *)v8)->e[M(s32, a0, 0x74)].a)) * 0.0001f);
            func_018C2F28(a0);
            func_018C2E48(a0);
            func_018C7530(a0);
        }
        return;
    }
    func_018C89F0(a0);
}
