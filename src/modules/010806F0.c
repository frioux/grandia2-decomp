#include "common.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

typedef struct { s32 w[3]; } Block12;

extern u8 D_0010805C[];
extern u8 D_001080FC[];
extern u8 D_00108140[];
extern u8 D_00108168[];
extern u8 D_00108190[];
extern u8 D_00108194[];
extern u8 D_001081B4[];
extern u8 D_00108220[];
extern s32 func_01080200(s32);
extern s32 func_01080608(s32);
extern s32 func_01080F00();
extern s32 func_010814D8(s32);
extern s32 func_01081750(s32);
extern s32 func_010822C8(s32);

void func_010806F0(s32 a0) {
    s32 v4;
    s32 v8;
    s32 vC;
    s32 v10;
    v4 = M(s32, a0, 0x118);
    v8 = M(s32, a0, 0x120);
    switch (M(s32, a0, 0x50)) {
    case 0:
        switch (M(s32, a0, 0x54)) {
        case 0:
            if (!((*(s32 (**)(s32))D_00108168)(a0))) return;
            (*(s32 (**)(s32, s32, s32, s32))D_0010805C)(5, 64, a0, 0);
            M(s32, a0, 0x118) = (*(s32 (**)(s32))D_001080FC)(0x2cc);
            v4 = M(s32, a0, 0x118);
            M(s32, v4, 0x24) = 0;
            v10 = (v4 + 232);
            vC = 0;
            while (vC < 12) {
                *(s32 *)v10 = 0;
                vC = (vC + 1);
                v10 = (v10 + 40);
            }
            M(s32, v4, 0x2c8) = 1;
            M(s32, a0, 0x4c) = 0;
            M(s32, a0, 0x54)++;
        case 1:
            (*(s32 (**)(s32))D_00108194)(a0);
            func_01080200(a0);
            if (!(!(M(f32, a0, 0x38) == M(f32, a0, 0x40)) || (M(s32, a0, 0x28) != M(s32, v8, 0x40)))) {
                M(s32, a0, 0x28) = M(s32, v8, 0x44);
                M(s32, a0, 0x30) = M(s32, a0, 0x34) = M(s32, v8, 0x7c);
                M(f32, a0, 0x38) = M(f32, a0, 0x40) = 0.0f;
                M(f32, a0, 0x44) = (((f32)((u32)(M(s32, M(s32, a0, 0x28), 0x4)))) - 1.0f);
            }
            if (M(s32, a0, 0x4c) < 33) {
                (*(s32 (**)(s32, s32, f32))D_001081B4)(0, 7, (1.0f - (((f32)(M(s32, a0, 0x4c))) / 32.0f)));
                (*(s32 (**)(s32, s32, f32))D_001081B4)(a0, 3, 1.0f);
            } else if (!(M(s32, v4, 0x2c8) || (M(s32, a0, 0x28) != M(s32, v8, 0x44)))) {
                M(s32, a0, 0x50)++;
                M(s32, a0, 0x54) = 0;
                (*(s32 (**)(s32, s32))D_00108140)(0x3a2, 0);
                M(s32, a0, 0x4c) = -44;
            }
            break;
        }
        break;
    case 1:
        switch (M(s32, a0, 0x54)) {
        case 0:
            if (M(s32, a0, 0x4c) >= 0) {
                M(s32, a0, 0x28) = *(s32 *)v4;
                M(s32, a0, 0x2c) = 0;
                M(s32, a0, 0x30) = M(s32, a0, 0x34) = M(s32, v4, 0x4);
                M(f32, a0, 0x38) = M(f32, a0, 0x40) = 0.0f;
                M(f32, a0, 0x44) = (((f32)((u32)(M(s32, M(s32, a0, 0x28), 0x4)))) - 1.0f);
                M(f32, a0, 0x40) = M(f32, a0, 0x44);
                M(s32, a0, 0x34) = 0;
                M(s32, a0, 0x54)++;
            }
            break;
        case 1:
            if ((*(s32 (**)(s32, s32, s32))D_00108190)(a0, 3, 0)) {
                func_010814D8(a0);
                M(s32, a0, 0x104) = func_01080F00;
                M(s32, a0, 0x54)++;
            }
            break;
        case 2:
            if ((*(s32 (**)(s32, s32, s32))D_00108190)(a0, 3, 0)) {
                M(s32, v4, 0x24) = 2;
                M(s32, a0, 0x54)++;
            }
            break;
        case 3:
            if (!(M(s32, v4, 0x24))) {
                v10 = (v4 + 232);
                vC = 0;
                while (vC < 12) {
                    if (0.0f < *(f32 *)v10) break;
                    vC = (vC + 1);
                    v10 = (v10 + 40);
                }
                if (vC >= 12) {
                    M(s32, a0, 0x4c) = 0;
                    M(s32, a0, 0x54)++;
                }
            }
            break;
        case 4:
            if (M(s32, a0, 0x4c) < 32) {
                (*(s32 (**)(s32, s32, f32))D_001081B4)(0, 7, (((f32)(M(s32, a0, 0x4c))) / 32.0f));
                (*(s32 (**)(s32, s32, f32))D_001081B4)(a0, 3, 1.0f);
            } else {
                M(s32, a0, 0x104) = 0;
                (*(s32 (**)(s32, s32, f32))D_001081B4)(0, 7, 1.0f);
                M(s32, a0, 0x50)++;
                M(s32, a0, 0x54) = 0;
                M(s32, a0, 0x4c) = 0;
            }
            break;
        }
        break;
    case 2:
        if (M(s32, a0, 0x4c) >= 4) {
            (*(s32 (**)(s32, s32, s32, s32))D_0010805C)(1, 64, 0, 0);
            M(s32, a0, 0x28) = M(s32, v8, 0x38);
            M(s32, a0, 0x30) = M(s32, a0, 0x34) = M(s32, v8, 0x70);
            M(f32, a0, 0x38) = M(f32, a0, 0x40) = 0.0f;
            M(f32, a0, 0x44) = (((f32)((u32)(M(s32, M(s32, a0, 0x28), 0x4)))) - 1.0f);
            M(Block12, a0, 140) = M(Block12, a0, 128);
            (*(s32 (**)(s32))D_00108220)(a0);
            func_01080608(a0);
            return;
        }
        break;
    }
    func_01081750(a0);
    func_010822C8(a0);
}
