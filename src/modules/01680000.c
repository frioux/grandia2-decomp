#include "common.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern u8 D_00101970[];
extern u8 D_001080FC[];
extern u8 D_001082F8[];
extern u8 D_00108338[];
extern s32 func_01680658();

s32 func_01680000(s32 a0) {
    s32 v4;
    f32 v8;
    f32 vC;
    f32 v10;
    f32 v14;
    s32 v18;
    s32 v1C;
    s32 v20;
    s32 v24;
    M(s32, a0, 0x14) = (*(s32 (**)(s32))D_001080FC)(48);
    v4 = M(s32, a0, 0x14);
    v1C = 1;
    v20 = (v1C << 12);
    v24 = 0;
    v18 = *(s32 *)D_001082F8;
    while (((u32)v1C < v20)) {
        if (((*(s32 *)(*(s32 *)D_00108338)) & v1C)) {
            if (!v24) {
                v8 = v10 = M(f32, v18, 0x80);
                vC = v14 = M(f32, v18, 0x88);
                v24 = (v24 + 1);
            } else {
                if (M(f32, v18, 0x80) < v8) {
                    v8 = M(f32, v18, 0x80);
                } else if (M(f32, v18, 0x80) > v10) {
                    v10 = M(f32, v18, 0x80);
                }
                if (M(f32, v18, 0x88) < vC) {
                    vC = M(f32, v18, 0x88);
                } else if (M(f32, v18, 0x88) > v14) {
                    v14 = M(f32, v18, 0x88);
                }
            }
        }
        v18 = (v18 + 0x254);
        v1C = (v1C + v1C);
    }
    M(f32, v4, 0x1c) = ((v8 + v10) * 0.5f);
    M(f32, v4, 0x20) = ((vC + v14) * 0.5f);
    M(s32, v4, 0x24) = (((s32)((((f32)((*(s32 (**)(void))D_00101970)())) / 32768.0f) * 16384.0f)) + 0x6000);
    M(s32, v4, 0x28) = 0;
    M(s32, v4, 0x2c) = 0;
    return func_01680658;
}
