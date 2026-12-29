#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern u8 btlUnitsPtr[];

void BtlMod184CameraShot2(s32 a0, s32 a1) {
    s32 v8;
    if (!M(s32, a1, 0x8)) {
        v8 = ((((M(s32, M(s32, a1, 0xc), 0x58)) * 0x254) + (*(s32 *)btlUnitsPtr)) + 128);
        *(s32 *)a1 = ((*(s32 *)a1) | 0x2000);
        M(f32, a0, 0x34) = *(f32 *)v8;
        M(f32, a0, 0x38) = 1e+02f;
        M(f32, a0, 0x3c) = M(f32, v8, 0x8);
        M(f32, a0, 0x44) = 7e+02f;
        if (0x7fff >= ((M(s32, a0, 0x50)) & 0xffff)) {
            M(s32, a0, 0x78) = ((M(s32, a0, 0x50)) + 0x5000);
        } else {
            M(s32, a0, 0x78) = ((M(s32, a0, 0x50)) - 0x5000);
        }
        M(f32, a0, 0x80) = 6e+02f;
        M(s32, a1, 0x8)++;
    }
    M(f32, a0, 0x40) = (M(f32, a0, 0x34) - (njSin(M(s32, a0, 0x78)) * M(f32, a0, 0x80)));
    M(f32, a0, 0x48) = (M(f32, a0, 0x3c) - (njCos(M(s32, a0, 0x78)) * M(f32, a0, 0x80)));
    if (M(f32, a0, 0x80) < 1.3e+03f) {
        M(f32, a0, 0x80) = (M(f32, a0, 0x80) + 3.0f);
    }
}
