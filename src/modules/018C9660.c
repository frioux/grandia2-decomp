#include "common.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

typedef struct { s32 w[3]; } Block12;

extern u8 D_00100A4C[];
extern u8 D_0010190C[];
extern u8 D_00108058[];
extern u8 D_001080A4[];
extern u8 D_001080A8[];
extern u8 D_001080F0[];
extern u8 D_001080F4[];
extern u8 D_001080FC[];
extern u8 D_00108190[];
extern u8 D_0010819C[];
extern u8 D_001081AC[];
extern u8 D_00108228[];
extern u8 D_001082F8[];
extern u8 D_0010833C[];
extern s32 func_018C2AC0(s32);
extern s32 func_018C2E48(s32);
extern s32 func_018C9300(s32);
extern s32 func_018C95C0(s32);

void func_018C9660(s32 a0) {
    s32 v4;
    s32 v8;
    s32 vC;
    s32 v10;
    f32 v14;
    v4 = (s32)((u8 *)&((struct { u8 b[0x254]; } *)(*(s32 *)D_001082F8))[*(s32 *)(M(s32, a0, 0x11c))]);
    v8 = (s32)((u8 *)&((struct { u8 b[0x254]; } *)(*(s32 *)D_001082F8))[M(s32, v4, 0x58)]);
    vC = M(s32, a0, 0x118);
    M(Block12, v4, 140) = M(Block12, v4, 128);
    M(Block12, v4, 128) = M(Block12, a0, 128);
    if (!((M(s32, a0, 0x50) <= 0) || (M(s32, v4, 0x50) == M(s32, vC, 0x17c)))) {
        M(s32, a0, 0x50)++;
        M(s32, a0, 0x54) = 0;
        M(s32, vC, 0x17c) = M(s32, v4, 0x50);
    }
    switch (M(s32, a0, 0x50)) {
    case 0:
        switch (M(s32, a0, 0x54)) {
        case 0:
            if (!(func_018C2AC0(a0))) break;
            M(s32, a0, 0x118) = (*(s32 (**)(s32))D_001080FC)(0x180);
            vC = M(s32, a0, 0x118);
            M(s32, vC, 0x17c) = M(s32, v4, 0x50);
            M(s32, vC, 0x178) = 1;
            M(s32, v4, 0xa8) = M(s32, a0, 0xa8);
            M(s32, a0, 0x54)++;
        case 1:
            if (M(s32, v4, 0x58) < 4) {
                (*(s32 (**)(s32, s32, s32))D_001081AC)(v4, 32, 0x100);
                M(s32, a0, 0xa8) = M(s32, v4, 0xa8);
            }
            func_018C9300(a0);
            if (!(M(s32, vC, 0x178))) {
                M(s32, a0, 0x50)++;
                M(s32, a0, 0x54) = 0;
            }
            break;
        }
        break;
    case 1:
        switch (M(s32, a0, 0x54)) {
        case 0:
            v10 = M(s32, a0, 0x120);
            M(s32, a0, 0x28) = M(s32, v10, 0x2c);
            M(s32, a0, 0x2c) = M(s32, v10, 0x40);
            M(s32, a0, 0x30) = M(s32, a0, 0x34) = M(s32, v10, 0x54);
            M(f32, a0, 0x38) = M(f32, a0, 0x40) = 0.0f;
            M(f32, a0, 0x44) = (((f32)((u32)(M(s32, M(s32, a0, 0x28), 0x4)))) - 1.0f);
            if (((*(f32 (**)(f32))D_00100A4C)((((M(f32, a0, 0x80) - M(f32, v8, 0x80)) * (M(f32, a0, 0x80) - M(f32, v8, 0x80))) + ((M(f32, a0, 0x88) - M(f32, v8, 0x88)) * (M(f32, a0, 0x88) - M(f32, v8, 0x88))))) < 3.8e+02f)) {
                M(s32, a0, 0x54) = 10;
                return;
            } else {
                M(s32, a0, 0x54) = 1;
            }
        case 1:
            if ((*(s32 (**)(s32, s32, f32, f32, s32))D_001080A4)(a0, (v8 + 128), ((((f32)(M(s32, a0, 0x15c))) * 9.6f) * (*(s32 *)(*(s32 *)D_0010833C) == 12 ? M(f32, a0, 0x24c) : 0.01f)), 3.8e+02f, 0)) {
                M(s32, a0, 0x50)++;
                M(s32, a0, 0x54) = 0;
            }
            break;
        case 10:
            (*(s32 (**)(s32, s32, s32))D_001081AC)(a0, 32, 0x100);
            (*(s32 (**)(s32, s32, f32, s32))D_001080A8)(a0, ((s32)((((double)((*(f32 (**)(f32, f32))D_0010190C)((M(f32, a0, 0x80) - M(f32, v8, 0x80)), (M(f32, a0, 0x88) - M(f32, v8, 0x88))))) * 65536.0) / 6.283184)), ((((f32)(M(s32, a0, 0x15c))) * 9.6f) * (*(s32 *)(*(s32 *)D_0010833C) == 12 ? M(f32, a0, 0x24c) : 0.01f)), 0);
            if (3.8e+02f <= (*(f32 (**)(f32))D_00100A4C)((((M(f32, a0, 0x80) - M(f32, v8, 0x80)) * (M(f32, a0, 0x80) - M(f32, v8, 0x80))) + ((M(f32, a0, 0x88) - M(f32, v8, 0x88)) * (M(f32, a0, 0x88) - M(f32, v8, 0x88)))))) {
                M(s32, a0, 0x50)++;
                M(s32, a0, 0x54) = 0;
            }
            break;
        }
        M(s32, v4, 0xa8) = M(s32, a0, 0xa8);
        break;
    case 2:
        switch (M(s32, a0, 0x54)) {
        case 0:
            v10 = M(s32, a0, 0x30);
            M(s32, a0, 0x30) = M(s32, vC, 0x4);
            v14 = (*(f32 (**)(s32, s32, s32))D_0010819C)(a0, 3, 0);
            M(s32, a0, 0x30) = v10;
            (*(s32 (**)(s32, s32, f32))D_001080F0)(56, v4, v14);
            if (!((M(s32, v4, 0x58) == *(s32 *)v4) || (M(s32, v4, 0x58) == *(s32 *)a0))) {
                M(s32, a0, 0xa8) = M(s32, v4, 0xa8) = ((s32)((((double)((*(f32 (**)(f32, f32))D_0010190C)((M(f32, v8, 0x80) - M(f32, a0, 0x80)), (M(f32, v8, 0x88) - M(f32, a0, 0x88))))) * 65536.0) / 6.283184));
            }
            M(s32, a0, 0x54)++;
        }
        break;
    case 3:
        switch (M(s32, a0, 0x54)) {
        case 0:
            M(s32, a0, 0x28) = *(s32 *)vC;
            M(s32, a0, 0x2c) = 0;
            M(s32, a0, 0x30) = M(s32, a0, 0x34) = M(s32, vC, 0x4);
            M(f32, a0, 0x38) = M(f32, a0, 0x40) = 0.0f;
            M(f32, a0, 0x44) = (((f32)((u32)(M(s32, M(s32, a0, 0x28), 0x4)))) - 1.0f);
            M(f32, a0, 0x40) = M(f32, a0, 0x44);
            M(s32, a0, 0x34) = 0;
            M(s32, a0, 0x54)++;
        case 1:
            if ((*(s32 (**)(s32, s32, s32))D_00108190)(a0, 3, 0)) {
                (*(s32 (**)(void))D_001080F4)();
                M(s32, a0, 0x54)++;
            }
            break;
        }
        break;
    case 4:
        break;
    case 5:
        v10 = M(s32, a0, 0x120);
        M(s32, a0, 0x28) = M(s32, v10, 0x28);
        M(s32, a0, 0x2c) = M(s32, v10, 0x3c);
        M(s32, a0, 0x30) = M(s32, a0, 0x34) = M(s32, v10, 0x50);
        M(f32, a0, 0x38) = M(f32, a0, 0x40) = 0.0f;
        M(f32, a0, 0x44) = (((f32)((u32)(M(s32, M(s32, a0, 0x28), 0x4)))) - 1.0f);
        v10 = M(s32, v4, 0x120);
        M(s32, v4, 0xc0) = 1;
        M(f32, v4, 0xc8) = (((f32)(((struct { u8 pad[0x104]; struct { s16 a; u8 p[58]; } e[1]; } *)v10)->e[M(s32, v4, 0x74)].a)) * 0.0001f);
        (*(s32 (**)(s32, s32, s32))D_00108228)(126, 255, 245);
        (*(s32 (**)(s32))D_00108058)(*(s32 *)a0);
        func_018C2E48(a0);
        func_018C95C0(a0);
        break;
    }
    M(Block12, v4, 128) = M(Block12, v4, 140);
}
