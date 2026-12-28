#include "common.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern u8 D_00108050[];
extern u8 D_00108054[];
extern u8 D_00108058[];
extern u8 D_0010805C[];
extern u8 D_00108098[];
extern u8 D_001080FC[];
extern u8 D_0010822C[];
extern u8 D_001082F8[];
extern u8 D_00108310[];
extern u8 D_0010833C[];
extern u8 D_0010835C[];
extern s32 func_018B0FE0(s32);
extern s32 func_018B1028(s32);
extern s32 func_018B1A20(s32);
extern s32 func_018B3058();

void func_018B1078(s32 a0) {
    s32 v4;
    s32 v8;
    s32 vC;
    v4 = M(s32, a0, 0x120);
    v8 = M(s32, a0, 0x118);
    switch (M(s32, a0, 0x50)) {
    case 0:
        switch (M(s32, a0, 0x54)) {
        case 0:
            M(s32, a0, 0x4c) = 0;
            if (M(s32, ((*(s32 *)D_001082F8) + 0x950), 0x134) <= 0) {
                M(s32, a0, 0x50) = 2;
                return;
            }
            M(s32, a0, 0x118) = (*(s32 (**)(s32))D_001080FC)(0x288);
            v8 = M(s32, a0, 0x118);
            (*(s32 (**)(s32, s32))D_0010822C)(21, (a0 + 128));
            (*(s32 (**)(s32))D_00108054)(a0);
            (*(s32 (**)(s32, s32, s32, s32))D_0010805C)(2, 64, a0, 0);
            M(s32, a0, 0x54)++;
        case 1:
            func_018B0FE0(a0);
            if (!((M(s32, a0, 0x4c) < 33) || M(s32, v8, 0x284))) {
                M(s32, a0, 0x50)++;
                M(s32, a0, 0x54) = 0;
            }
            break;
        }
        break;
    case 1:
        switch (M(s32, a0, 0x54)) {
        case 0:
            (*(s32 (**)(s32, s32))D_00108098)(((M(s32, a0, 0x250)) & 0xffff), (a0 + 128));
            if ((((M(s32, a0, 0x250)) & 0xffff) < 3)) {
                M(s32, *(s32 *)D_0010835C, 0x4) = ((M(s32, *(s32 *)D_0010835C, 0x4)) + (M(s32, v4, 0xb8)));
            }
            M(s32, a0, 0x250) = 0;
            *(s32 *)(*(s32 *)D_0010835C) = ((*(s32 *)(*(s32 *)D_0010835C)) + (M(s32, v4, 0xac)));
            M(s32, *(s32 *)D_0010835C, 0x8) = ((M(s32, *(s32 *)D_0010835C, 0x8)) + (M(s32, v4, 0xb0)));
            M(s32, *(s32 *)D_0010835C, 0xc) = ((M(s32, *(s32 *)D_0010835C, 0xc)) + (M(s32, v4, 0xb4)));
            func_018B1A20(a0);
            M(f32, v8, 0x280) = 1.0f;
            M(s32, a0, 0x100) = func_018B3058;
            M(s32, a0, 0x4c) = 0;
            M(s32, a0, 0x54)++;
        case 1:
            if (!((M(s32, a0, 0x4c) < 17) || !(0.0f < M(f32, v8, 0x280)))) {
                M(f32, v8, 0x280) = (M(f32, v8, 0x280) - 0.015625f);
                if (M(f32, v8, 0x280) <= 0.0f) {
                    M(s32, a0, 0x100) = 0;
                    M(s32, a0, 0x4c) = 0;
                    M(s32, a0, 0x54)++;
                }
            }
            if (M(s32, a0, 0x4c) == 32) {
                (*(s32 (**)(s32))D_00108058)(*(s32 *)a0);
            }
            vC = 0;
            while (vC < 8) {
                ((struct { u8 pad[0x1a0]; struct { f32 a; u8 p[8]; } e[1]; } *)v8)->e[vC].a = (((struct { u8 pad[0x1a0]; struct { f32 a; u8 p[8]; } e[1]; } *)v8)->e[vC].a + ((struct { u8 pad[0x200]; struct { f32 a; u8 p[8]; } e[1]; } *)v8)->e[vC].a);
                ((struct { u8 pad[0x1a4]; struct { f32 a; u8 p[8]; } e[1]; } *)v8)->e[vC].a = (((struct { u8 pad[0x1a4]; struct { f32 a; u8 p[8]; } e[1]; } *)v8)->e[vC].a + ((struct { u8 pad[0x204]; struct { f32 a; u8 p[8]; } e[1]; } *)v8)->e[vC].a);
                ((struct { u8 pad[0x1a8]; struct { f32 a; u8 p[8]; } e[1]; } *)v8)->e[vC].a = (((struct { u8 pad[0x1a8]; struct { f32 a; u8 p[8]; } e[1]; } *)v8)->e[vC].a + ((struct { u8 pad[0x208]; struct { f32 a; u8 p[8]; } e[1]; } *)v8)->e[vC].a);
                ((struct { u8 pad[0x204]; struct { f32 a; u8 p[8]; } e[1]; } *)v8)->e[vC].a = (((struct { u8 pad[0x204]; struct { f32 a; u8 p[8]; } e[1]; } *)v8)->e[vC].a - 0.5f);
                if (!(!(((struct { u8 pad[0x204]; struct { f32 a; u8 p[8]; } e[1]; } *)v8)->e[vC].a < 0.0f) || !(((struct { u8 pad[0x1a4]; struct { f32 a; u8 p[8]; } e[1]; } *)v8)->e[vC].a <= 1e+01f))) {
                    ((struct { u8 pad[0x204]; struct { f32 a; u8 p[8]; } e[1]; } *)v8)->e[vC].a = (((struct { u8 pad[0x204]; struct { f32 a; u8 p[8]; } e[1]; } *)v8)->e[vC].a * -0.5f);
                    ((struct { u8 pad[0x200]; struct { f32 a; u8 p[8]; } e[1]; } *)v8)->e[vC].a = (((struct { u8 pad[0x200]; struct { f32 a; u8 p[8]; } e[1]; } *)v8)->e[vC].a * 0.7f);
                    ((struct { u8 pad[0x208]; struct { f32 a; u8 p[8]; } e[1]; } *)v8)->e[vC].a = (((struct { u8 pad[0x208]; struct { f32 a; u8 p[8]; } e[1]; } *)v8)->e[vC].a * 0.7f);
                    if (((struct { u8 pad[0x204]; struct { f32 a; u8 p[8]; } e[1]; } *)v8)->e[vC].a < 2.0f) {
                        ((struct { u8 pad[0x200]; struct { f32 a; u8 p[8]; } e[1]; } *)v8)->e[vC].a = ((struct { u8 pad[0x204]; struct { f32 a; u8 p[8]; } e[1]; } *)v8)->e[vC].a = ((struct { u8 pad[0x208]; struct { f32 a; u8 p[8]; } e[1]; } *)v8)->e[vC].a = 0.0f;
                    }
                } else {
                    ((struct { u8 pad[20]; struct { s32 a; u8 p[48]; } e[1]; } *)v8)->e[vC].a = ((((struct { u8 pad[20]; struct { s32 a; u8 p[48]; } e[1]; } *)v8)->e[vC].a) + (((struct { u8 pad[0x260]; struct { s32 a; } e[1]; } *)v8)->e[vC].a));
                }
                vC = (vC + 1);
            }
            break;
        case 2:
            if (M(s32, a0, 0x4c) >= 4) {
                if (!((*(s32 *)(*(s32 *)D_00108310) <= 0) || (*(s32 *)(*(s32 *)D_0010833C) != 12))) {
                    (*(s32 (**)(s32, s32, s32, s32))D_0010805C)(1, 128, 0, 0);
                }
                (*(s32 (**)(s32, s32))D_00108050)(a0, 1);
                func_018B1028(a0);
                return;
            }
            break;
        }
        break;
    case 2:
        if (M(s32, a0, 0x4c) >= 32) {
            (*(s32 (**)(s32, s32))D_00108098)(((M(s32, a0, 0x250)) & 0xffff), (a0 + 128));
            if ((((M(s32, a0, 0x250)) & 0xffff) < 3)) {
                M(s32, *(s32 *)D_0010835C, 0x4) = ((M(s32, *(s32 *)D_0010835C, 0x4)) + (M(s32, v4, 0xb8)));
            }
            M(s32, a0, 0x250) = 0;
            *(s32 *)(*(s32 *)D_0010835C) = ((*(s32 *)(*(s32 *)D_0010835C)) + (M(s32, v4, 0xac)));
            M(s32, *(s32 *)D_0010835C, 0x8) = ((M(s32, *(s32 *)D_0010835C, 0x8)) + (M(s32, v4, 0xb0)));
            M(s32, *(s32 *)D_0010835C, 0xc) = ((M(s32, *(s32 *)D_0010835C, 0xc)) + (M(s32, v4, 0xb4)));
            (*(s32 (**)(s32, s32))D_00108050)(a0, 1);
        }
        break;
    }
}
