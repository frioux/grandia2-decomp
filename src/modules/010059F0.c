#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern u8 btlUnitsPtr[];

void BtlMod100CameraShot5(s32 a0, s32 a1) {
    s32 v8;
    s32 vC;
    f32 v10;
    v8 = ((M(s32, M(s32, a1, 0xc), 0x118)) + 0x12c);
    if (!(M(s32, a1, 0x8))) {
        vC = (s32)((u8 *)&((struct { u8 b[0x254]; } *)(*(s32 *)btlUnitsPtr))[M(s32, M(s32, a1, 0xc), 0x58)]);
        M(f32, a0, 0x58) = 2e+02f;
        M(s32, a0, 0x4c) = 0x4100;
        M(s32, a0, 0x54) = 0;
        M(f32, a0, 0x34) = (M(f32, vC, 0x80) + (njSin(((M(s32, M(s32, a1, 0xc), 0xa8)) + 0x9000)) * 6.8e+02f));
        M(f32, a0, 0x38) = (BtlUnitTop(*(s32 *)vC) + 7e+01f);
        M(f32, a0, 0x3c) = (M(f32, vC, 0x88) + (njCos(((M(s32, M(s32, a1, 0xc), 0xa8)) + 0x9000)) * 6.8e+02f));
        M(s32, a0, 0x50) = (((s32)((((double)(atan2f((M(f32, vC, 0x80) - M(f32, a0, 0x34)), (M(f32, vC, 0x88) - M(f32, a0, 0x3c))))) * 65536.0) / 6.283184)) + 0x4200);
        M(s32, a1, 0x4) = 0;
        M(s32, a1, 0x8)++;
        return;
    }
    M(f32, a0, 0x34) = M(f32, v8, 0x8);
    M(f32, a0, 0x38) = M(f32, v8, 0xc);
    M(f32, a0, 0x3c) = M(f32, v8, 0x10);
    if (M(s32, a1, 0x4) < 48) {
        v10 = njCos(((M(s32, a1, 0x4)) * 0x2aa));
        M(s32, a0, 0x4c) = ((s32)((v10 * 1.28e+03f) + 1.536e+04f));
        M(s32, a0, 0x50) = ((s32)(((f32)(M(s32, v8, 0x1c))) + ((v10 * 4608.0f) + 12288.0f)));
        M(f32, a0, 0x58) = (4e+02f - (v10 * 2e+02f));
    }
    M(s32, a1, 0x4)++;
}
