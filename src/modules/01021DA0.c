#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern u8 btlUnitsPtr[];
extern s32 func_01022650(s32);

void func_01021DA0(s32 a0) {
    s32 v4;
    s32 v8;
    s32 vC;
    s32 v10;
    v4 = M(s32, a0, 0x118);
    v8 = (v4 + 44);
    vC = (s32)((u8 *)&((struct { u8 b[0x254]; } *)(*(s32 *)btlUnitsPtr))[M(s32, a0, 0x58)]);
    if (*(s32 *)v8 <= 0) return;
    switch (*(s32 *)v8) {
    case 1:
        v10 = UnitPartPosition(*(s32 *)a0, 38);
        M(f32, v8, 0xc) = *(f32 *)v10;
        M(f32, v8, 0x10) = M(f32, v10, 0x4);
        M(f32, v8, 0x14) = M(f32, v10, 0x8);
        break;
    case 2:
        M(f32, v8, 0x18) = (njSin(M(s32, a0, 0xa8)) * 2.0f);
        M(f32, v8, 0x20) = (njCos(M(s32, a0, 0xa8)) * 2.0f);
        M(f32, v8, 0x1c) = 2e+01f;
        (*(s32 *)v8)++;
    case 3:
        if (0.0f < M(f32, v8, 0x1c)) {
            M(f32, v8, 0xc) = (M(f32, v8, 0xc) + M(f32, v8, 0x18));
            M(f32, v8, 0x14) = (M(f32, v8, 0x14) + M(f32, v8, 0x20));
            M(f32, v8, 0x10) = (M(f32, v8, 0x10) + M(f32, v8, 0x1c));
            M(f32, v8, 0x1c) = (M(f32, v8, 0x1c) - 1.0f);
        } else {
            M(s32, v8, 0x8) = 0;
        }
        break;
    case 4:
        M(f32, v8, 0x8) = 1.0f;
        M(s32, v8, 0x1c) = 0;
        M(f32, v8, 0xc) = (M(f32, vC, 0x80) - ((njSin(M(s32, a0, 0xa8)) * 2e+01f) * 3.0f));
        M(f32, v8, 0x14) = (M(f32, vC, 0x88) - ((njCos(M(s32, a0, 0xa8)) * 2e+01f) * 3.0f));
        M(f32, v8, 0x10) = (((M(f32, UnitPartPosition(M(s32, a0, 0x58), 1), 0x4) + BtlUnitTop(M(s32, a0, 0x58))) * 0.5f) + 2.4e+02f);
        M(s32, v8, 0x4) = -20;
        (*(s32 *)v8)++;
    case 5:
        M(f32, v8, 0xc) = (M(f32, v8, 0xc) + M(f32, v8, 0x18));
        M(f32, v8, 0x14) = (M(f32, v8, 0x14) + M(f32, v8, 0x20));
        M(f32, v8, 0x10) = (M(f32, v8, 0x10) + M(f32, v8, 0x1c));
        M(f32, v8, 0x1c) = (M(f32, v8, 0x1c) - 1.0f);
        if (!(M(s32, v8, 0x4))) {
            func_01022650(a0);
            BtlUnitHitAreaTargets(a0, 0);
            BtlFadeStart(1, 0xc0ffffff, 0xffffff, 16);
            M(f32, v8, 0x1c) = (M(f32, v8, 0x1c) * -0.6f);
            M(f32, v8, 0x18) = (M(f32, v8, 0x18) * 0.75f);
            M(f32, v8, 0x20) = (M(f32, v8, 0x20) * 0.75f);
            (*(s32 *)v8)++;
        }
        break;
    case 6:
        M(f32, v8, 0xc) = (M(f32, v8, 0xc) + M(f32, v8, 0x18));
        M(f32, v8, 0x14) = (M(f32, v8, 0x14) + M(f32, v8, 0x20));
        M(f32, v8, 0x10) = (M(f32, v8, 0x10) + M(f32, v8, 0x1c));
        M(f32, v8, 0x1c) = (M(f32, v8, 0x1c) - 1.0f);
        if (M(f32, v8, 0x10) <= 1e+01f) {
            M(f32, v8, 0x10) = (2e+01f - M(f32, v8, 0x10));
            M(f32, v8, 0x1c) = (M(f32, v8, 0x1c) * -0.6f);
            M(f32, v8, 0x18) = (M(f32, v8, 0x18) * 0.75f);
            M(f32, v8, 0x20) = (M(f32, v8, 0x20) * 0.75f);
        }
        M(f32, v8, 0x8) = (M(f32, v8, 0x8) - 0.015625f);
        if (M(f32, v8, 0x8) <= 0.0f) {
            *(s32 *)v8 = 0;
        }
        break;
    }
    M(s32, v8, 0x4)++;
}
