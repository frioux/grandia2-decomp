#include "common.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern u8 D_00101970[];
extern u8 D_001081E8[];
extern u8 D_001081EC[];
extern s32 func_015B1D58(s32, s32);

void func_015B1518(s32 a0, s32 a1) {
    s32 v8;
    s32 vC;
    s32 v10;
    s32 pad14;
    s32 v18;
    s32 v1C;
    vC = (a0 + 52);
    v1C = (a0 + 0xcb8);
    v8 = M(s32, M(s32, a0, 0x4), 0x2c);
    (*(s32 (**)(s32, s32, s32))D_001081EC)(M(s32, M(s32, v8, 0x4), 0x4), M(s16, a0, 0x120), M(s16, a0, 0x124));
    v8 = M(s32, v8, 0x30);
    (*(s32 (**)(s32, s32, s32))D_001081EC)(M(s32, M(s32, v8, 0x4), 0x4), M(s16, a0, 0x128), M(s16, a0, 0x12c));
    M(s32, a0, 0x1ac) = ((M(s32, a0, 0x1ac)) + (M(s32, a0, 0x118)));
    M(s32, a0, 0x1b0) = ((M(s32, a0, 0x1b0)) + (M(s32, a0, 0x11c)));
    (*(s32 (**)(s32, s32, s32))D_001081E8)(M(s32, a0, 0x8), 0, M(s16, a0, 0x130));
    M(s32, a0, 0x1b4) = ((M(s32, a0, 0x1b4)) + (M(s32, a0, 0x134)));
    if (((M(s32, vC, 0xa0) <= M(s32, a1, 0xc)) && (M(s32, a1, 0xc) < M(s32, vC, 0xa4)))) {
        v10 = 0;
        while (v10 < M(s32, vC, 0xa8)) {
            if (((((f32)((*(s32 (**)(void))D_00101970)())) / 32768.0f) < M(f32, vC, 0xac))) {
                v18 = (a0 + 0x1b8);
                while (((u32)v18 < v1C)) {
                    if (*(s32 *)v18 == -1) {
                        func_015B1D58(v18, a0);
                        break;
                    }
                    v18 = (v18 + 44);
                }
            }
            v10 = (v10 + 1);
        }
    }
    v18 = (a0 + 0x1b8);
    while (((u32)v18 < v1C)) {
        if (*(s32 *)v18 >= 0) {
            (*(s32 *)v18)++;
            if (*(s32 *)v18 <= M(s32, v18, 0xc)) {
                M(f32, v18, 0x14) = (M(f32, v18, 0x14) + M(f32, v18, 0x20));
                M(f32, v18, 0x18) = (M(f32, v18, 0x18) + M(f32, v18, 0x24));
                M(f32, v18, 0x1c) = (M(f32, v18, 0x1c) + M(f32, v18, 0x28));
            } else {
                *(s32 *)v18 = -1;
            }
        }
        v18 = (v18 + 44);
    }
}
