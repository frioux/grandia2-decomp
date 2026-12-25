#include "common.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern u8 D_00100A4C[];
extern u8 D_0010190C[];
extern u8 D_0010805C[];
extern u8 D_001080A8[];
extern u8 D_001080FC[];
extern u8 D_00108114[];
extern u8 D_00108160[];
extern u8 D_00108190[];
extern u8 D_00108224[];
extern u8 D_001082F8[];
extern s32 func_019744D8(s32);
extern s32 func_019746E0(s32);
extern s32 func_01974FE0();
extern s32 func_019751B8(s32);
extern s32 func_01975200(s32);

void func_019747A8(s32 a0) {
    s32 v4;
    s32 v8;
    s32 vC;
    s32 v10;
    s32 v14;
    f32 v18;
    f32 v1C;
    f32 v20;
    v4 = M(s32, a0, 0x118);
    v8 = M(s32, a0, 0x120);
    vC = (s32)((u8 *)&((struct { u8 b[0x254]; } *)(*(s32 *)D_001082F8))[M(s32, a0, 0x58)]);
    switch (M(s32, a0, 0x50)) {
    case 0:
        switch (M(s32, a0, 0x54)) {
        case 0:
            if (!((*(s32 (**)(s32))D_00108160)(a0))) return;
            (*(s32 (**)(s32, s32, s32, s32))D_0010805C)(5, 64, a0, 0);
            M(s32, a0, 0x118) = (*(s32 (**)(s32))D_001080FC)(44);
            v4 = M(s32, a0, 0x118);
            M(s32, v4, 0x10) = 0;
            M(s32, v4, 0x28) = 1;
            M(s32, a0, 0x54)++;
        case 1:
            func_019744D8(a0);
            if (!(M(s32, v4, 0x28))) {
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
            func_019751B8(a0);
            M(s32, a0, 0x104) = func_01974FE0;
            v10 = 0;
            while (v10 < 4) {
                ((struct { u8 pad[24]; struct { s32 a; } e[1]; } *)v4)->e[v10].a = 0;
                v10 = (v10 + 1);
            }
            M(s32, a0, 0x54)++;
        case 1:
        case 2:
            if ((*(s32 (**)(s32, s32, s32))D_00108190)(a0, 3, 0)) {
                M(s32, a0, 0x54)++;
            }
            if (M(s32, a0, 0x54) == 2) {
                v14 = *(s32 *)D_001082F8;
                v18 = *(f32 *)((*(s32 (**)(s32, s32))D_00108114)(*(s32 *)a0, 11));
                v1C = M(f32, (*(s32 (**)(s32, s32))D_00108114)(*(s32 *)a0, 11), 0x8);
                v10 = 0;
                while (v10 < 4) {
                    if (M(s32, v14, 0x48) >= 64) {
                        v20 = ((*(f32 (**)(f32))D_00100A4C)((((v18 - M(f32, v14, 0x80)) * (v18 - M(f32, v14, 0x80))) + ((v1C - M(f32, v14, 0x88)) * (v1C - M(f32, v14, 0x88))))) - M(f32, v14, 0x70));
                        if (0.0f < v20) {
                            ((struct { u8 pad[24]; struct { f32 a; } e[1]; } *)v4)->e[v10].a = (((struct { u8 pad[24]; struct { f32 a; } e[1]; } *)v4)->e[v10].a + 0.5f);
                            if (15.0f < ((struct { u8 pad[24]; struct { f32 a; } e[1]; } *)v4)->e[v10].a) {
                                ((struct { u8 pad[24]; struct { f32 a; } e[1]; } *)v4)->e[v10].a = 15.0f;
                            }
                        } else {
                            ((struct { u8 pad[24]; struct { f32 a; } e[1]; } *)v4)->e[v10].a = (((struct { u8 pad[24]; struct { f32 a; } e[1]; } *)v4)->e[v10].a - 2.0f);
                            if (((struct { u8 pad[24]; struct { f32 a; } e[1]; } *)v4)->e[v10].a < 0.0f) {
                                ((struct { u8 pad[24]; struct { s32 a; } e[1]; } *)v4)->e[v10].a = 0;
                            }
                        }
                        (*(s32 (**)(s32, s32, f32, s32))D_001080A8)(v14, ((s32)((((double)((*(f32 (**)(f32, f32))D_0010190C)((v18 - M(f32, v14, 0x80)), (v1C - M(f32, v14, 0x88))))) * 65536.0) / 6.283184)), ((struct { u8 pad[24]; struct { f32 a; } e[1]; } *)v4)->e[v10].a, 3);
                    }
                    v10 = (v10 + 1);
                    v14 = (v14 + 0x254);
                }
            }
            break;
        case 3:
            M(s32, v4, 0x10) = 3;
            M(s32, a0, 0x54)++;
        case 4:
            if (!(!(M(f32, a0, 0x38) == M(f32, a0, 0x40)) || M(s32, v4, 0x10))) {
                M(s32, a0, 0x28) = M(s32, v8, 0x28);
                M(s32, a0, 0x2c) = M(s32, v8, 0x3c);
                M(s32, a0, 0x30) = M(s32, a0, 0x34) = M(s32, v8, 0x50);
                M(f32, a0, 0x38) = M(f32, a0, 0x40) = 0.0f;
                M(f32, a0, 0x44) = (((f32)((u32)(M(s32, M(s32, a0, 0x28), 0x4)))) - 1.0f);
                M(s32, a0, 0x50)++;
                M(s32, a0, 0x54) = 0;
                M(s32, a0, 0x4c) = 0;
            }
        }
        func_01975200(a0);
        break;
    case 2:
        if (M(s32, a0, 0x4c) >= 4) {
            (*(s32 (**)(s32, s32, s32, s32))D_0010805C)(1, 64, 0, 0);
            (*(s32 (**)(s32))D_00108224)(a0);
            func_019746E0(a0);
        }
        break;
    }
}
