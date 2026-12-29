#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern u8 D_019AD940[];

void BtlMod19AMovieCallback(s32 a0, s32 a1, s32 a2, s32 a3) {
    s32 v10;
    s32 v14;
    v10 = *(s32 *)D_019AD940;
    v14 = M(s32, v10, 0x118);
    if (a1 == 16) {
        M(s32, v10, 0x54)++;
    } else if (a1 == 33) {
        M(s32, v14, 0x38)++;
    } else if (a1 == 115) {
        M(s32, v10, 0x54)++;
    } else if (a1 == 120) {
        M(s32, v10, 0x54)++;
    } else if (a1 == 158) {
        M(s32, v10, 0x54)++;
    }
    switch (a1) {
    case 15:
        SePlayHeld(0xb22, 0);
        break;
    case 27:
        SePlayHeld(0xb23, 0);
        break;
    case 49:
        SePlayHeld(0xb24, 0);
        break;
    case 70:
        SePlayHeld(0xb25, 0);
        break;
    case 92:
        SePlayHeld(0xb26, 0);
        break;
    case 108:
        SePlayHeld(0xb27, 0);
        break;
    case 119:
        SePlayHeld(0xb28, 0);
        break;
    case 177:
        SePlayHeld(0xb29, 0);
        break;
    }
}
