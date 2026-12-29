#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern u8 D_01A07B60[];

void BtlMod19FMovieCallback(s32 a0, s32 a1, s32 a2, s32 a3) {
    s32 v10;
    s32 v14;
    v10 = *(s32 *)D_01A07B60;
    v14 = M(s32, v10, 0x118);
    if (a1 == 45) {
        M(s32, v10, 0x54)++;
    } else if (a1 == 0x186) {
        M(s32, v10, 0x54)++;
    } else if (a1 == 0x1cc) {
        BtlCamShakeStart(0, 1e+01f, 1e+01f, 1e+01f, 1e+01f, 1);
        BtlCamShakeSetMoviePos(-26.666687f, -2e+01f);
    } else if (a1 == 0x1d8) {
        M(s32, v10, 0x54)++;
    }
    switch (a1) {
    case 12:
        SePlayHeld(0xb0a, 0);
        SePlayHeld(0xb0b, 0);
        break;
    case 65:
        SePlayHeld(0xb0c, 0);
        break;
    case 85:
        SePlayHeld(0xb0d, 0);
        break;
    case 115:
        SePlayHeld(0xb0c, 0);
        break;
    case 135:
        SePlayHeld(0xb0d, 0);
        break;
    case 146:
        M(s32, v14, 0x10) = SePlayHeld(0xb0e, 0);
        break;
    case 160:
        SePlayHeld(0xb0c, 0);
        break;
    case 189:
        M(s32, v14, 0x14) = SePlayHeld(0xb0f, 0);
        break;
    case 0x109:
        sdStop(M(s32, v14, 0x14));
        break;
    case 0x120:
        SePlayHeld(0xb0d, 0);
        break;
    case 0x12d:
        M(s32, v14, 0x18) = SePlayHeld(0xb0f, 0);
        break;
    case 0x12e:
        M(s32, v14, 0x1c) = SePlayEx(0xb0f, 128, 0, 0);
        break;
    case 0x14b:
        M(s32, v14, 0x20) = SePlayHeld(0xb0f, 0);
        break;
    case 0x17d:
        M(s32, v14, 0x24) = SePlayHeld(0xb0a, 0);
        break;
    case 0x184:
        SePlayHeld(0xb10, 0);
        sdStop(M(s32, v14, 0x10));
        sdStop(M(s32, v14, 0x18));
        sdStop(M(s32, v14, 0x1c));
        sdStop(M(s32, v14, 0x20));
        sdStop(M(s32, v14, 0x24));
        break;
    case 0x1c6:
        SePlayHeld(0xb11, 0);
        break;
    }
}
