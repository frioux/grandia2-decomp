#include "common.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern u8 D_00101970[];
extern u8 D_0010805C[];
extern u8 D_001080FC[];
extern u8 D_00108190[];
extern u8 D_001081A4[];
extern u8 D_001081AC[];
extern u8 D_001082F8[];
extern u8 D_0010836C[];
extern s32 func_019A3658(s32);
extern s32 func_019A39E0(s32);
extern s32 func_019A3AC0(s32);
extern s32 func_019A7820(s32);
extern s32 func_019A7AC0(s32);
extern s32 func_019A8568();
extern s32 func_019A8988(s32);
extern s32 func_019A8C90(s32);
extern s32 func_019A92F0(s32);
extern s32 func_019A9838(s32);
extern s32 func_019A9960();

void func_019A7B60(s32 a0) {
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
            if (((M(s32, ((*(s32 *)D_001082F8) + 0xba4), 0x48) < 64) || (M(s32, ((*(s32 *)D_001082F8) + 0xdf8), 0x48) < 64))) {
                M(s32, a0, 0xc0) = 1;
                M(f32, a0, 0xc8) = (((f32)(((struct { u8 pad[0x104]; struct { s16 a; u8 p[58]; } e[1]; } *)v8)->e[M(s32, a0, 0x74)].a)) * 0.0001f);
                func_019A39E0(a0);
                return;
            }
            if (!(func_019A3658(a0))) return;
            (*(s32 (**)(s32, s32, s32, s32))D_0010805C)(0, 64, a0, func_019A9960);
            M(s32, a0, 0x118) = (*(s32 (**)(s32))D_001080FC)(0x37bc);
            v4 = M(s32, a0, 0x118);
            v10 = 0;
            while (v10 < 128) {
                ((struct { u8 pad[0x1b8]; struct { s32 a; u8 p[32]; } e[1]; } *)v4)->e[v10].a = -1;
                ((struct { u8 pad[0x13b8]; struct { s32 a; u8 p[12]; } e[1]; } *)v4)->e[v10].a = 0;
                v10 = (v10 + 1);
            }
            v10 = 0;
            while (v10 < 0x100) {
                ((struct { u8 pad[0x1bb8]; struct { s32 a; u8 p[24]; } e[1]; } *)v4)->e[v10].a = 0;
                v10 = (v10 + 1);
            }
            v10 = 0;
            while (v10 < 4) {
                if (M(s32, (s32)((u8 *)&((struct { u8 b[0x254]; } *)(*(s32 *)D_001082F8))[v10]), 0x48) >= 64) {
                    ((struct { u8 pad[0x1a8]; struct { s32 a; } e[1]; } *)v4)->e[v10].a = 0x100;
                } else {
                    ((struct { u8 pad[0x1a8]; struct { s32 a; } e[1]; } *)v4)->e[v10].a = -1;
                }
                v10 = (v10 + 1);
            }
            M(s32, v4, 0x37b8) = 1;
            M(s32, a0, 0x54)++;
        case 1:
            (*(s32 (**)(s32, s32, s32))D_001081AC)(a0, 32, 0x100);
            func_019A7820(a0);
            if (!(M(s32, v4, 0x37b8))) {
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
                M(s32, a0, 0x104) = func_019A8568;
                M(s32, a0, 0x54)++;
                M(s32, a0, 0x4c) = 0;
            }
            break;
        case 2:
            if (((((f32)((*(s32 (**)(void))D_00101970)())) / 32768.0f) < ((((f32)(M(s32, a0, 0x4c))) * 0.01875f) + 0.2f))) {
                func_019A8988(a0);
            }
            if (M(s32, a0, 0x4c) >= 32) {
                M(s32, a0, 0x54)++;
            }
            break;
        case 3:
            func_019A8988(a0);
            if ((*(s32 (**)(s32, s32, s32))D_00108190)(a0, 3, 0)) {
                M(s32, a0, 0x54)++;
                M(s32, a0, 0x4c) = 0;
            }
            break;
        case 4:
            if (M(s32, a0, 0x4c) < 32) {
                if (((((f32)((*(s32 (**)(void))D_00101970)())) / 32768.0f) < ((((f32)(32 - (M(s32, a0, 0x4c)))) * 0.01875f) + 0.2f))) {
                    func_019A8988(a0);
                }
            }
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
        case 5:
            if (M(s32, a0, 0x4c) >= 33) {
                (*(s32 (**)(s32, s32, s32, s32))D_0010805C)(1, 64, a0, 0);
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
            if (*(s32 *)(*(s32 *)D_0010836C) < 101) {
                (*(s32 (**)(s32, s32))D_001081A4)(((u8 *)v20), 1);
                M(f32, a0, 0x8c) = v20[0];
                M(f32, a0, 0x94) = v20[1];
            }
            M(s32, a0, 0xc0) = 1;
            M(f32, a0, 0xc8) = (((f32)(((struct { u8 pad[0x104]; struct { s16 a; u8 p[58]; } e[1]; } *)v8)->e[M(s32, a0, 0x74)].a)) * 0.0001f);
            func_019A3AC0(a0);
            func_019A39E0(a0);
            func_019A7AC0(a0);
        }
        return;
    }
    v10 = 0;
    while (v10 < 4) {
        if (!((((struct { u8 pad[0x1a8]; struct { s32 a; } e[1]; } *)v4)->e[v10].a <= 0) || (((struct { u8 pad[0x1a8]; struct { s32 a; } e[1]; } *)v4)->e[v10].a == 0x100))) {
            ((struct { u8 pad[0x1a8]; struct { s32 a; } e[1]; } *)v4)->e[v10].a--;
        }
        v10 = (v10 + 1);
    }
    func_019A8C90(a0);
    func_019A92F0(a0);
    func_019A9838(a0);
}
