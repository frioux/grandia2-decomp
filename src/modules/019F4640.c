#include "common.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

typedef struct { s32 w[3]; } Block12;

extern u8 D_0010190C[];
extern u8 D_00108058[];
extern u8 D_0010805C[];
extern u8 D_001080F0[];
extern u8 D_001080F4[];
extern u8 D_001080FC[];
extern u8 D_00108190[];
extern u8 D_00108194[];
extern u8 D_001081A0[];
extern u8 D_00108228[];
extern u8 D_00108244[];
extern u8 D_001082F8[];
extern s32 func_019F3FD8(s32);
extern s32 func_019F4360(s32);
extern s32 func_019F4FD0(s32);
extern s32 func_019F5330(s32);
extern s32 func_019F53B0();
extern s32 func_019F56C0();

void func_019F4640(s32 a0) {
    s32 v4;
    s32 v8;
    s32 vC;
    s32 v10;
    v4 = M(s32, a0, 0x118);
    v8 = (s32)((u8 *)&((struct { u8 b[0x254]; } *)(*(s32 *)D_001082F8))[*(s32 *)(M(s32, a0, 0x11c))]);
    vC = (s32)((u8 *)&((struct { u8 b[0x254]; } *)(*(s32 *)D_001082F8))[M(s32, v8, 0x58)]);
    M(Block12, v8, 140) = M(Block12, v8, 128);
    M(Block12, v8, 128) = M(Block12, a0, 128);
    if (!((M(s32, a0, 0x50) <= 0) || (M(s32, v8, 0x50) == M(s32, v4, 0xc)))) {
        M(s32, a0, 0x50)++;
        M(s32, a0, 0x54) = 0;
        M(s32, v4, 0xc) = M(s32, v8, 0x50);
    }
    switch (M(s32, a0, 0x50)) {
    case 0:
        switch (M(s32, a0, 0x54)) {
        case 0:
            if (!(func_019F3FD8(a0))) break;
            (*(s32 (**)(s32, s32, s32, s32))D_0010805C)(0, 0, a0, func_019F56C0);
            M(s32, a0, 0x118) = (*(s32 (**)(s32))D_001080FC)(20);
            v4 = M(s32, a0, 0x118);
            M(s32, v4, 0x8) = 1;
            M(s32, v4, 0xc) = M(s32, v8, 0x50);
            M(s32, v4, 0x10) = 0;
            M(s32, v8, 0xa8) = M(s32, a0, 0xa8);
            M(s32, a0, 0x4c) = 0;
            M(s32, a0, 0x54)++;
        case 1:
            if (M(s32, v8, 0x58) < 4) {
                (*(s32 (**)(s32))D_00108194)(v8);
                M(s32, a0, 0xa8) = M(s32, v8, 0xa8);
            }
            func_019F4FD0(a0);
            if (!(M(s32, v4, 0x8) || (M(s32, a0, 0x4c) < 64))) {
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
            M(s32, a0, 0x104) = func_019F53B0;
            M(s32, a0, 0x54)++;
        case 1:
            if ((*(s32 (**)(s32, s32, s32))D_00108190)(a0, 3, 0)) {
                (*(s32 (**)(void))D_00108244)();
                (*(s32 (**)(s32, s32, f32))D_001080F0)(M(s32, v8, 0x78), v8, 1e+01f);
                if (!((M(s32, v8, 0x58) == *(s32 *)v8) || (M(s32, v8, 0x58) == *(s32 *)a0))) {
                    M(s32, a0, 0xa8) = M(s32, v8, 0xa8) = ((s32)((((double)((*(f32 (**)(f32, f32))D_0010190C)((M(f32, vC, 0x80) - M(f32, a0, 0x80)), (M(f32, vC, 0x88) - M(f32, a0, 0x88))))) * 65536.0) / 6.283184));
                }
                M(s32, a0, 0x3c) = 0;
                M(s32, a0, 0x54)++;
                M(f32, v4, 0x10) = (M(f32, v4, 0x10) + 0.0625f);
            }
            break;
        case 2:
            if (M(f32, v4, 0x10) < 1.0f) {
                M(f32, v4, 0x10) = (M(f32, v4, 0x10) + 0.0625f);
                if (1.0f <= M(f32, v4, 0x10)) {
                    M(f32, v4, 0x10) = 1.0f;
                    M(s32, a0, 0x54)++;
                }
            }
            break;
        case 3:
            if (0.0f < M(f32, v4, 0x10)) {
                M(f32, v4, 0x10) = (M(f32, v4, 0x10) - 0.03125f);
            }
            break;
        }
        break;
    case 2:
        switch (M(s32, a0, 0x54)) {
        case 0:
            M(s32, a0, 0x4c) = 0;
            M(s32, a0, 0x54)++;
        case 1:
            if (M(s32, a0, 0x4c) >= 10) {
                M(f32, a0, 0x3c) = 0.5f;
                (*(s32 (**)(void))D_001080F4)();
                M(s32, a0, 0x54)++;
            }
            break;
        }
        if (0.0f < M(f32, v4, 0x10)) {
            M(f32, v4, 0x10) = (M(f32, v4, 0x10) - 0.03125f);
        }
        break;
    case 3:
        switch (M(s32, a0, 0x54)) {
        case 0:
            (*(s32 (**)(s32, f32))D_001081A0)(a0, (M(f32, a0, 0x44) + 0.5f));
            M(f32, a0, 0x44) = (((f32)((u32)(M(s32, M(s32, a0, 0x28), 0x4)))) - 1.0f);
            M(f32, a0, 0x40) = M(f32, a0, 0x44);
            M(s32, a0, 0x34) = 0;
            M(s32, a0, 0x104) = 0;
            M(s32, a0, 0x54)++;
        }
        break;
    case 4:
        if (M(f32, a0, 0x38) == M(f32, a0, 0x40)) {
            v10 = M(s32, a0, 0x120);
            M(s32, a0, 0x28) = M(s32, v10, 0x28);
            M(s32, a0, 0x2c) = M(s32, v10, 0x3c);
            M(s32, a0, 0x30) = M(s32, a0, 0x34) = M(s32, v10, 0x50);
            M(f32, a0, 0x38) = M(f32, a0, 0x40) = 0.0f;
            M(f32, a0, 0x44) = (((f32)((u32)(M(s32, M(s32, a0, 0x28), 0x4)))) - 1.0f);
            v10 = M(s32, v8, 0x120);
            M(s32, v8, 0xc0) = 1;
            M(f32, v8, 0xc8) = (((f32)(((struct { u8 pad[0x104]; struct { s16 a; u8 p[58]; } e[1]; } *)v10)->e[M(s32, v8, 0x74)].a)) * 0.0001f);
            (*(s32 (**)(s32, s32, s32))D_00108228)(126, 255, 245);
            (*(s32 (**)(s32))D_00108058)(*(s32 *)a0);
            func_019F4360(a0);
            func_019F5330(a0);
        }
        break;
    }
    M(Block12, v8, 128) = M(Block12, v8, 140);
}
