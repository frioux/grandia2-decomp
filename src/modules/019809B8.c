#include "common.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

typedef struct { s32 w[3]; } Block12;

extern u8 D_0010190C[];
extern u8 D_00108050[];
extern u8 D_00108064[];
extern u8 D_00108160[];
extern u8 D_00108190[];
extern u8 D_001082F8[];
extern u8 D_00108368[];
extern s32 func_01980EF8(s32, s32);

void func_019809B8(s32 a0) {
    s32 v4;
    s32 v8;
    s32 vC;
    v4 = M(s32, a0, 0x120);
    switch (M(s32, a0, 0x50)) {
    case 0:
        switch (M(s32, a0, 0x54)) {
        case 0:
            if (!((*(s32 (**)(s32))D_00108160)(a0))) return;
            M(s32, a0, 0x60) = ((M(s32, a0, 0x60)) | 1);
            M(s32, a0, 0x28) = M(s32, v4, 0x34);
            M(s32, a0, 0x2c) = M(s32, v4, 0x48);
            M(s32, a0, 0x30) = M(s32, a0, 0x34) = M(s32, v4, 0x5c);
            M(f32, a0, 0x38) = M(f32, a0, 0x40) = 0.0f;
            M(f32, a0, 0x44) = (((f32)((u32)(M(s32, M(s32, a0, 0x28), 0x4)))) - 1.0f);
            M(f32, a0, 0x40) = M(f32, a0, 0x44);
            M(s32, a0, 0x34) = 0;
            M(s32, a0, 0x54)++;
        case 1:
            if ((*(s32 (**)(s32, s32, s32))D_00108190)(a0, 1, 0)) {
                if (*(s32 *)(*(s32 *)D_00108368) == 128) {
                    v8 = *(s32 *)D_001082F8;
                    vC = 0;
                    for (; vC < 4; vC = (vC + 1), v8 = (v8 + 0x254)) {
                        if (M(s32, v8, 0x48) < 64) continue;
                        if (func_01980EF8(a0, v8)) {
                            (*(s32 (**)(s32, s32, s32))D_00108064)(a0, v8, ((s32)((((double)((*(f32 (**)(f32, f32))D_0010190C)((M(f32, a0, 0x80) - M(f32, v8, 0x80)), (M(f32, a0, 0x88) - M(f32, v8, 0x88))))) * 65536.0) / 6.283184)));
                        }
                    }
                    if (M(s32, a0, 0x58) >= 4) {
                        while (vC < 12) {
                            if (((M(s32, v8, 0x48) < 64) || (vC == *(s32 *)a0))) {
                            } else if (func_01980EF8(a0, v8)) {
                                (*(s32 (**)(s32, s32, s32))D_00108064)(a0, v8, ((s32)((((double)((*(f32 (**)(f32, f32))D_0010190C)((M(f32, a0, 0x80) - M(f32, v8, 0x80)), (M(f32, a0, 0x88) - M(f32, v8, 0x88))))) * 65536.0) / 6.283184)));
                            }
                            vC = (vC + 1);
                            v8 = (v8 + 0x254);
                        }
                    }
                }
                M(s32, a0, 0x60) = ((M(s32, a0, 0x60)) & 0xfffffffe);
                M(s32, a0, 0x50)++;
                M(s32, a0, 0x54) = 0;
                M(s32, a0, 0xc0) = 1;
                M(f32, a0, 0xc8) = (((f32)(((struct { u8 pad[0x104]; struct { s16 a; u8 p[58]; } e[1]; } *)v4)->e[M(s32, a0, 0x74)].a)) * 0.0001f);
                M(s32, a0, 0x54) = 1;
            }
            break;
        }
        break;
    case 1:
        if (!(M(s32, a0, 0x54)) || (M(f32, a0, 0x38) == M(f32, a0, 0x40))) {
            M(Block12, a0, 140) = M(Block12, a0, 128);
            (*(s32 (**)(s32, s32))D_00108050)(a0, 128);
        }
        break;
    }
}
