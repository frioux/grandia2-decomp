#include "common.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern u8 D_00101970[];
extern u8 D_001082E0[];
extern s32 func_010A1060(s32);

void func_010A0A70(s32 a0) {
    s32 v4;
    s32 v8;
    s32 vC;
    v4 = M(s32, a0, 0x120);
    vC = ((M(s32, a0, 0x11c)) + 4);
    v8 = 0;
    for (; v8 < 12; v8 = (v8 + 1), vC = (vC + 36)) {
        if (*(f32 *)vC <= 0.0f) continue;
        M(f32, vC, 0x8) = (M(f32, vC, 0x8) + M(f32, vC, 0x14));
        M(f32, vC, 0xc) = (M(f32, vC, 0xc) + M(f32, vC, 0x18));
        M(f32, vC, 0x10) = (M(f32, vC, 0x10) + M(f32, vC, 0x1c));
        if (*(s32 *)v4 == 52) {
            M(f32, vC, 0x14) = (M(f32, vC, 0x14) * 0.985f);
            M(f32, vC, 0x1c) = (M(f32, vC, 0x1c) * 0.985f);
        } else {
            M(f32, vC, 0x14) = (M(f32, vC, 0x14) * 0.98f);
            M(f32, vC, 0x1c) = (M(f32, vC, 0x1c) * 0.98f);
        }
        M(f32, vC, 0x18) = (M(f32, vC, 0x18) + 0.04f);
        if (M(f32, vC, 0x4) < 1.0f) {
            M(f32, vC, 0x4) = (M(f32, vC, 0x4) + 0.0625f);
        } else {
            *(f32 *)vC = (*(f32 *)vC - 0.016666668f);
            if (*(s32 *)v4 == 52) {
                M(f32, vC, 0x4) = (M(f32, vC, 0x4) - 0.0125f);
                M(f32, vC, 0xc) = (M(f32, vC, 0xc) + 3.0f);
            } else {
                M(f32, vC, 0x4) = (M(f32, vC, 0x4) + 0.015625f);
            }
        }
        if (!((*(s32 *)v4 != 52) || ((*(s32 *)(*(s32 *)D_001082E0)) & 3))) {
            M(s32, vC, 0x20) = ((s32)((((f32)((*(s32 (**)(void))D_00101970)())) / 32768.0f) * 65536.0f));
        }
    }
    vC = M(s32, a0, 0x11c);
    if (*(s32 *)vC > 0) {
        (*(s32 *)vC)--;
        if (!(*(s32 *)vC)) {
            func_010A1060(a0);
        }
    }
}
