#include "common.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

typedef struct { s32 w[3]; } Block12;

extern u8 D_0010190C[];
extern u8 D_00102240[];
extern u8 D_0010805C[];
extern u8 D_0010806C[];
extern u8 D_001080A4[];
extern u8 D_001080FC[];
extern u8 D_00108140[];
extern u8 D_00108160[];
extern u8 D_00108190[];
extern u8 D_00108194[];
extern u8 D_0010819C[];
extern u8 D_001081A0[];
extern u8 D_00108214[];
extern u8 D_00108224[];
extern u8 D_001082F8[];
extern u8 D_0010833C[];
extern s32 func_011B3698(s32);
extern s32 func_011B3938(s32);
extern s32 func_011B4638();
extern s32 func_011B4970(s32);
extern s32 func_011B4EF0(s32);
extern s32 func_011B5078(s32);
extern s32 func_011B52B8(s32);

void func_011B39D0(s32 a0) {
    s32 v4;
    s32 v8;
    s32 vC;
    s32 v10;
    s32 v14;
    v4 = M(s32, a0, 0x118);
    v8 = M(s32, a0, 0x120);
    vC = (s32)((u8 *)&((struct { u8 b[0x254]; } *)(*(s32 *)D_001082F8))[M(s32, a0, 0x58)]);
    switch (M(s32, a0, 0x50)) {
    case 0:
        switch (M(s32, a0, 0x54)) {
        case 0:
            if (!(*(s32 (**)(s32))D_00108160)(a0)) return;
            M(s32, a0, 0x118) = (*(s32 (**)(s32))D_001080FC)(0xab4);
            v4 = M(s32, a0, 0x118);
            v10 = (v4 + 12);
            v14 = 0;
            while (v14 < 32) {
                *(s32 *)v10 = 0;
                v14 = (v14 + 1);
                v10 = (v10 + 64);
            }
            v14 = (v4 + 0x80c);
            v10 = 0;
            while (v10 < 24) {
                *(s32 *)v14 = -1;
                v10 = (v10 + 1);
                v14 = (v14 + 28);
            }
            M(s32, v4, 0xaac) = 1;
            M(s32, a0, 0x4c) = 0;
            M(s32, a0, 0x54)++;
        case 1:
            func_011B3698(a0);
            (*(s32 (**)(s32))D_00108194)(a0);
            if (!(M(s32, v4, 0xaac))) {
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
            M(s32, a0, 0xa8) = ((s32)((((double)(*(f32 (**)(f32, f32))D_0010190C)((M(f32, vC, 0x80) - M(f32, a0, 0x80)), (M(f32, vC, 0x88) - M(f32, a0, 0x88)))) * 65536.0) / 6.283184));
            M(s32, a0, 0x54)++;
        case 1:
            if ((*(s32 (**)(s32, s32, s32))D_00108190)(a0, 3, 0)) {
                M(f32, a0, 0x40) = M(f32, a0, 0x44) = M(f32, a0, 0x38);
                M(s32, a0, 0x30) = M(s32, a0, 0x34) = 0;
                M(s32, a0, 0x4c) = 0;
                M(Block12, a0, 140) = M(Block12, a0, 128);
                M(Block12, a0, 128) = M(Block12, vC, 128);
                M(s32, a0, 0x54)++;
            }
            break;
        case 2:
            if (M(s32, a0, 0x4c) >= 129) {
                M(s32, a0, 0x50)++;
                M(s32, a0, 0x54) = 0;
            }
            break;
        }
        break;
    case 2:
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
                M(s32, v4, 0xab0) = (*(s32 (**)(s32, s32))D_00108140)(0x5e4, (a0 + 128));
                (*(s32 (**)(s32, f32, f32, f32, f32, s32))D_00108214)(30, 3e+01f, 0.0f, 2e+01f, 0.0f, 0);
                M(s32, a0, 0x104) = func_011B4638;
                v14 = 0;
                while (v14 < 32) {
                    func_011B4970(a0);
                    v14 = (v14 + 1);
                }
                func_011B5078(a0);
                func_011B5078(a0);
                func_011B5078(a0);
                M(s32, a0, 0x54)++;
                M(s32, a0, 0x4c) = 0;
            }
            break;
        case 2:
            if (M(s32, a0, 0x4c) < 8) {
                func_011B5078(a0);
                func_011B5078(a0);
                func_011B5078(a0);
            } else if (M(s32, a0, 0x4c) == 60) {
                (*(s32 (**)(s32))D_00102240)(M(s32, v4, 0xab0));
            }
            if ((*(s32 (**)(s32, s32, s32))D_00108190)(a0, 1, 0)) {
                (*(s32 (**)(s32, s32))D_0010806C)(a0, 0);
            }
            if (M(f32, a0, 0x38) == M(f32, a0, 0x40)) {
                M(s32, a0, 0x50)++;
                M(s32, a0, 0x54) = 0;
            }
            break;
        }
        break;
    case 3:
        switch (M(s32, a0, 0x54)) {
        case 0:
            M(s32, a0, 0x28) = M(s32, v8, 0x2c);
            M(s32, a0, 0x2c) = M(s32, v8, 0x40);
            M(s32, a0, 0x30) = M(s32, a0, 0x34) = M(s32, v8, 0x54);
            M(f32, a0, 0x38) = M(f32, a0, 0x40) = 0.0f;
            M(f32, a0, 0x44) = (((f32)((u32)(M(s32, M(s32, a0, 0x28), 0x4)))) - 1.0f);
            M(s32, a0, 0xa8) = ((s32)((((double)(*(f32 (**)(f32, f32))D_0010190C)((M(f32, a0, 0x8c) - M(f32, a0, 0x80)), (M(f32, a0, 0x94) - M(f32, a0, 0x88)))) * 65536.0) / 6.283184));
            (*(s32 (**)(s32, f32))D_001081A0)(a0, (*(f32 (**)(s32, s32, s32))D_0010819C)(a0, 3, 0));
            M(s32, a0, 0x54)++;
        case 1:
            if ((*(s32 (**)(s32, s32, f32, f32, s32))D_001080A4)(a0, (a0 + 140), (((((f32)(M(s32, a0, 0x15c))) * 9.6f) * (*(s32 *)(*(s32 *)D_0010833C) == 12 ? M(f32, a0, 0x24c) : 0.01f)) * 2.0f), 5e+01f, 0)) {
                M(s32, a0, 0x30) = M(s32, a0, 0x34) = 0;
                M(f32, a0, 0x40) = M(f32, a0, 0x44) = (((f32)((u32)(M(s32, M(s32, a0, 0x28), 0x4)))) - 1.0f);
                M(s32, a0, 0x54)++;
            }
            break;
        case 2:
            if (M(f32, a0, 0x38) == M(f32, a0, 0x40)) {
                (*(s32 (**)(s32, s32, s32, s32))D_0010805C)(1, 64, 0, 0);
                M(s32, a0, 0x28) = M(s32, v8, 0x28);
                M(s32, a0, 0x2c) = M(s32, v8, 0x3c);
                M(s32, a0, 0x30) = M(s32, a0, 0x34) = M(s32, v8, 0x50);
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
    case 4:
        if (M(s32, a0, 0x4c) >= 4) {
            (*(s32 (**)(s32))D_00108224)(a0);
            func_011B3938(a0);
        }
        return;
    }
    func_011B4EF0(a0);
    func_011B52B8(a0);
}
