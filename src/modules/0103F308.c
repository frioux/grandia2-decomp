#include "common.h"
#include "btl_slots.h"

extern u8 btlMoviePlayerPtr[];
extern u8 D_01046048[];

void BtlMod103Move77MovieFrame(s32 a0, s32 a1, s32 a2, s32 a3) {
    s32 v10;
    v10 = *(s32 *)D_01046048;
    if (a1 == 30) {
        movSetBlendMode(*(s32 *)(*(s32 *)btlMoviePlayerPtr), 1);
    }
    switch (a1) {
    case 2:
        SePlayHeld(0x924, 0);
        break;
    case 21:
        SePlayHeld(0x925, 0);
        break;
    case 41:
        SePlayHeld(0x926, 0);
        break;
    case 61:
        SePlayHeld(0x927, 0);
        break;
    case 81:
        SePlayHeld(0x928, 0);
        break;
    case 101:
        SePlayHeld(0x929, 0);
        break;
    case 121:
        SePlayHeld(0x92a, 0);
        break;
    case 141:
        SePlayHeld(0x92b, 0);
        break;
    }
}
