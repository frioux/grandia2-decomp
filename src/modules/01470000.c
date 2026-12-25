#include "common.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern u8 D_00101970[];
extern u8 D_001080FC[];
extern u8 D_001082F8[];
extern u8 D_00108338[];
extern s32 func_01470578();

s32 func_01470000(s32 a0) {
    s32 v4;
    s32 v8;
    s32 vC;
    s32 v10;
    f32 v14;
    f32 v18;
    f32 v1C;
    f32 v20;
    M(s32, a0, 0x14) = (*(s32 (**)(s32))D_001080FC)(48);
    v4 = M(s32, a0, 0x14);
    goto L134;
    v10 = 0;
    vC = *(s32 *)(*(s32 *)D_00108338);
    while (vC > 0) {
        if (vC & 1) {
            if (!v10) {
                v14 = v18 = M(f32, v8, 0x80);
                v1C = v20 = M(f32, v8, 0x88);
                v10 = (v10 + 1);
            } else {
                if (M(f32, v8, 0x80) < v14) {
                    v14 = M(f32, v8, 0x80);
                } else if (M(f32, v8, 0x80) > v18) {
                    v18 = M(f32, v8, 0x80);
                }
                if (M(f32, v8, 0x88) < v1C) {
                    v1C = M(f32, v8, 0x88);
                } else if (M(f32, v8, 0x88) > v20) {
                    v20 = M(f32, v8, 0x88);
                }
            }
        }
        vC = (vC >> 1);
        v8 = (v8 + 0x254);
    }
    M(f32, v4, 0x14) = ((v14 + v18) * 0.5f);
    M(f32, v4, 0x18) = ((v1C + v20) * 0.5f);
    goto L140;
    v8 = (s32)((u8 *)&((struct { u8 b[0x254]; } *)(*(s32 *)D_001082F8))[M(s32, M(s32, a0, 0x18), 0x58)]);
    M(f32, v4, 0x14) = M(f32, v8, 0x80);
    M(f32, v4, 0x18) = M(f32, v8, 0x88);
    goto L140;
    L134:;
    M(s32, v4, 0x14) = 0;
    M(s32, v4, 0x18) = 0;
    goto L140;
    L140:;
    M(s32, v4, 0x1c) = (((s32)((((f32)((*(s32 (**)(void))D_00101970)())) / 32768.0f) * 16384.0f)) + 0x6000);
    M(s32, v4, 0xc) = 0;
    M(s32, v4, 0x10) = 0;
    M(s32, v4, 0x20) = 0;
    M(s32, v4, 0x24) = 0;
    M(f32, v4, 0x28) = 3e+03f;
    M(f32, v4, 0x2c) = 2e+03f;
    return func_01470578;
}
