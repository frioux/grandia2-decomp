#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)


void BtlMod100CameraShot7(s32 a0, s32 a1) {
    s32 v8;
    s32 vC;
    v8 = ((M(s32, M(s32, a1, 0xc), 0x118)) + 0x12c);
    if (!(M(s32, a1, 0x8))) {
        vC = ((s32)((((double)(atan2f((-(M(f32, M(s32, a1, 0xc), 0x80))), (-(M(f32, M(s32, a1, 0xc), 0x88)))))) * 65536.0) / 6.283184));
        *(s32 *)a1 = ((*(s32 *)a1) | 0x1000);
        M(s32, a0, 0x50) = vC;
        M(f32, a0, 0x40) = M(f32, M(s32, a1, 0xc), 0x80);
        M(f32, a0, 0x44) = 5e+02f;
        M(f32, a0, 0x48) = M(f32, M(s32, a1, 0xc), 0x88);
        M(s32, a1, 0x4) = 0;
        M(s32, a1, 0x8)++;
    }
    if (M(s32, a1, 0x4) < 17) {
        M(s32, a0, 0x4c) = ((s32)((njSin(((M(s32, a1, 0x4)) * 0x400)) * 1.664e+04f) + 12288.0f));
        M(s32, a0, 0x54) = ((s32)(-(njSin(((M(s32, a1, 0x4)) * 0x400)) * 12288.0f)));
        M(s32, a1, 0x4)++;
    }
}
