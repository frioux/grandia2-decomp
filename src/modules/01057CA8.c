#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)


void BtlMod105CameraShot5(s32 a0, s32 a1) {
    s32 v8;
    switch (M(s32, a1, 0x8)) {
    case 0:
        v8 = ((M(s32, a1, 0xc)) + 128);
        M(f32, a0, 0x34) = *(f32 *)v8;
        M(f32, a0, 0x38) = 8e+01f;
        M(f32, a0, 0x3c) = M(f32, v8, 0x8);
        M(f32, a0, 0x58) = 6e+02f;
        M(s32, a0, 0x4c) = 0x2800;
        M(s32, a0, 0x50) = 0x6000;
        M(s32, a0, 0x54) = 0;
        M(s32, a1, 0x4) = 0;
        M(s32, a1, 0x8)++;
        break;
    case 1:
        if (M(s32, a1, 0x4) < 181) {
            M(f32, a0, 0x58) = ((njSin(((M(s32, a1, 0x4)) * 91)) * -3.6e+02f) + 6e+02f);
            M(s32, a0, 0x4c) = ((s32)((njSin(((M(s32, a1, 0x4)) * 91)) * 6144.0f) + 1.024e+04f));
            M(s32, a0, 0x50) = ((s32)((njSin(((M(s32, a1, 0x4)) * 91)) * 1.024e+04f) + 24576.0f));
            if (M(s32, a1, 0x4) == 180) {
                M(s32, a1, 0x4) = 0;
                M(s32, a1, 0x8)++;
            }
        }
        break;
    case 2:
        if (M(s32, a1, 0x4) >= 60) {
            M(s32, a1, 0x4) = 0;
            M(s32, a1, 0x8)++;
        }
        break;
    case 3:
        v8 = ((M(s32, a1, 0xc)) + 128);
        M(f32, a0, 0x34) = (*(f32 *)v8 + (njSin(((M(s32, a1, 0x4)) * 0x222)) * 5e+02f));
        M(f32, a0, 0x38) = ((njSin(((M(s32, a1, 0x4)) * 0x222)) * 3e+02f) + 8e+01f);
        if (M(s32, a1, 0x4) >= 30) {
            M(s32, M(s32, a1, 0xc), 0x54)++;
            M(s32, a1, 0x8)++;
        }
        break;
    }
    M(s32, a1, 0x4)++;
}
