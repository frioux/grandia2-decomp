#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)


void FxMod184Spawn(s32 a0) {
    s32 v4;
    s32 v8;
    s32 vC;
    f32 v10;
    v4 = ((M(s32, a0, 0x118)) + 0x108);
    v8 = 0;
    while (v8 < 72) {
        if (*(s32 *)v4 <= 0) break;
        v8 = (v8 + 1);
        v4 = (v4 + 44);
    }
    if (v8 >= 72) return;
    v8 = M(s32, a0, 0x118);
    vC = UnitPartPosition(M(s32, v8, 0xfc), 1);
    M(f32, v4, 0x14) = *(f32 *)vC;
    M(f32, v4, 0x18) = M(f32, vC, 0x4);
    M(f32, v4, 0x1c) = M(f32, vC, 0x8);
    M(f32, v4, 0x8) = 1.0f;
    M(f32, v4, 0x4) = 1.0f;
    M(s32, v4, 0x10) = 0;
    M(s32, v4, 0xc) = 0;
    *(s32 *)v4 = 1;
    vC = ((s32)((((f32)(syRand())) / 32768.0f) * 65536.0f));
    v10 = ((((f32)(syRand())) / 32768.0f) * 15.0f);
    M(f32, v4, 0x24) = ((njCos(vC) * v10) + 2.0f);
    M(f32, v4, 0x20) = ((njSin(vC) * v10) * 1.3f);
    vC = ((s32)((((f32)(syRand())) / 32768.0f) * 65536.0f));
    M(f32, v4, 0x28) = (njCos(vC) * M(f32, v4, 0x20));
    M(f32, v4, 0x20) = (njSin(vC) * M(f32, v4, 0x20));
    M(f32, v4, 0x14) = (M(f32, v4, 0x14) + (M(f32, v4, 0x20) * 4.0f));
    M(f32, v4, 0x18) = (M(f32, v4, 0x18) + (M(f32, v4, 0x24) * 4.0f));
    M(f32, v4, 0x1c) = (M(f32, v4, 0x1c) + (M(f32, v4, 0x28) * 4.0f));
}
