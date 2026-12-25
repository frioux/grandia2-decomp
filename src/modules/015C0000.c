#include "common.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern u8 D_00101970[];
extern u8 D_001080FC[];
extern u8 D_001082F8[];
extern u8 D_00108338[];
extern s32 func_015C05E0();

s32 func_015C0000(s32 a0) {
    s32 v4;
    s32 v8;
    s32 padC;
    s32 v10;
    s32 v14;
    f32 v18;
    f32 v1C;
    f32 v20;
    f32 v24;
    M(s32, a0, 0x14) = (*(s32 (**)(s32))D_001080FC)(72);
    v4 = M(s32, a0, 0x14);
    goto L117;
    v14 = 0;
    v10 = *(s32 *)(*(s32 *)D_00108338);
    v8 = *(s32 *)D_001082F8;
    while (v10 > 0) {
        if (v10 & 1) {
            if (!v14) {
                v18 = v1C = M(f32, v8, 0x80);
                v20 = v24 = M(f32, v8, 0x88);
                v14 = (v14 + 1);
            } else {
                if (M(f32, v8, 0x80) < v18) {
                    v18 = M(f32, v8, 0x80);
                } else if (M(f32, v8, 0x80) > v1C) {
                    v1C = M(f32, v8, 0x80);
                }
                if (M(f32, v8, 0x88) < v20) {
                    v20 = M(f32, v8, 0x88);
                } else if (M(f32, v8, 0x88) > v24) {
                    v24 = M(f32, v8, 0x88);
                }
            }
        }
        v10 = (v10 >> 1);
        v8 = (v8 + 0x254);
    }
    M(f32, v4, 0x18) = ((v18 + v1C) * 0.5f);
    M(f32, v4, 0x1c) = ((v20 + v24) * 0.5f);
    goto L134;
    L117:;
    v8 = (s32)((u8 *)&((struct { u8 b[0x254]; } *)(*(s32 *)D_001082F8))[M(s32, M(s32, a0, 0x18), 0x58)]);
    M(f32, v4, 0x18) = M(f32, v8, 0x80);
    M(f32, v4, 0x1c) = M(f32, v8, 0x88);
    L134:;
    M(s32, v4, 0x20) = (((s32)((((f32)((*(s32 (**)(void))D_00101970)())) / 32768.0f) * 16384.0f)) + 0x6000);
    M(s32, v4, 0x2c) = 0;
    return func_015C05E0;
}
