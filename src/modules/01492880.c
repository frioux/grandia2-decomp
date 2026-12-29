#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)


void FxMod149Spawn2(s32 a0, s32 a1, s32 a2, f32 a3) {
    s32 v10;
    s32 v14;
    v10 = (a0 + 0x61c);
    v14 = 0;
    while (v14 < 0x140) {
        if (*(s32 *)v10 < 0) {
            break;
        }
        v14 = (v14 + 1);
        v10 = (v10 + 28);
    }
    if (v14 >= 0x140) {
        return;
    }
    M(f32, v10, 0x4) = (*(f32 *)a1 + (njSin(a2) * 1e+02f));
    M(f32, v10, 0x8) = 75.0f;
    M(f32, v10, 0xc) = (M(f32, a1, 0x8) + (njCos(a2) * 1e+02f));
    M(s32, v10, 0x10) = a2;
    M(f32, v10, 0x14) = a3;
    M(f32, v10, 0x18) = (a3 / 32.0f);
    *(s32 *)v10 = 0;
}
