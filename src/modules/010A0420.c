#include "common.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern u8 D_0010190C[];
extern u8 D_00108050[];
extern u8 D_00108064[];
extern u8 D_001080AC[];
extern u8 D_00108160[];
extern u8 D_00108190[];
extern u8 D_00108194[];
extern u8 D_00108198[];
extern u8 D_001081A4[];
extern u8 D_001081FC[];
extern u8 D_001082F8[];
extern u8 D_0010836C[];
extern s32 func_010A1060(s32);

void func_010A0420(s32 a0) {
    s32 v4;
    s32 v8;
    s32 vC;
    f32 v10[4];
    v4 = M(s32, a0, 0x120);
    v8 = (s32)((u8 *)&((struct { u8 b[0x254]; } *)(*(s32 *)D_001082F8))[M(s32, a0, 0x58)]);
    switch (M(s32, a0, 0x50)) {
    case 0:
        switch (M(s32, a0, 0x54)) {
        case 0:
            if (!(*(s32 (**)(s32))D_00108160)(a0)) return;
            M(s32, a0, 0x28) = M(s32, v4, 0x2c);
            M(s32, a0, 0x2c) = M(s32, v4, 0x40);
            M(s32, a0, 0x30) = M(s32, a0, 0x34) = M(s32, v4, 0x54);
            M(f32, a0, 0x38) = M(f32, a0, 0x40) = 0.0f;
            M(f32, a0, 0x44) = (((f32)((u32)(M(s32, M(s32, a0, 0x28), 0x4)))) - 1.0f);
            M(s32, a0, 0x54)++;
        case 1:
            if ((*(s32 (**)(s32))D_001080AC)(a0)) {
                M(s32, a0, 0x54)++;
            }
            M(s32, a0, 0x6c)--;
            if (M(s32, a0, 0x6c) <= 0) {
                (*(s32 (**)(s32, f32))D_001081FC)(a0, (((f32)(((struct { u8 pad[0x104]; struct { s16 a; u8 p[58]; } e[1]; } *)v4)->e[M(s32, a0, 0x74)].a)) * 0.0001f));
            }
            goto L356;
        case 2:
            M(s32, a0, 0x60) = ((M(s32, a0, 0x60)) | 1);
            M(s32, a0, 0x28) = M(s32, v4, 0x34);
            M(s32, a0, 0x2c) = M(s32, v4, 0x48);
            M(s32, a0, 0x30) = M(s32, a0, 0x34) = M(s32, v4, 0x5c);
            M(f32, a0, 0x38) = M(f32, a0, 0x40) = 0.0f;
            M(f32, a0, 0x44) = (((f32)((u32)(M(s32, M(s32, a0, 0x28), 0x4)))) - 1.0f);
            M(f32, a0, 0x40) = M(f32, a0, 0x44);
            M(s32, a0, 0x34) = 0;
            M(s32, a0, 0x4c) = 0;
            M(s32, a0, 0x54)++;
        default:
            (*(s32 (**)(s32))D_00108194)(a0);
            if ((*(s32 (**)(s32, s32, s32))D_00108190)(a0, 3, 0)) {
                M(s32, a0, 0x54)++;
                if (M(s32, a0, 0x54) >= 5) {
                    vC = ((struct { u8 pad[252]; struct { s16 a; u8 p[58]; } e[1]; } *)v4)->e[M(s32, a0, 0x74)].a;
                    ((struct { u8 pad[252]; struct { s16 a; u8 p[58]; } e[1]; } *)v4)->e[M(s32, a0, 0x74)].a = ((s32)(-(M(f32, a0, 0x70))));
                    if ((*(s32 (**)(s32))D_00108198)(a0)) {
                        (*(s32 (**)(s32, s32, s32))D_00108064)(a0, v8, ((s32)((((double)(*(f32 (**)(f32, f32))D_0010190C)((M(f32, a0, 0x80) - M(f32, v8, 0x80)), (M(f32, a0, 0x88) - M(f32, v8, 0x88)))) * 65536.0) / 6.283184)));
                    }
                    ((struct { u8 pad[252]; struct { s16 a; u8 p[58]; } e[1]; } *)v4)->e[M(s32, a0, 0x74)].a = vC;
                    M(s32, a0, 0x60) = ((M(s32, a0, 0x60)) & 0xfffffffe);
                    M(s32, a0, 0x50)++;
                    M(s32, a0, 0x54) = 0;
                    M(s32, a0, 0xc0) = 1;
                    M(f32, a0, 0xc8) = (((f32)(((struct { u8 pad[0x104]; struct { s16 a; u8 p[58]; } e[1]; } *)v4)->e[M(s32, a0, 0x74)].a)) * 0.0001f);
                    M(s32, a0, 0x54) = 1;
                    *(s32 *)(M(s32, a0, 0x11c)) = 24;
                    func_010A1060(a0);
                }
            }
            goto L356;
            L356:;
            return;
        }
    case 1:
        if (!(M(s32, a0, 0x54)) || (M(f32, a0, 0x38) == M(f32, a0, 0x40))) {
            if (*(s32 *)(*(s32 *)D_0010836C) < 101) {
                (*(s32 (**)(s32, s32))D_001081A4)(((u8 *)v10), 1);
                M(f32, a0, 0x8c) = v10[0];
                M(f32, a0, 0x94) = v10[1];
            }
            (*(s32 (**)(s32, s32))D_00108050)(a0, 128);
        }
        break;
    }
}
