#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern u8 D_0106B0A0[];

void BtlMod106Move86MovieFrame(s32 a0, s32 a1, s32 a2, s32 a3) {
    s32 v10;
    s32 v14;
    v10 = *(s32 *)D_0106B0A0;
    v14 = M(s32, v10, 0x118);
    if (a1 == 25) {
        M(s32, v10, 0x54)++;
    } else if (a1 == 75) {
        M(s32, v10, 0x54)++;
    } else if (a1 == 120) {
        M(s32, v10, 0x54)++;
    } else if (a1 == 165) {
        M(s32, v10, 0x54)++;
    } else if (a1 == 215) {
        M(s32, v10, 0x54)++;
    }
    switch (a1) {
    case 15:
        SePlayEx(0x9ee, 8, 64, 0);
        break;
    case 24:
        SePlayHeld(0x9f0, 0);
        break;
    case 43:
        SePlayEx(0x9ef, 8, 192, 0);
        break;
    case 50:
        SePlayHeld(0x9f1, 0);
        break;
    case 75:
        SePlayHeld(0x9f2, 0);
        break;
    case 115:
        SePlayHeld(0x9f4, 0);
        break;
    case 160:
        SePlayHeld(0x9f5, 0);
        break;
    case 220:
        SePlayHeld(0x9ed, 0);
        break;
    }
}
