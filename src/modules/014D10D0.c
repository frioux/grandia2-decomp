#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)


void FxMod14DMovieFrame(s32 a0, s32 a1, s32 a2, s32 a3) {
    s32 v10;
    s32 v14;
    v10 = a0;
    v14 = M(s32, v10, 0x14);
    switch (M(s32, v14, 0x14)) {
    case 0:
        break;
    case 1:
        if (a1 >= 60) {
            M(s32, v14, 0x14)++;
            M(s32, v10, 0x8)++;
        }
        break;
    case 2:
        if (a1 >= 105) {
            M(s32, v14, 0x1c) = 0;
            M(s32, v14, 0x14)++;
        }
        break;
    case 3:
        if (a1 >= 115) {
            M(s32, v14, 0x14)++;
            SePlayHeld(0x5b5, 0);
            SePlayHeld(0x5b6, 0);
        }
        break;
    }
}
