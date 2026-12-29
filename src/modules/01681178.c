#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern u8 btlMoviePlayerPtr[];
extern u8 btlFlareStrengthPtr[];
extern u8 btlCamMotionPtr[];

void BtlMod168MovieCallback(s32 a0, s32 a1, s32 a2, s32 a3) {
    s32 v10;
    s32 v14;
    v10 = a0;
    v14 = M(s32, v10, 0x14);
    M(s32, v14, 0x2c) = a1;
    switch (M(s32, v14, 0x28)) {
    case 0:
        if (a1 >= 40) {
            M(s32, M(s32, v10, 0x18), 0x50)++;
            M(s32, M(s32, v10, 0x18), 0x54) = 0;
            M(s32, v14, 0x28)++;
        }
        break;
    case 1:
        if (a1 >= 79) {
            BtlUnitsSetSpeed(0, 7, 0.0f);
            BtlCamMotionStart(M(s32, v14, 0x8), M(s32, v14, 0xc), 0);
            M(s32, v14, 0x28)++;
        }
        break;
    case 2:
        if (a1 >= 137) {
            EnvSkySetColor(1.0f, 1.0f, 1.0f);
            BtlUnitsSetSpeed(M(s32, v10, 0x18), 2, 1.0f);
            BtlCamMotionStart(M(s32, v14, 0x10), M(s32, v14, 0x14), 0);
            M(f32, *(s32 *)btlCamMotionPtr, 0x10) = M(f32, v14, 0x1c);
            M(f32, *(s32 *)btlCamMotionPtr, 0x18) = M(f32, v14, 0x20);
            M(s32, *(s32 *)btlCamMotionPtr, 0x28) = M(s32, v14, 0x24);
            M(f32, *(s32 *)btlCamMotionPtr, 0x8) = 0.25f;
            movSetPosition(*(s32 *)(*(s32 *)btlMoviePlayerPtr), -21.333344f, -16.0f);
            movSetSize(*(s32 *)(*(s32 *)btlMoviePlayerPtr), 682.6667f, 512.0f);
            *(f32 *)(*(s32 *)btlFlareStrengthPtr) = 1.0f;
            M(s32, v14, 0x28)++;
        }
        break;
    }
    switch (a1) {
    case 45:
        SePlayHeld(0x669, 0);
        break;
    case 82:
        SePlayHeld(0x66a, 0);
        break;
    case 105:
        SePlayHeld(0x66b, 0);
        SePlayHeld(0x66c, 0);
        break;
    case 162:
        SePlayHeld(0x670, 0);
        break;
    case 165:
        SePlayHeld(0x66d, 0);
        break;
    case 172:
        SePlayHeld(0x66e, 0);
        break;
    case 195:
        SePlayHeld(0x66f, 0);
        break;
    }
}
