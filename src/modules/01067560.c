#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern u8 btlUnitsPtr[];
extern u8 gSpecialBattlePtr[];

void BtlMod106CameraShot8(s32 a0, s32 a1) {
    s32 v8;
    s32 vC;
    if (!M(s32, a1, 0x8)) {
        *(s32 *)a1 = ((*(s32 *)a1) | 0x2000);
        M(f32, a0, 0x38) = 1e+02f;
        if (((*(s32 *)(*(s32 *)gSpecialBattlePtr) == 7) && (M(s32, M(s32, a1, 0xc), 0x58) == 4))) {
            M(f32, a0, 0x44) = 4e+01f;
        } else {
            M(f32, a0, 0x44) = -2e+02f;
        }
        M(s32, a0, 0x78) = (((M(s32, M(s32, a1, 0xc), 0xa8)) - 0x800) & 0xffff);
        M(s32, a1, 0x8)++;
    }
    v8 = ((((M(s32, M(s32, a1, 0xc), 0x58)) * 0x254) + (*(s32 *)btlUnitsPtr)) + 128);
    vC = UnitPartPosition(*(s32 *)(M(s32, a1, 0xc)), 1);
    M(f32, a0, 0x34) = ((*(f32 *)v8 + *(f32 *)vC) * 0.5f);
    M(f32, a0, 0x3c) = ((M(f32, v8, 0x8) + M(f32, vC, 0x8)) * 0.5f);
    M(f32, a0, 0x40) = (M(f32, a0, 0x34) - (njSin(M(s32, a0, 0x78)) * 5e+02f));
    M(f32, a0, 0x48) = (M(f32, a0, 0x3c) - (njCos(M(s32, a0, 0x78)) * 5e+02f));
    M(s32, a0, 0x78) = ((M(s32, a0, 0x78)) - 64);
}
