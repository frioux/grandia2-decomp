#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern u8 btlUnitsPtr[];
extern s32 func_01690948(s32, s32);

void func_01690500(s32 a0, s32 a1) {
    s32 v8;
    s32 vC;
    s32 v10;
    s32 v14;
    s32 v18;
    s32 v1C;
    s32 v20;
    *(s32 *)a1 = 0;
    M(s32, a1, 0x4) = 0;
    M(s32, a1, 0x8) = M(s32, (((M(s32, M(s32, a0, 0x18), 0x58)) * 0x254) + (*(s32 *)btlUnitsPtr)), 0x4);
    if (!(M(s32, a1, 0x8))) {
        M(s32, a1, 0x8) = M(s32, M(s32, a0, 0x18), 0x58);
    }
    M(f32, a1, 0x14c) = M(f32, a1, 0x150) = M(f32, a1, 0x154) = M(f32, a1, 0x158) = 0.0f;
    M(s32, a1, 0x1760) = 0;
    v14 = 0;
    vC = (a1 + 0x15c);
    while (v14 < 64) {
        *(s32 *)vC = 0;
        M(s32, vC, 0x4) = 0;
        M(s32, vC, 0x8) = 0;
        M(s32, vC, 0xc) = 0;
        M(s32, vC, 0x14) = 0;
        v14 = (v14 + 1);
        vC = (vC + 24);
    }
    v18 = *(s32 *)(((M(s32, a1, 0x8)) * 0x254) + (*(s32 *)btlUnitsPtr));
    v1C = 0;
    v14 = 0;
    while (v1C < 128) {
        v8 = UnitPartPosition(v18, (v14 + 1));
        if (0.0f < M(f32, v8, 0xc)) {
            v1C = (v1C + 1);
        } else if (M(f32, v8, 0xc) < 0.0f) break;
        v14 = (v14 + 1);
    }
    v20 = 1;
    M(s32, a1, 0x175c) = 0;
    v14 = 0;
    v10 = (a1 + 0x75c);
    while (M(s32, a1, 0x175c) < 128) {
        v8 = UnitPartPosition(v18, (v14 + 1));
        if (0.0f < M(f32, v8, 0xc)) {
            if (((v1C < 64) || v20)) {
                *(s32 *)v10 = 0;
                M(s32, v10, 0x4) = 0;
                M(s32, v10, 0x8) = 0;
                M(s32, v10, 0xc) = 0;
                M(s32, v10, 0x10) = ((s32)((((f32)(syRand())) / 32768.0f) * 65536.0f));
                M(s32, v10, 0x14) = ((s32)((((f32)(syRand())) / 32768.0f) * 65536.0f));
                M(s32, v10, 0x18) = ((s32)((((f32)(syRand())) / 32768.0f) * 65536.0f));
                M(s32, v10, 0x1c) = v8;
                M(s32, a1, 0x175c)++;
                v10 = (v10 + 32);
            }
            v20 = (v20 ^ 1);
        } else if (M(f32, v8, 0xc) < 0.0f) break;
        v14 = (v14 + 1);
    }
    func_01690948((a1 + 0x75c), M(s32, a1, 0x175c));
    M(s32, a1, 0x1764) = -1;
    M(s32, a1, 0x1768) = -1;
}
