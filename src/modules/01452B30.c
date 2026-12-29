#include "common.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern u8 btlUnitsPtr[];
extern u8 btlCameraShotPtr[];

void BtlMod145CameraShot(s32 a0, s32 a1) {
    s32 v8;
    s32 vC;
    s32 v10;
    if (!M(s32, a1, 0x8)) {
        v8 = ((((M(s32, M(s32, a1, 0xc), 0x58)) * 0x254) + (*(s32 *)btlUnitsPtr)) + 128);
        vC = ((M(s32, a1, 0xc)) + 128);
        M(f32, a0, 0x58) = 1.1e+03f;
        M(f32, a0, 0x34) = ((*(f32 *)v8 * 0.8f) + (*(f32 *)vC * 0.2f));
        M(f32, a0, 0x38) = 2.5e+02f;
        M(f32, a0, 0x3c) = ((M(f32, v8, 0x8) * 0.8f) + (M(f32, vC, 0x8) * 0.2f));
        M(s32, a0, 0x4c) = 0x3800;
        v10 = (((M(s32, *(s32 *)btlCameraShotPtr, 0x30)) - (M(s32, M(s32, a1, 0xc), 0xa8))) & 0xffff);
        if (v10 < 0x4000) {
            M(s32, a0, 0x50) = ((M(s32, M(s32, a1, 0xc), 0xa8)) + 0x1c00);
        } else if (0x7fff >= v10) {
            M(s32, a0, 0x50) = ((M(s32, M(s32, a1, 0xc), 0xa8)) + 0x6400);
        } else if (0xbfff >= v10) {
            M(s32, a0, 0x50) = ((M(s32, M(s32, a1, 0xc), 0xa8)) + 0x9c00);
        } else {
            M(s32, a0, 0x50) = ((M(s32, M(s32, a1, 0xc), 0xa8)) - 0x1c00);
        }
        M(s32, a0, 0x54) = 0;
        M(s32, a1, 0x8)++;
    }
}
