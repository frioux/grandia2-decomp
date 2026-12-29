#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern u8 gFxMod14AEffect[];

void FxMod14AMovieFrame(s32 a0, s32 a1, s32 a2, s32 a3) {
    s32 v10;
    s32 v14;
    v10 = *(s32 *)gFxMod14AEffect;
    v14 = M(s32, v10, 0x14);
    if (a1 == 81) {
        M(s32, v14, 0x44)++;
    } else if (a1 == 156) {
        M(s32, v14, 0x44)++;
    }
    switch (a1) {
    case 16:
        SePlayEx(0x59c, 8, 64, 0);
        break;
    case 20:
        SePlayHeld(0x59e, 0);
        break;
    case 62:
        SePlayEx(0x59d, 8, 192, 0);
        break;
    case 65:
        SePlayHeld(0x59f, 0);
        break;
    case 90:
        SePlayHeld(0x5a2, 0);
        break;
    case 124:
        SePlayHeld(0x5a0, 0);
        break;
    case 152:
        SePlayHeld(0x5a1, 0);
        break;
    case 0x100:
        SePlayHeld(0x5a3, 0);
        break;
    }
}
