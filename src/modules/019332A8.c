#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)


void func_019332A8(s32 a0) {
    s32 v4;
    v4 = M(s32, a0, 0x11c);
    if (M(s32, v4, 0xab0) < 0) return;
    if (((M(f32, v4, 0xab4) <= 0.0f) && (M(f32, v4, 0xac0) < 0.5f))) {
        M(f32, v4, 0xab4) = 1.0f;
        M(f32, v4, 0xab8) = ((((f32)(syRand())) / 32768.0f) * 0.8f);
        M(s32, v4, 0xabc) = ((s32)((((f32)(syRand())) / 32768.0f) * 65536.0f));
    } else if (((M(f32, v4, 0xac0) <= 0.0f) && (M(f32, v4, 0xab4) < 0.5f))) {
        M(f32, v4, 0xac0) = 1.0f;
        M(f32, v4, 0xac4) = ((((f32)(syRand())) / 32768.0f) * 0.8f);
        M(s32, v4, 0xac8) = ((s32)((((f32)(syRand())) / 32768.0f) * 65536.0f));
    }
    if (M(s32, v4, 0xab0) >= 4) return;
    if (((M(f32, v4, 0xacc) <= 0.0f) && (M(f32, v4, 0xad8) < 0.5f))) {
        M(f32, v4, 0xacc) = 1.0f;
        M(f32, v4, 0xad0) = ((((f32)(syRand())) / 32768.0f) * 0.8f);
        M(s32, v4, 0xad4) = ((s32)((((f32)(syRand())) / 32768.0f) * 65536.0f));
        return;
    }
    if (((M(f32, v4, 0xad8) <= 0.0f) && (M(f32, v4, 0xacc) < 0.5f))) {
        M(f32, v4, 0xad8) = 1.0f;
        M(f32, v4, 0xadc) = ((((f32)(syRand())) / 32768.0f) * 0.8f);
        M(s32, v4, 0xae0) = ((s32)((((f32)(syRand())) / 32768.0f) * 65536.0f));
    }
}
