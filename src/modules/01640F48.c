#include "common.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern u8 D_0010805C[];
extern u8 D_001082F8[];
extern s32 func_01640DB8();
extern f32 func_01641D80(s32, s32);

void func_01640F48(s32 a0, s32 a1) {
    s32 pad8;
    s32 vC;
    s32 pad10;
    s32 pad14;
    s32 v18;
    vC = (a0 + 24);
    M(f32, M(s32, a0, 0x78), 0x10) = (func_01641D80(vC, M(s32, a1, 0xc)) * 0.65f);
    M(f32, M(s32, a0, 0x78), 0x14) = 1.5f;
    M(f32, M(s32, a0, 0x78), 0x18) = 4.0f;
    M(f32, M(s32, a0, 0x78), 0x1c) = 1.5f;
    if (M(s32, a1, 0xc) < M(s32, vC, 0x34)) {
        v18 = (a0 + 128);
        while (((u32)(a0 + 0xc80) > v18)) {
            (*(s32 *)v18)++;
            v18 = (v18 + 48);
        }
        return;
    }
    if (M(s32, a1, 0xc) == M(s32, vC, 0x34)) {
        (*(s32 (**)(s32, s32, s32, s32))D_0010805C)(0, 150, (((M(s32, M(s32, a1, 0x18), 0x58)) * 0x254) + (*(s32 *)D_001082F8)), func_01640DB8);
        return;
    }
    v18 = (a0 + 128);
    while (((u32)(a0 + 0xc80) > v18)) {
        (*(s32 *)v18)++;
        if (((M(s32, vC, 0x20) <= *(s32 *)v18) && (*(s32 *)v18 < M(s32, vC, 0x2c)))) {
            M(s32, v18, 0x4) = ((M(s32, v18, 0x4)) + (M(s32, v18, 0x8)));
            M(f32, v18, 0xc) = (M(f32, v18, 0xc) + M(f32, v18, 0x18));
            M(f32, v18, 0x10) = (M(f32, v18, 0x10) + M(f32, v18, 0x1c));
            M(f32, v18, 0x14) = (M(f32, v18, 0x14) + M(f32, v18, 0x20));
        }
        v18 = (v18 + 48);
    }
}
