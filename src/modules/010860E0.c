#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern u8 btlUnitsPtr[];

void BtlMod108CameraShot2(s32 a0, s32 a1) {
    s32 v8;
    switch (M(s32, a1, 0x8)) {
    case 0:
        *(s32 *)a1 = ((*(s32 *)a1) | 0x2000);
        v8 = ((((M(s32, M(s32, a1, 0xc), 0x58)) * 0x254) + (*(s32 *)btlUnitsPtr)) + 128);
        M(f32, a0, 0x40) = (*(f32 *)v8 + (njSin(((M(s32, M(s32, a1, 0xc), 0xa8)) + 0x1800)) * 512.0f));
        M(f32, a0, 0x44) = 3e+02f;
        M(f32, a0, 0x48) = (M(f32, v8, 0x8) + (njCos(((M(s32, M(s32, a1, 0xc), 0xa8)) + 0x1800)) * 512.0f));
        M(s32, a0, 0x54) = 0x400;
        M(s32, a1, 0x8)++;
    case 1:
        v8 = ((((M(s32, M(s32, a1, 0xc), 0x58)) * 0x254) + (*(s32 *)btlUnitsPtr)) + 128);
        M(f32, a0, 0x34) = ((M(f32, M(s32, a1, 0xc), 0x80) + *(f32 *)v8) * 0.5f);
        M(f32, a0, 0x3c) = 5e+01f;
        M(f32, a0, 0x3c) = ((M(f32, M(s32, a1, 0xc), 0x88) + M(f32, v8, 0x8)) * 0.5f);
        break;
    }
}
