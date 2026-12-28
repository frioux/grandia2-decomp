#include "common.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern u8 D_0010190C[];
extern u8 D_00102240[];
extern u8 D_0010805C[];
extern u8 D_001080FC[];
extern u8 D_00108140[];
extern u8 D_00108160[];
extern u8 D_00108190[];
extern u8 D_00108194[];
extern u8 D_001081A4[];
extern u8 D_00108224[];
extern u8 D_001082F8[];
extern u8 D_00108338[];
extern u8 D_0010836C[];
extern s32 func_011C1970(s32);
extern s32 func_011C1F58(s32);
extern s32 func_011C20A0(s32, s32);
extern s32 func_011C2BC8(s32, s32);
extern s32 func_011C3D08();
extern s32 func_011C4E28();
extern s32 func_011C4EF8();

void func_011C24D8(s32 a0) {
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
                M(s32, a0, 0x118) = (*(s32 (**)(s32))D_001080FC)(0x323c);
                v4 = M(s32, a0, 0x118);
                M(s32, v4, 0x148) = 0;
                M(s32, v4, 0x14c) = M(s32, a0, 0x58);
                M(s32, v4, 0x150) = *(s32 *)(*(s32 *)D_00108338);
                M(f32, v4, 0x154) = ((f32)(M(s16, v8, 0x178)));
                M(s32, v4, 0x158) = -1;
                M(s32, v4, 0x15c) = -1;
                (*(s32 (**)(s32, s32, s32, s32))D_0010805C)(0, 64, a0, func_011C4E28);
                *(s32 *)v4 = 1;
                M(s32, a0, 0x54)++;
            }
        case 1:
            (*(s32 (**)(s32))D_00108194)(a0);
            func_011C1970(a0);
            if (!(*(s32 *)v4)) {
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
            M(s32, a0, 0x28) = M(s32, v4, 0x4);
            M(s32, a0, 0x2c) = 0;
            M(s32, a0, 0x30) = M(s32, a0, 0x34) = M(s32, v4, 0x8);
            M(f32, a0, 0x38) = M(f32, a0, 0x40) = 0.0f;
            M(f32, a0, 0x44) = (((f32)((u32)(M(s32, M(s32, a0, 0x28), 0x4)))) - 1.0f);
            M(f32, a0, 0x40) = M(f32, a0, 0x44);
            M(s32, a0, 0x34) = 0;
            M(s32, a0, 0x54)++;
        case 1:
            if ((*(s32 (**)(s32, s32, s32))D_00108190)(a0, 3, 0)) {
                func_011C20A0(a0, v4);
                M(s32, a0, 0x104) = func_011C3D08;
                (*(s32 (**)(s32, s32, s32, s32))D_0010805C)(0, 64, a0, func_011C4EF8);
                M(s32, v4, 0x160)++;
                M(s32, v4, 0x158) = (*(s32 (**)(s32, s32))D_00108140)(0x7cb, (v4 + 0x168));
                M(s32, a0, 0x4c) = 0;
                M(s32, a0, 0x54)++;
            }
            break;
        case 2:
            if ((*(s32 (**)(s32, s32, s32))D_00108190)(a0, 3, 0)) {
                M(s32, a0, 0x3c) = 0;
                M(s32, v4, 0x164) = 0;
                M(s32, v4, 0x160)++;
                if (M(s32, v4, 0x158) != -1) {
                    (*(s32 (**)(s32))D_00102240)(M(s32, v4, 0x158));
                }
            }
            func_011C2BC8(a0, v4);
            break;
        case 3:
            M(f32, a0, 0x3c) = 0.5f;
            M(s32, a0, 0x104) = 0;
            (*(s32 (**)(s32, s32, s32, s32))D_0010805C)(1, 64, 0, 0);
            M(s32, a0, 0x4c) = 0;
            M(s32, a0, 0x50)++;
            M(s32, a0, 0x54) = 0;
            break;
        }
        break;
    case 2:
        if (!((M(s32, a0, 0x4c) < 4) || !(M(f32, a0, 0x38) == M(f32, a0, 0x44)))) {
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
            func_011C1F58(a0);
            break;
        }
        break;
    }
}
