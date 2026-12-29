#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern u8 btlUnitsPtr[];

void BtlMod15BCameraShot(s32 a0, s32 a1) {
    s32 v8;
    s32 vC;
    s32 v10;
    s32 v14;
    if (!M(s32, a1, 0x8)) {
        v8 = ((*(s32 *)btlUnitsPtr) + ((M(s32, M(s32, a1, 0xc), 0x58)) * 0x254));
        vC = (v8 + 128);
        v10 = UnitPartPosition(*(s32 *)v8, 1);
        M(f32, a0, 0x58) = 6.4e+02f;
        M(f32, a0, 0x34) = *(f32 *)vC;
        M(f32, a0, 0x38) = (M(f32, vC, 0x4) + 1e+02f);
        M(f32, a0, 0x3c) = M(f32, vC, 0x8);
        M(s32, a0, 0x4c) = 0x2800;
        M(s32, a0, 0x50) = (((s32)((((f32)(syRand())) / 32768.0f) * 16384.0f)) + 0x6000);
        M(s32, a0, 0x54) = 0;
        if (*(s32 *)(M(s32, a1, 0xc)) >= 4) {
            v14 = *(s32 *)(M(s32, M(s32, a1, 0xc), 0x120));
        } else {
            v14 = 0;
        }
        switch (v14) {
        case 143:
            vC = ((((M(s32, M(s32, a1, 0xc), 0x4)) * 0x254) + (*(s32 *)btlUnitsPtr)) + 128);
            v10 = UnitPartPosition(M(s32, M(s32, a1, 0xc), 0x4), 1);
            M(f32, a0, 0x58) = 4.8e+02f;
            M(f32, a0, 0x34) = *(f32 *)v10;
            M(f32, a0, 0x38) = (M(f32, vC, 0x4) + 1e+02f);
            M(f32, a0, 0x3c) = M(f32, v10, 0x8);
            M(s32, a0, 0x50) = (((M(s32, M(s32, a1, 0xc), 0xa8)) + 0xb000) & 0xffff);
            break;
        }
        M(s32, a1, 0x8)++;
    }
}
