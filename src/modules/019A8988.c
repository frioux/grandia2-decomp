#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern s32 FxMod19ASpawn(s32, s32, f32, f32, f32);

void func_019A8988(s32 a0) {
    s32 v4;
    s32 v8;
    s32 vC;
    v4 = ((M(s32, a0, 0x118)) + 0x1b8);
    v8 = 0;
    while (v8 < 2) {
        vC = 0;
        while (vC < 128) {
            if (*(s32 *)v4 < 0) break;
            vC = (vC + 1);
            v4 = (v4 + 36);
        }
        if (vC >= 128) break;
        vC = UnitPartPosition(*(s32 *)a0, (!v8 ? 204 : 198));
        M(f32, v4, 0xc) = *(f32 *)vC;
        M(f32, v4, 0x10) = M(f32, vC, 0x4);
        M(f32, v4, 0x14) = M(f32, vC, 0x8);
        M(f32, v4, 0x8) = (((((f32)(syRand())) / 32768.0f) * 0.2f) + 0.8f);
        M(s32, v4, 0x4) = 0;
        *(s32 *)v4 = ((s32)((((f32)(syRand())) / 32768.0f) * 31.0f));
        M(s32, v4, 0x18) = 0;
        M(s32, v4, 0x1c) = (((s32)((((double)(atan2f((M(f32, v4, 0xc) - M(f32, a0, 0x80)), (M(f32, v4, 0x14) - M(f32, a0, 0x88))))) * 65536.0) / 6.283184)) - 0x1800);
        M(f32, v4, 0x20) = 3e+01f;
        if (((((f32)(syRand())) / 32768.0f) < 0.5f)) {
            FxMod19ASpawn(a0, 1, M(f32, v4, 0xc), M(f32, v4, 0x10), M(f32, v4, 0x14));
        }
        v8 = (v8 + 1);
    }
}
