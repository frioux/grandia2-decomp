#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern u8 btlUnitsPtr[];
extern u8 D_019780F0[];

void BtlMod197MovieCallback(s32 a0, s32 a1, s32 a2, s32 a3) {
    s32 v10;
    s32 v14;
    v10 = *(s32 *)D_019780F0;
    v14 = M(s32, v10, 0x118);
    if (a1 == 45) {
        M(s32, v10, 0x54)++;
    } else if (a1 == 69) {
        UnitHitReaction((((M(s32, v10, 0x58)) * 0x254) + (*(s32 *)btlUnitsPtr)), M(s32, (((M(s32, v10, 0x58)) * 0x254) + (*(s32 *)btlUnitsPtr)), 0xa8), 0.0f, 0);
    } else if (a1 == 0x12c) {
        M(s32, v10, 0x54)++;
    }
    switch (a1) {
    case 2:
        SePlayHeld(0xb1a, 0);
        break;
    case 41:
        SePlayHeld(0xb1b, 0);
        break;
    case 81:
        SePlayHeld(0xb1c, 0);
        break;
    case 121:
        SePlayHeld(0xb1d, 0);
        break;
    case 161:
        SePlayHeld(0xb1e, 0);
        break;
    case 201:
        SePlayHeld(0xb1f, 0);
        break;
    case 241:
        SePlayHeld(0xb20, 0);
        break;
    case 0x119:
        SePlayHeld(0xb21, 0);
        break;
    }
}
