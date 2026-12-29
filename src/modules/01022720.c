#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)


void func_01022720(s32 a0) {
    s32 v4;
    s32 v8;
    v4 = M(s32, a0, 0x118);
    v8 = ((M(s32, a0, 0x118)) + 116);
    if (*(f32 *)v8 <= 0.0f) return;
    if (M(s32, v8, 0xc) < 9) {
        *(f32 *)v8 = (((((f32)(M(s32, v8, 0xc))) * 0.5f) / 8.0f) + 0.5f);
    }
    if (M(s32, v8, 0xc) < 48) {
        M(f32, v8, 0x8) = ((njSin(((M(s32, v8, 0xc)) * 0x155)) * 0.7f) + 0.3f);
    } else {
        M(f32, v8, 0x8) = (M(f32, v8, 0x8) + 0.0015625f);
    }
    if (M(s32, v8, 0xc) >= 64) {
        if (M(s32, v8, 0xc) == 64) {
            BtlCamShakeStart(40, 5.0f, 0.0f, 1e+01f, 0.0f, 0);
        }
        *(f32 *)v8 = (*(f32 *)v8 - 0.025f);
    }
    if (!((M(s32, v8, 0xc)) & 1)) {
        if ((((M(s32, v8, 0xc)) & 3) < 2)) {
            M(f32, v8, 0x4) = (((((f32)(syRand())) / 32768.0f) * 0.1f) + 0.9f);
        } else {
            M(f32, v8, 0x4) = (0.9f - ((((f32)(syRand())) / 32768.0f) * 0.1f));
        }
    }
    M(s32, v8, 0xc)++;
}
