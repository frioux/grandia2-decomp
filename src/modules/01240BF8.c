#include "common.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern u8 D_0010190C[];
extern u8 D_0010805C[];
extern u8 D_001080FC[];
extern u8 D_00108160[];
extern u8 D_00108190[];
extern u8 D_00108194[];
extern u8 D_001081A4[];
extern u8 D_00108224[];
extern u8 D_001082F8[];
extern u8 D_0010836C[];
extern s32 func_01240168(s32);
extern s32 func_01240748(s32);
extern s32 func_01240838(s32, s32);
extern s32 func_01241258(s32, s32);
extern s32 func_012426F8();
extern s32 func_01243F88();
extern s32 func_01244060();
extern s32 func_01244130();

void func_01240BF8(s32 a0) {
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
            if (!((*(s32 (**)(s32))D_00108160)(a0))) {
                return;
            } else {
                M(s32, a0, 0x118) = (*(s32 (**)(s32))D_001080FC)(0x4284);
                v4 = M(s32, a0, 0x118);
                M(s32, v4, 0x174) = M(s32, a0, 0x58);
                M(f32, v4, 0x178) = 5e+02f;
                (*(s32 (**)(s32, s32, s32, s32))D_0010805C)(0, 64, a0, func_01244060);
                M(s32, v4, 0x16c) = 1;
                M(s32, a0, 0x54)++;
            }
        case 1:
            (*(s32 (**)(s32))D_00108194)(a0);
            func_01240168(a0);
            if (!(M(s32, v4, 0x16c))) {
                M(s32, a0, 0x50)++;
                M(s32, a0, 0x54) = 0;
            }
            break;
        }
        break;
    case 1:
        switch (M(s32, a0, 0x54)) {
        case 0:
            vC = (s32)((u8 *)&((struct { u8 b[0x254]; } *)(*(s32 *)D_001082F8))[M(s32, a0, 0x58)]);
            M(s32, a0, 0xa8) = ((s32)((((double)((*(f32 (**)(f32, f32))D_0010190C)((M(f32, vC, 0x80) - M(f32, a0, 0x80)), (M(f32, vC, 0x88) - M(f32, a0, 0x88))))) * 65536.0) / 6.283184));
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
                func_01240838(a0, v4);
                M(s32, a0, 0x104) = func_012426F8;
                M(s32, v4, 0x170) = 0;
                M(s32, v4, 0x16c) = 0;
                M(s32, a0, 0x4c) = 0;
                M(s32, a0, 0x54)++;
            }
            break;
        case 2:
            if (M(s32, a0, 0x4c) == 30) {
                M(s32, a0, 0xa8) = ((M(s32, a0, 0xa8)) & 0xffff);
                if (!((M(s32, a0, 0xa8) < 0x5556) || (0xaaa9 < M(s32, a0, 0xa8)))) {
                    (*(s32 (**)(s32, s32, s32, s32))D_0010805C)(0, 64, a0, func_01243F88);
                } else {
                    (*(s32 (**)(s32, s32, s32, s32))D_0010805C)(0, 64, a0, func_01244130);
                }
            }
            func_01241258(a0, v4);
            break;
        case 3:
            M(s32, a0, 0x104) = 0;
            (*(s32 (**)(s32, s32, s32, s32))D_0010805C)(1, 64, 0, 0);
            M(s32, a0, 0x4c) = 0;
            M(s32, a0, 0x50)++;
            M(s32, a0, 0x54) = 0;
            break;
        }
        break;
    case 2:
        if (M(s32, a0, 0x4c) >= 4) {
            M(s32, a0, 0x28) = M(s32, v8, 0x2c);
            M(s32, a0, 0x2c) = M(s32, v8, 0x40);
            M(s32, a0, 0x30) = M(s32, a0, 0x34) = M(s32, v8, 0x54);
            M(f32, a0, 0x38) = M(f32, a0, 0x40) = 0.0f;
            M(f32, a0, 0x44) = (((f32)((u32)(M(s32, M(s32, a0, 0x28), 0x4)))) - 1.0f);
            if (*(s32 *)(*(s32 *)D_0010836C) < 101) {
                (*(s32 (**)(s32, s32))D_001081A4)(((u8 *)v10), 1);
                M(f32, a0, 0x8c) = v10[0];
                M(f32, a0, 0x94) = v10[1];
            }
            (*(s32 (**)(s32))D_00108224)(a0);
            func_01240748(a0);
            break;
        }
        break;
    }
}
