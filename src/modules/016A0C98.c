#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)


void BtlMod16AMovieCallback(s32 a0, s32 a1, s32 a2, s32 a3) {
    s32 v10;
    s32 v14;
    v10 = a0;
    v14 = M(s32, v10, 0x14);
    switch (M(s32, v14, 0x14)) {
    case 0:
        break;
    case 1:
        if (a1 >= 45) {
            M(s32, v14, 0x14)++;
            M(s32, M(s32, v10, 0x18), 0x50)++;
            M(s32, M(s32, v10, 0x18), 0x54) = 0;
        }
        break;
    case 2:
        if (a1 >= 60) {
            M(s32, v14, 0x14)++;
            M(s32, v10, 0xc) = 0;
        }
        break;
    }
    switch (a1) {
    case 45:
        SePlayHeld(0x679, 0);
        break;
    case 75:
        SePlayHeld(0x67e, 0);
        break;
    case 90:
        SePlayHeld(0x67b, 0);
        break;
    case 97:
        SePlayHeld(0x67a, 0);
        break;
    case 131:
        SePlayHeld(0x67c, 0);
        break;
    case 135:
        SePlayHeld(0x679, 0);
        break;
    case 149:
        SePlayHeld(0x67d, 0);
        break;
    }
}
