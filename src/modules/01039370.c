#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern u8 btlUnitsPtr[];

void BtlMod103CameraShot3(s32 a0, s32 a1) {
    s32 v8;
    s32 vC;
    f32 v10;
    s32 v14;
    f32 v18;
    s32 pad1C;
    f32 v20;
    v8 = ((((M(s32, M(s32, a1, 0xc), 0x58)) * 0x254) + (*(s32 *)btlUnitsPtr)) + 128);
    vC = ((M(s32, a1, 0xc)) + 140);
    v10 = (*(f32 *)v8 - *(f32 *)vC);
    v14 = 0;
    v18 = (M(f32, v8, 0x8) - M(f32, vC, 0x8));
    njUnitVector(((u8 *)&v10));
    switch (M(s32, a1, 0x8)) {
    case 0:
        *(s32 *)a1 = ((*(s32 *)a1) | 0x2000);
        M(s32, a0, 0x54) = 0;
        M(f32, a0, 0x40) = (*(f32 *)vC + (v10 * 3.7e+02f));
        M(f32, a0, 0x48) = (M(f32, vC, 0x8) + (v18 * 3.7e+02f));
        M(s32, a1, 0x8)++;
    case 1:
        if (M(s32, M(s32, a1, 0xc), 0x4c) < 129) {
            v20 = njCos(((s32)((((f32)(M(s32, M(s32, a1, 0xc), 0x4c))) / 128.0f) * 16384.0f)));
            M(f32, a0, 0x34) = (*(f32 *)vC + ((v10 * 3.2e+02f) * v20));
            M(f32, a0, 0x38) = (M(f32, vC, 0x4) + ((1.0f - v20) * 1.4e+02f));
            M(f32, a0, 0x3c) = (M(f32, vC, 0x8) + ((v18 * 3.2e+02f) * v20));
            M(f32, a0, 0x44) = ((v20 * 4e+02f) + 5e+01f);
        } else {
            M(s32, a1, 0x8)++;
        }
        break;
    }
}
