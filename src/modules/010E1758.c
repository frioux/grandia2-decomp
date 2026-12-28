#include "common.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

typedef struct { s32 w[3]; } Block12;

extern u8 D_0010805C[];
extern u8 D_0010806C[];
extern u8 D_00108080[];
extern u8 D_001080A4[];
extern u8 D_001080FC[];
extern u8 D_00108160[];
extern u8 D_00108190[];
extern u8 D_00108194[];
extern u8 D_0010819C[];
extern u8 D_001081A0[];
extern u8 D_001081A4[];
extern u8 D_00108224[];
extern u8 D_001082F8[];
extern u8 D_00108338[];
extern u8 D_0010836C[];
extern s32 func_010E1E48(s32);
extern s32 func_010E2000(s32);
extern s32 func_010E2080();
extern s32 func_010E23B8();

void func_010E1758(s32 a0) {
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
            if (!(*(s32 (**)(s32))D_00108160)(a0)) return;
            M(s32, a0, 0x118) = (*(s32 (**)(s32))D_001080FC)(12);
            v4 = M(s32, a0, 0x118);
            M(s32, v4, 0x8) = 1;
            (*(s32 (**)(s32, s32, s32, s32))D_0010805C)(0, 64, a0, func_010E23B8);
            M(s32, a0, 0x54)++;
        case 1:
            func_010E1E48(a0);
            (*(s32 (**)(s32))D_00108194)(a0);
            if (!(M(s32, v4, 0x8))) {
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
            (*(s32 (**)(s32, f32))D_001081A0)(a0, (*(f32 (**)(s32, s32, s32))D_0010819C)(a0, 3, 0));
            M(Block12, a0, 140) = M(Block12, a0, 128);
            M(s32, a0, 0x54)++;
        case 1:
            if ((*(s32 (**)(s32, s32, f32, f32, s32))D_001080A4)(a0, (vC + 128), 1e+01f, 0.0f, 0)) {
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
            if ((*(s32 (**)(s32, s32, s32))D_00108190)(a0, 1, 0)) {
                (*(s32 (**)(s32, s32))D_0010806C)(a0, func_010E2080);
                (*(s32 (**)(s32, f32, f32, s32))D_00108080)(128, M(f32, a0, 0x80), M(f32, a0, 0x88), 0);
            }
            if (M(f32, a0, 0x38) == M(f32, a0, 0x40)) {
                M(s32, a0, 0x50)++;
                M(s32, a0, 0x54) = 0;
            }
            break;
        }
        break;
    case 3:
        v14 = ((*(s32 *)D_001082F8) + 0x199c);
        v10 = 0x800;
        while (v10) {
            if (!(!((*(s32 *)(*(s32 *)D_00108338)) & v10) || (M(s32, v14, 0x48) != 127))) break;
            v10 = ((u32)v10 >> 1);
            v14 = (v14 - 0x254);
        }
        if (!v10) {
            M(s32, a0, 0x50)++;
            M(s32, a0, 0x54) = 0;
        }
        break;
    case 4:
        (*(s32 (**)(s32, s32, s32, s32))D_0010805C)(1, 64, 0, 0);
        M(s32, a0, 0x28) = M(s32, v8, 0x2c);
        M(s32, a0, 0x2c) = M(s32, v8, 0x40);
        M(s32, a0, 0x30) = M(s32, a0, 0x34) = M(s32, v8, 0x54);
        M(f32, a0, 0x38) = M(f32, a0, 0x40) = 0.0f;
        M(f32, a0, 0x44) = (((f32)((u32)(M(s32, M(s32, a0, 0x28), 0x4)))) - 1.0f);
        if (*(s32 *)(*(s32 *)D_0010836C) < 101) {
            (*(s32 (**)(s32, s32))D_001081A4)(((u8 *)v20), 1);
            M(f32, a0, 0x8c) = v20[0];
            M(f32, a0, 0x94) = v20[1];
        }
        (*(s32 (**)(s32))D_00108224)(a0);
        func_010E2000(a0);
        break;
    }
}
