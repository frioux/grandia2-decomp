#include "common.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

typedef struct { s32 w[3]; } Block12;

extern u8 D_0010190C[];
extern u8 D_0010805C[];
extern u8 D_0010806C[];
extern u8 D_001080FC[];
extern u8 D_00108140[];
extern u8 D_00108190[];
extern u8 D_001081AC[];
extern u8 D_00108214[];
extern u8 D_001082F8[];
extern s32 func_019F3FD8(s32);
extern s32 func_019F4360(s32);
extern s32 func_019F4440(s32);
extern s32 func_019FFDC0(s32);
extern s32 func_01A000C0(s32);
extern s32 func_01A009C8();
extern s32 func_01A018B8(s32);
extern s32 func_01A01AC0(s32);
extern s32 func_01A01FE0(s32);
extern s32 func_01A02030(s32);
extern s32 func_01A023D0(s32);
extern s32 func_01A02600();
extern s32 func_01A02710();
extern s32 func_01A027E8();

void func_01A00160(s32 a0) {
    s32 v4;
    s32 v8;
    s32 vC;
    s32 v10;
    v4 = (s32)((u8 *)&((struct { u8 b[0x254]; } *)(*(s32 *)D_001082F8))[*(s32 *)(M(s32, a0, 0x11c))]);
    v8 = (s32)((u8 *)&((struct { u8 b[0x254]; } *)(*(s32 *)D_001082F8))[M(s32, v4, 0x58)]);
    vC = M(s32, a0, 0x118);
    M(Block12, v4, 140) = M(Block12, v4, 128);
    M(Block12, v4, 128) = M(Block12, a0, 128);
    switch (M(s32, a0, 0x50)) {
    case 0:
        switch (M(s32, a0, 0x54)) {
        case 0:
            if (!(func_019F3FD8(a0))) break;
            (*(s32 (**)(s32, s32, s32, s32))D_0010805C)(0, 64, a0, func_01A02600);
            M(s32, a0, 0x118) = (*(s32 (**)(s32))D_001080FC)(0x268);
            vC = M(s32, a0, 0x118);
            M(s32, vC, 0x34) = 0;
            M(s32, vC, 0x5c) = 0;
            v10 = 0;
            while (v10 < 16) {
                ((struct { u8 pad[100]; struct { s32 a; u8 p[28]; } e[1]; } *)vC)->e[v10].a = 0;
                v10 = (v10 + 1);
            }
            M(s32, vC, 0x264) = 1;
            M(s32, a0, 0x4c) = 0;
            M(s32, a0, 0x54)++;
        case 1:
            (*(s32 (**)(s32, s32, s32))D_001081AC)(v4, 32, 0x100);
            M(s32, a0, 0xa8) = M(s32, v4, 0xa8);
            func_019FFDC0(a0);
            if (!(M(s32, vC, 0x264))) {
                M(s32, a0, 0x50)++;
                M(s32, a0, 0x54) = 0;
            }
            break;
        }
        break;
    case 1:
        switch (M(s32, a0, 0x54)) {
        case 0:
            if (M(s32, v4, 0x58) != *(s32 *)v4) {
                M(s32, v4, 0xa8) = ((s32)((((double)((*(f32 (**)(f32, f32))D_0010190C)((M(f32, v8, 0x80) - M(f32, v4, 0x80)), (M(f32, v8, 0x88) - M(f32, v4, 0x88))))) * 65536.0) / 6.283184));
                M(s32, a0, 0xa8) = M(s32, v4, 0xa8);
            }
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
                M(s32, a0, 0x104) = func_01A009C8;
                func_01A01FE0(a0);
                M(s32, a0, 0x3c) = 0;
                M(s32, a0, 0x54)++;
            }
            break;
        case 2:
            if (1.0f <= M(f32, vC, 0x5c)) {
                (*(s32 (**)(s32, s32, s32, s32))D_0010805C)(0, 0, a0, func_01A02710);
                M(s32, a0, 0x54)++;
            }
            break;
        case 3:
            (*(s32 (**)(s32, s32))D_00108140)(0x73b, 0);
            M(s32, vC, 0x5c) = 0;
            func_01A018B8(a0);
            (*(s32 (**)(s32, s32))D_0010806C)(v4, 0);
            (*(s32 (**)(s32, s32, s32, s32))D_0010805C)(0, 64, a0, func_01A027E8);
            (*(s32 (**)(s32, f32, f32, f32, f32, s32))D_00108214)(20, 4e+01f, 2e+01f, 3e+01f, 15.0f, 0);
            M(s32, a0, 0x54)++;
        case 4:
            if (M(f32, vC, 0x34) <= 0.0f) {
                (*(s32 (**)(s32, s32, s32, s32))D_0010805C)(1, 64, 0, 0);
                M(f32, a0, 0x3c) = 0.5f;
                M(s32, a0, 0x54)++;
            }
            break;
        case 5:
            if (M(f32, a0, 0x38) == M(f32, a0, 0x40)) {
                v10 = M(s32, a0, 0x120);
                M(s32, a0, 0x28) = M(s32, v10, 0x28);
                M(s32, a0, 0x2c) = M(s32, v10, 0x3c);
                M(s32, a0, 0x30) = M(s32, a0, 0x34) = M(s32, v10, 0x50);
                M(f32, a0, 0x38) = M(f32, a0, 0x40) = 0.0f;
                M(f32, a0, 0x44) = (((f32)((u32)(M(s32, M(s32, a0, 0x28), 0x4)))) - 1.0f);
                M(s32, a0, 0x104) = 0;
                M(s32, a0, 0x50)++;
                M(s32, a0, 0x54) = 0;
                M(s32, a0, 0x4c) = 0;
            }
            break;
        }
        break;
    case 2:
        if (M(s32, a0, 0x4c) >= 4) {
            v10 = M(s32, v4, 0x120);
            M(s32, v4, 0xc0) = 1;
            M(f32, v4, 0xc8) = (((f32)(((struct { u8 pad[0x104]; struct { s16 a; u8 p[58]; } e[1]; } *)v10)->e[M(s32, v4, 0x74)].a)) * 0.0001f);
            func_019F4440(a0);
            func_019F4360(a0);
            func_01A000C0(a0);
        }
        M(Block12, v4, 128) = M(Block12, v4, 140);
        return;
    }
    M(Block12, v4, 128) = M(Block12, v4, 140);
    func_01A01AC0(a0);
    func_01A02030(a0);
    func_01A023D0(a0);
}
