#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern s32 FxMod105Spawn2(s32, f32, f32, f32);

void func_01057738(s32 a0) {
    s32 v4;
    s32 v8;
    v4 = ((M(s32, a0, 0x118)) + 48);
    v8 = 0;
    while (v8 < 8) {
        if (*(s32 *)v4 <= 0) goto L142;
        if (M(s32, v4, 0x4) <= 0) {
            FxMod105Spawn2(a0, (M(f32, v4, 0x8) + (((((f32)(syRand())) / 32768.0f) - 0.5f) * 4e+01f)), (M(f32, v4, 0xc) + (((((f32)(syRand())) / 32768.0f) - 0.5f) * 2e+01f)), (M(f32, v4, 0x10) + (((((f32)(syRand())) / 32768.0f) - 0.5f) * 4e+01f)));
            M(s32, v4, 0x4) = 6;
        }
        M(s32, v4, 0x4)--;
        M(f32, v4, 0x8) = (M(f32, v4, 0x8) + 5.0f);
        M(f32, v4, 0xc) = (M(f32, v4, 0x14) + (njSin(((s32)(M(f32, v4, 0x18) * 512.0f))) * 5e+01f));
        M(f32, v4, 0x18) = (M(f32, v4, 0x18) + 1.0f);
        L142:;
        v8 = (v8 + 1);
        v4 = (v4 + 28);
    }
}
