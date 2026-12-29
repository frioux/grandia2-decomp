#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)


void FxMod11BSpawn3(s32 a0) {
    s32 v4;
    s32 v8;
    v4 = ((M(s32, a0, 0x118)) + 0x80c);
    v8 = 0;
    while (v8 < 24) {
        if (*(s32 *)v4 < 0) {
            break;
        }
        v8 = (v8 + 1);
        v4 = (v4 + 28);
    }
    if (v8 >= 24) {
    } else {
        M(f32, v4, 0x18) = (((f32)(syRand())) / 32768.0f);
        M(f32, v4, 0x10) = ((((((f32)(syRand())) / 32768.0f) - 0.5f) * (1.0f - M(f32, v4, 0x18))) * 15.0f);
        M(f32, v4, 0x14) = ((((((f32)(syRand())) / 32768.0f) - 0.5f) * (1.0f - M(f32, v4, 0x18))) * 15.0f);
        M(f32, v4, 0x18) = (M(f32, v4, 0x18) * 3e+02f);
        M(f32, v4, 0x4) = (M(f32, a0, 0x80) + (M(f32, v4, 0x10) * 8.0f));
        M(f32, v4, 0x8) = 75.0f;
        M(f32, v4, 0xc) = (M(f32, a0, 0x88) + (M(f32, v4, 0x14) * 8.0f));
        *(s32 *)v4 = 0;
    }
}
