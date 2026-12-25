#include "common.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern u8 D_0010805C[];
extern u8 D_0010806C[];
extern u8 D_001080A4[];
extern u8 D_001080C0[];
extern u8 D_001080C4[];
extern u8 D_001080DC[];
extern u8 D_001080E0[];
extern u8 D_001080FC[];
extern u8 D_00108160[];
extern u8 D_00108194[];
extern u8 D_001081A4[];
extern u8 D_00108224[];
extern u8 D_001082F8[];
extern u8 D_0010836C[];
extern s32 func_013D1EC0(s32);
extern s32 func_013D2018(s32);
extern s32 func_013D2C30(s32, s32);
extern s32 func_013D3488();

void func_013D24E0(s32 a0) {
    s32 v4;
    s32 v8;
    s32 padC;
    f32 v10[4];
    v4 = M(s32, a0, 0x120);
    v8 = M(s32, a0, 0x118);
    switch (M(s32, a0, 0x50)) {
    case 0:
        switch (M(s32, a0, 0x54)) {
        case 0:
            if (!((*(s32 (**)(s32))D_00108160)(a0))) {
                return;
            } else {
                (*(s32 (**)(s32, s32, s32, s32))D_0010805C)(5, 64, a0, 0);
                M(s32, a0, 0x118) = (*(s32 (**)(s32))D_001080FC)(80);
                v8 = M(s32, a0, 0x118);
                M(s32, v8, 0x20) = 1;
                M(s32, a0, 0x4c) = 0;
                M(s32, a0, 0x54)++;
            }
        case 1:
            func_013D2018(a0);
            (*(s32 (**)(s32))D_00108194)(a0);
            if (!((M(s32, a0, 0x4c) < 65) || M(s32, v8, 0x20))) {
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
            if ((*(s32 (**)(s32, s32, f32, f32, s32))D_001080A4)(a0, (((s32)((u8 *)&((struct { u8 b[0x254]; } *)(*(s32 *)D_001082F8))[M(s32, a0, 0x58)])) + 128), 1e+01f, 1.7e+02f, 0)) {
                M(s32, a0, 0x50)++;
                M(s32, a0, 0x54) = 0;
            }
            break;
        }
        break;
    case 2:
        switch (M(s32, a0, 0x54)) {
        case 0:
            M(s32, a0, 0x104) = func_013D3488;
            M(f32, M(s32, v8, 0x8), 0x8) = M(f32, M(s32, v8, 0x10), 0x8) = M(f32, a0, 0x80);
            M(f32, M(s32, v8, 0x8), 0xc) = M(f32, M(s32, v8, 0x10), 0xc) = (M(f32, a0, 0x84) + -45.0f);
            M(f32, M(s32, v8, 0x8), 0x10) = M(f32, M(s32, v8, 0x10), 0x10) = M(f32, a0, 0x88);
            M(s32, M(s32, v8, 0x8), 0x18) = M(s32, M(s32, v8, 0x10), 0x18) = M(s32, a0, 0xa8);
            M(f32, v8, 0x28) = M(f32, v8, 0x2c) = M(f32, v8, 0x30) = 0.0f;
            M(s32, v8, 0x44) = (*(s32 (**)(s32))D_001080C0)(0x10000);
            (*(s32 (**)(s32, f32, f32, f32, f32))D_001080DC)(M(s32, v8, 0x44), 1.0f, 0.0f, 1.0f, 0.0f);
            (*(s32 (**)(s32, f32, f32))D_001080E0)(M(s32, v8, 0x44), 2e+02f, 3e+02f);
            M(s32, a0, 0x28) = *(s32 *)v8;
            M(s32, a0, 0x2c) = 0;
            M(s32, a0, 0x30) = M(s32, a0, 0x34) = M(s32, v8, 0x4);
            M(f32, a0, 0x38) = M(f32, a0, 0x40) = 0.0f;
            M(f32, a0, 0x44) = (((f32)((u32)(M(s32, M(s32, a0, 0x28), 0x4)))) - 1.0f);
            M(f32, a0, 0x40) = M(f32, a0, 0x44);
            M(s32, a0, 0x34) = 0;
            M(s32, a0, 0x4c) = 0;
            M(s32, a0, 0x54)++;
        case 1:
            func_013D2C30(a0, v8);
            break;
        case 2:
            if (M(s32, a0, 0x4c) == 40) {
                (*(s32 (**)(s32))D_001080C4)(M(s32, v8, 0x44));
                (*(s32 (**)(s32, s32))D_0010806C)(a0, 0);
                M(s32, a0, 0x50)++;
                M(s32, a0, 0x54) = 0;
            }
            break;
        }
        break;
    case 3:
        if (M(s32, a0, 0x4c) >= 4) {
            (*(s32 (**)(s32, s32, s32, s32))D_0010805C)(1, 64, 0, 0);
            M(s32, a0, 0x28) = M(s32, v4, 0x2c);
            M(s32, a0, 0x2c) = M(s32, v4, 0x40);
            M(s32, a0, 0x30) = M(s32, a0, 0x34) = M(s32, v4, 0x54);
            M(f32, a0, 0x38) = M(f32, a0, 0x40) = 0.0f;
            M(f32, a0, 0x44) = (((f32)((u32)(M(s32, M(s32, a0, 0x28), 0x4)))) - 1.0f);
            if (*(s32 *)(*(s32 *)D_0010836C) < 101) {
                (*(s32 (**)(s32, s32))D_001081A4)(((u8 *)v10), 1);
                M(f32, a0, 0x8c) = v10[0];
                M(f32, a0, 0x94) = v10[1];
            }
            (*(s32 (**)(s32))D_00108224)(a0);
            func_013D1EC0(a0);
        }
        break;
    }
}
