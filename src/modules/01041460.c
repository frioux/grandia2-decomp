#include "common.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

typedef struct { s32 w[3]; } Block12;

extern u8 D_001080F0[];
extern u8 D_001080F4[];
extern u8 D_001080FC[];
extern u8 D_00108168[];
extern u8 D_00108190[];
extern u8 D_0010819C[];
extern u8 D_00108220[];
extern s32 func_01041260(s32);
extern s32 func_010413E0(s32);

void func_01041460(s32 a0) {
    s32 v4;
    s32 v8;
    s32 vC;
    f32 v10;
    v4 = M(s32, a0, 0x118);
    v8 = M(s32, a0, 0x120);
    switch (M(s32, a0, 0x50)) {
    case 0:
        switch (M(s32, a0, 0x54)) {
        case 0:
            if (!((*(s32 (**)(s32))D_00108168)(a0))) return;
            M(s32, a0, 0x118) = (*(s32 (**)(s32))D_001080FC)(12);
            v4 = M(s32, a0, 0x118);
            M(s32, v4, 0x8) = 1;
            M(s32, a0, 0x28) = M(s32, v8, 0x4c);
            M(s32, a0, 0x30) = M(s32, a0, 0x34) = M(s32, v8, 0x84);
            M(f32, a0, 0x38) = M(f32, a0, 0x40) = 0.0f;
            M(f32, a0, 0x44) = (((f32)((u32)(M(s32, M(s32, a0, 0x28), 0x4)))) - 1.0f);
            M(s32, a0, 0x54)++;
        case 1:
            func_01041260(a0);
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
            vC = M(s32, a0, 0x30);
            M(s32, a0, 0x30) = M(s32, v4, 0x4);
            v10 = (*(f32 (**)(s32, s32, s32))D_0010819C)(a0, 3, 0);
            M(s32, a0, 0x30) = vC;
            (*(s32 (**)(s32, s32, f32))D_001080F0)(58, a0, v10);
            M(s32, a0, 0x54)++;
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
                (*(s32 (**)(void))D_001080F4)();
                M(s32, a0, 0x54)++;
            }
            break;
        }
        break;
    case 3:
        break;
    case 4:
        M(s32, a0, 0x28) = M(s32, v8, 0x38);
        M(s32, a0, 0x30) = M(s32, a0, 0x34) = M(s32, v8, 0x70);
        M(f32, a0, 0x38) = M(f32, a0, 0x40) = 0.0f;
        M(f32, a0, 0x44) = (((f32)((u32)(M(s32, M(s32, a0, 0x28), 0x4)))) - 1.0f);
        M(Block12, a0, 140) = M(Block12, a0, 128);
        (*(s32 (**)(s32))D_00108220)(a0);
        func_010413E0(a0);
        break;
    }
}
