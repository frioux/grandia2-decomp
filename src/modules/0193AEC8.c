#include "common.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern u8 D_0010805C[];
extern u8 D_0010806C[];
extern u8 D_001080C4[];
extern u8 D_001080FC[];
extern u8 D_00108190[];
extern u8 D_001081A0[];
extern u8 D_001081A4[];
extern u8 D_001081B4[];
extern u8 D_00108214[];
extern u8 D_001082F8[];
extern u8 D_0010836C[];
extern s32 func_019346C0(s32);
extern s32 func_01934A48(s32);
extern s32 func_01934B28(s32);
extern s32 func_0193A6C8(s32);
extern s32 func_0193ACF0(s32);
extern s32 func_0193BC38();
extern s32 func_0193C318(s32);
extern s32 func_0193C4D8(s32);
extern s32 func_0193CA90(s32);
extern s32 func_0193CB90(s32);
extern s32 func_0193CE58(s32);
extern s32 func_0193CFD0(s32);
extern s32 func_0193D538(s32);
extern s32 func_0193D630();
extern s32 func_0193D700();
extern s32 func_0193D7A8();
extern s32 func_0193D830();

void func_0193AEC8(s32 a0) {
    s32 v4;
    s32 v8;
    s32 vC;
    s32 v10;
    s32 v14;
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
            if (M(s32, ((*(s32 *)D_001082F8) + 0xba4), 0x48) < 64) {
                M(s32, a0, 0xc0) = 1;
                M(f32, a0, 0xc8) = (((f32)(((struct { u8 pad[0x104]; struct { s16 a; u8 p[58]; } e[1]; } *)v8)->e[M(s32, a0, 0x74)].a)) * 0.0001f);
                func_01934A48(a0);
                return;
            }
            if (!(func_019346C0(a0))) return;
            (*(s32 (**)(s32, s32, s32, s32))D_0010805C)(0, 64, a0, func_0193D630);
            M(s32, a0, 0x118) = (*(s32 (**)(s32))D_001080FC)(0x2100);
            v4 = M(s32, a0, 0x118);
            v10 = 0;
            while (v10 < 10) {
                ((struct { u8 pad[124]; struct { s32 a; u8 p[4]; } e[1]; } *)v4)->e[v10].a = 0;
                v10 = (v10 + 1);
            }
            M(s32, v4, 0x74) = 0;
            M(s32, v4, 0x68) = 0;
            M(s32, v4, 0xcc) = 0;
            M(s32, v4, 0xec) = 0;
            M(s32, v4, 0x6c) = -1;
            v14 = (v4 + 252);
            v10 = 0;
            while (v10 < 0x100) {
                *(s32 *)v14 = 0;
                v10 = (v10 + 1);
                v14 = (v14 + 32);
            }
            M(s32, v4, 0x20fc) = 1;
            M(s32, a0, 0x4c) = 0;
            M(s32, a0, 0x54)++;
        case 1:
            func_0193A6C8(a0);
            if (M(s32, a0, 0x4c) < 33) {
                (*(s32 (**)(s32, s32, f32))D_001081B4)(0, 7, (1.0f - (((f32)(M(s32, a0, 0x4c))) / 32.0f)));
                (*(s32 (**)(s32, s32, f32))D_001081B4)(a0, 1, 1.0f);
            } else if (!(M(s32, v4, 0x20fc))) {
                M(s32, a0, 0x50)++;
                M(s32, a0, 0x54) = 0;
            }
            break;
        }
        break;
    case 1:
        switch (M(s32, a0, 0x54)) {
        case 0:
            M(s32, a0, 0x28) = *(s32 *)v4;
            M(s32, a0, 0x2c) = 0;
            M(s32, a0, 0x30) = M(s32, a0, 0x34) = M(s32, v4, 0x4);
            M(f32, a0, 0x38) = M(f32, a0, 0x40) = 0.0f;
            M(f32, a0, 0x44) = (((f32)((u32)(M(s32, M(s32, a0, 0x28), 0x4)))) - 1.0f);
            M(f32, a0, 0x40) = M(f32, a0, 0x44);
            M(s32, a0, 0x34) = 0;
            M(s32, a0, 0x54)++;
        case 1:
            if ((*(s32 (**)(s32, s32, s32))D_00108190)(a0, 3, 0)) {
                func_0193CA90(a0);
                M(s32, a0, 0x104) = func_0193BC38;
                M(s32, a0, 0x54)++;
                M(s32, a0, 0x4c) = 0;
            }
            break;
        case 2:
            if (M(s32, a0, 0x4c) >= 121) {
                (*(s32 (**)(s32, s32, s32, s32))D_0010805C)(0, 0, a0, func_0193D700);
                M(s32, a0, 0x50)++;
                M(s32, a0, 0x54) = 0;
            }
            break;
        }
        break;
    case 2:
        switch (M(s32, a0, 0x54)) {
        case 0:
            M(s32, a0, 0xa8) = 0;
            M(s32, a0, 0x80) = 0;
            M(f32, a0, 0x88) = -1.3e+02f;
            (*(s32 (**)(s32, f32))D_001081A0)(a0, (M(f32, a0, 0x44) + 0.5f));
            M(f32, a0, 0x44) = (((f32)((u32)(M(s32, M(s32, a0, 0x28), 0x4)))) - 1.0f);
            M(f32, a0, 0x40) = M(f32, a0, 0x44);
            M(s32, a0, 0x34) = 0;
            M(s32, v4, 0xe8) = 0;
            M(s32, a0, 0x54)++;
        case 1:
            if ((*(s32 (**)(s32, s32, s32))D_00108190)(a0, 3, 0)) {
                (*(s32 (**)(s32, s32, s32, s32))D_0010805C)(0, 32, a0, func_0193D7A8);
                func_0193C318(a0);
                func_0193CE58(a0);
                M(s32, v4, 0xcc) = 0;
                (*(s32 (**)(s32))D_001080C4)(M(s32, v4, 0xd8));
                M(s32, v4, 0xd8) = -1;
                (*(s32 (**)(s32, f32, f32, f32, f32, s32))D_00108214)(20, 4e+01f, 0.0f, 3e+01f, 0.0f, 0);
                M(s32, a0, 0x4c) = 0;
                M(s32, a0, 0x54)++;
            }
            break;
        case 2:
            if (M(s32, a0, 0x4c) < 33) {
                (*(s32 (**)(s32, s32, f32))D_001081B4)(a0, 2, (((f32)(M(s32, a0, 0x4c))) / 32.0f));
                if (M(s32, a0, 0x4c) == 32) {
                    (*(s32 (**)(s32, s32, s32, s32))D_0010805C)(0, 0x200, a0, func_0193D830);
                }
            } else if (M(s32, a0, 0x4c) == 96) {
                (*(s32 (**)(s32, f32, f32, f32, f32, s32))D_00108214)(90, 0.0f, 5.0f, 0.0f, 5.0f, 0);
            } else if (M(s32, a0, 0x4c) == 160) {
                (*(s32 (**)(s32, f32, f32, f32, f32, s32))D_00108214)(30, 4e+01f, 3.0f, 3e+01f, 3.0f, 0);
            } else if (M(s32, a0, 0x4c) == 168) {
                (*(s32 (**)(s32, s32))D_0010806C)(a0, 0);
            } else if (M(s32, a0, 0x4c) >= 0x181) {
                M(s32, v4, 0x74)++;
                (*(s32 (**)(s32, f32, f32, f32, f32, s32))D_00108214)(96, 3.0f, 0.0f, 3.0f, 0.0f, 0);
                v14 = 0;
                while (v14 < 4) {
                    M(s32, (s32)((u8 *)&((struct { u8 b[0x254]; } *)(*(s32 *)D_001082F8))[v14]), 0x8) = ((M(s32, (s32)((u8 *)&((struct { u8 b[0x254]; } *)(*(s32 *)D_001082F8))[v14]), 0x8)) | 4);
                    v14 = (v14 + 1);
                }
                M(s32, a0, 0x4c) = 0;
                M(s32, a0, 0x54)++;
            }
            break;
        case 3:
            if (!(M(s32, v4, 0x74))) {
                (*(s32 (**)(s32, s32, s32, s32))D_0010805C)(1, 64, 0, 0);
                (*(s32 (**)(s32, f32))D_001081A0)(a0, (M(f32, a0, 0x44) + 0.5f));
                M(f32, a0, 0x44) = (((f32)((u32)(M(s32, M(s32, a0, 0x28), 0x4)))) - 1.0f);
                M(f32, a0, 0x40) = M(f32, a0, 0x44);
                M(s32, a0, 0x34) = 0;
                M(s32, a0, 0x54)++;
                M(s32, a0, 0x4c) = 0;
            }
            break;
        case 4:
            if (M(s32, a0, 0x4c) < 32) {
                (*(s32 (**)(s32, s32, f32))D_001081B4)(0, 7, (((f32)(M(s32, a0, 0x4c))) / 32.0f));
                (*(s32 (**)(s32, s32, f32))D_001081B4)(a0, 3, 1.0f);
            } else if (M(s32, a0, 0x4c) == 32) {
                (*(s32 (**)(s32, s32, f32))D_001081B4)(0, 7, 1.0f);
                M(s32, a0, 0x104) = 0;
            } else if (M(f32, a0, 0x38) == M(f32, a0, 0x40)) {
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
    case 3:
        if (M(s32, a0, 0x4c) >= 4) {
            if (*(s32 *)(*(s32 *)D_0010836C) < 101) {
                (*(s32 (**)(s32, s32))D_001081A4)(((u8 *)v20), 1);
                M(f32, a0, 0x8c) = v20[0];
                M(f32, a0, 0x94) = v20[1];
            }
            M(s32, a0, 0xc0) = 1;
            M(f32, a0, 0xc8) = (((f32)(((struct { u8 pad[0x104]; struct { s16 a; u8 p[58]; } e[1]; } *)v8)->e[M(s32, a0, 0x74)].a)) * 0.0001f);
            func_01934B28(a0);
            func_01934A48(a0);
            func_0193ACF0(a0);
        }
        return;
    }
    func_0193C4D8(a0);
    func_0193CB90(a0);
    func_0193CFD0(a0);
    func_0193D538(a0);
}
