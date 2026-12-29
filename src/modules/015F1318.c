#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)


void FxMod15FMovieFrame(s32 a0, s32 a1, s32 a2, s32 a3) {
    s32 v10;
    s32 v14;
    v10 = a0;
    v14 = M(s32, v10, 0x14);
    M(s32, v14, 0x20) = a1;
    switch (M(s32, v14, 0x1c)) {
    case 0:
        break;
    case 1:
        if (a1 >= 15) {
            M(s32, v14, 0x1c)++;
            M(s32, v14, 0x24) = (a1 * 4);
            BtlCamShakeStart(160, 0.5f, 0.0f, 0.5f, 0.0f, 1);
            BtlCamShakeSetMoviePos(-1.3333435f, -1.0f);
        }
        break;
    case 2:
        if (a1 >= 78) {
            M(s32, v14, 0x1c)++;
            M(s32, v10, 0xc) = 0;
            M(s32, v10, 0x8)++;
        }
        break;
    case 3:
        if (a1 >= 121) {
            M(s32, v14, 0x1c)++;
            BtlCamShakeStart(172, 0.0f, 5.0f, 0.0f, 0.0f, 1);
            BtlCamShakeSetMoviePos(-6.666687f, -5.0f);
        }
        break;
    case 4:
        if (a1 >= 140) {
            M(s32, v14, 0x1c)++;
            BtlCamShakeStart(68, 5.0f, 0.5f, 0.0f, 0.5f, 1);
            BtlCamShakeSetMoviePos(-6.666687f, -5.0f);
        }
        break;
    case 5:
        if (a1 >= 164) {
            M(s32, v14, 0x1c)++;
            M(s32, v10, 0xc) = 0;
            M(s32, v10, 0x8)++;
        }
        break;
    case 6:
        if (a1 >= 179) {
            M(s32, v14, 0x1c)++;
            (*(s32 (**)(s32, s32, s32, s32))BtlFadeStartSlot)(1, 0x6080ffff, 0x80ffff, 64);
        }
        break;
    case 7:
        if (a1 >= 195) {
            M(s32, v14, 0x1c)++;
            M(s32, v10, 0xc) = 0;
            M(s32, v10, 0x8)++;
        }
        break;
    }
    switch (a1) {
    case 50:
        SePlayHeld(0x62d, 0);
        break;
    case 52:
        SePlayHeld(0x630, 0);
        break;
    case 75:
        SePlayHeld(0x631, 0);
        break;
    case 82:
        SePlayHeld(0x633, 0);
        break;
    case 90:
        SePlayHeld(0x635, 0);
        break;
    case 97:
        SePlayHeld(0x634, 0);
        break;
    case 105:
        SePlayHeld(0x632, 0);
        break;
    case 115:
        SePlayHeld(0x62e, 0);
        break;
    case 165:
        SePlayHeld(0x62f, 0);
        break;
    case 187:
        SePlayHeld(0x635, 0);
        break;
    }
}
