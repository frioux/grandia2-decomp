#include "common.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern u8 D_00100598[];
extern u8 D_00100A44[];
extern u8 D_001082F8[];

void func_012F1938(s32 a0, s32 a1) {
    s32 v8;
    s32 vC;
    s32 v10;
    f32 v14;
    s32 v18;
    if (!(M(s32, a1, 0x8))) {
        v8 = M(s32, a1, 0xc);
        vC = M(s32, v8, 0x118);
        v10 = (s32)((u8 *)&((struct { u8 b[0x254]; } *)(*(s32 *)D_001082F8))[M(s32, v8, 0x58)]);
        v18 = ((M(s32, v8, 0xa8)) & 0xffff);
        v14 = (M(f32, vC, 0x138) * 0.4f);
        if (((v18 >= 0x4001) && (0xc000 >= v18))) {
            M(f32, a0, 0x58) = (M(f32, vC, 0x138) * 2.0f);
        } else {
            M(f32, a0, 0x58) = (M(f32, vC, 0x138) * 1.4f);
        }
        M(f32, a0, 0x34) = (M(f32, v10, 0x80) + ((*(f32 (**)(s32))D_00100A44)(M(s32, v8, 0xa8)) * v14));
        M(f32, a0, 0x38) = 1e+02f;
        M(f32, a0, 0x3c) = (M(f32, v10, 0x88) + ((*(f32 (**)(s32))D_00100598)(M(s32, v8, 0xa8)) * v14));
        M(s32, a0, 0x54) = 0;
        M(s32, a1, 0x8)++;
    }
}
