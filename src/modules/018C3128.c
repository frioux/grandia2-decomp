#include "common.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

typedef struct { s32 w[3]; } Block12;

extern u8 D_0010190C[];
extern u8 D_00108064[];
extern u8 D_001080A4[];
extern u8 D_00108190[];
extern u8 D_00108194[];
extern u8 D_00108198[];
extern u8 D_001081FC[];
extern u8 D_001082F8[];
extern u8 D_0010833C[];
extern s32 func_018C2AC0(s32);
extern s32 func_018C2E48(s32);

void func_018C3128(s32 a0) {
    s32 v4;
    s32 v8;
    s32 vC;
    v4 = (s32)((u8 *)&((struct { u8 b[0x254]; } *)(*(s32 *)D_001082F8))[*(s32 *)(M(s32, a0, 0x11c))]);
    v8 = (s32)((u8 *)&((struct { u8 b[0x254]; } *)(*(s32 *)D_001082F8))[M(s32, v4, 0x58)]);
    M(Block12, v4, 140) = M(Block12, v4, 128);
    M(Block12, v4, 128) = M(Block12, a0, 128);
    switch (M(s32, a0, 0x50)) {
    case 0:
        switch (M(s32, a0, 0x54)) {
        case 0:
            if (!(func_018C2AC0(a0))) break;
            vC = M(s32, a0, 0x120);
            M(s32, a0, 0x28) = M(s32, vC, 0x2c);
            M(s32, a0, 0x2c) = M(s32, vC, 0x40);
            M(s32, a0, 0x30) = M(s32, a0, 0x34) = M(s32, vC, 0x54);
            M(f32, a0, 0x38) = M(f32, a0, 0x40) = 0.0f;
            M(f32, a0, 0x44) = (((f32)((u32)(M(s32, M(s32, a0, 0x28), 0x4)))) - 1.0f);
            M(s32, a0, 0x54)++;
        case 1:
            vC = (s32)((u8 *)&((struct { u8 pad[220]; struct { u8 b[60]; } e[1]; } *)(M(s32, v4, 0x120)))->e[M(s32, v4, 0x74)]);
            if ((*(s32 (**)(s32, s32, f32, f32, s32))D_001080A4)(a0, (v8 + 128), ((((f32)(M(s32, a0, 0x15c))) * 9.6f) * (*(s32 *)(*(s32 *)D_0010833C) == 12 ? M(f32, a0, 0x24c) : 0.01f)), ((M(f32, a0, 0x70) + M(f32, v8, 0x70)) + ((f32)(M(s16, vC, 0x20)))), 3)) {
                M(s32, a0, 0x54)++;
            }
            M(s32, v4, 0xa8) = M(s32, a0, 0xa8);
            M(s32, v4, 0x6c)--;
            if (M(s32, v4, 0x6c) <= 0) {
                vC = M(s32, v4, 0x120);
                (*(s32 (**)(s32, f32))D_001081FC)(v4, (((f32)(((struct { u8 pad[0x104]; struct { s16 a; u8 p[58]; } e[1]; } *)vC)->e[M(s32, v4, 0x74)].a)) * 0.0001f));
                func_018C2E48(a0);
            }
            break;
        case 2:
            vC = M(s32, v4, 0x120);
            M(s32, a0, 0x28) = M(s32, vC, 0x34);
            M(s32, a0, 0x2c) = M(s32, vC, 0x48);
            M(s32, a0, 0x30) = M(s32, a0, 0x34) = M(s32, vC, 0x5c);
            M(f32, a0, 0x38) = M(f32, a0, 0x40) = 0.0f;
            M(f32, a0, 0x44) = (((f32)((u32)(M(s32, M(s32, a0, 0x28), 0x4)))) - 1.0f);
            M(s32, v4, 0x60) = ((M(s32, v4, 0x60)) | 1);
            M(f32, a0, 0x40) = M(f32, a0, 0x44);
            M(s32, a0, 0x34) = 0;
            M(s32, a0, 0x54)++;
        case 3:
            (*(s32 (**)(s32))D_00108194)(v4);
            M(s32, a0, 0xa8) = M(s32, v4, 0xa8);
            if ((*(s32 (**)(s32, s32, s32))D_00108190)(a0, 1, 0)) {
                if ((*(s32 (**)(s32))D_00108198)(v4)) {
                    (*(s32 (**)(s32, s32, s32))D_00108064)(v4, v8, ((s32)((((double)((*(f32 (**)(f32, f32))D_0010190C)((M(f32, a0, 0x80) - M(f32, v8, 0x80)), (M(f32, a0, 0x88) - M(f32, v8, 0x88))))) * 65536.0) / 6.283184)));
                }
                M(s32, v4, 0x60) = ((M(s32, v4, 0x60)) & 0xfffffffe);
                M(s32, a0, 0x50)++;
                M(s32, a0, 0x54) = 0;
                vC = M(s32, v4, 0x120);
                M(s32, v4, 0xc0) = 1;
                M(f32, v4, 0xc8) = (((f32)(((struct { u8 pad[0x104]; struct { s16 a; u8 p[58]; } e[1]; } *)vC)->e[M(s32, v4, 0x74)].a)) * 0.0001f);
                M(s32, a0, 0x54) = 1;
            }
            break;
        }
        break;
    case 1:
        if (!(M(s32, a0, 0x54)) || (M(f32, a0, 0x38) == M(f32, a0, 0x40))) {
            func_018C2E48(a0);
        }
        break;
    }
    M(Block12, v4, 128) = M(Block12, v4, 140);
}
