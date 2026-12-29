#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern s32 FxMod19FSpawn2(s32);

void func_01A02030(s32 a0) {
    s32 v4;
    s32 v8;
    v4 = M(s32, a0, 0x118);
    v8 = (v4 + 92);
    if (*(f32 *)v8 <= 0.0f) {
        return;
    }
    *(f32 *)v8 = (*(f32 *)v8 + 0.0078125f);
    if (1.0f <= *(f32 *)v8) {
        *(f32 *)v8 = 1.0f;
    }
    M(f32, v8, 0x4) = (((((f32)(syRand())) / 32768.0f) * 0.3f) + 0.7f);
    if (((((f32)(syRand())) / 32768.0f) <= (*(f32 *)v8 + 0.3f))) {
        FxMod19FSpawn2(a0);
    }
}
