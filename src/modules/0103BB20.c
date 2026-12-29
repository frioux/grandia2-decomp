#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern u8 D_01046040[];

void BtlMod103Move75MovieFrame(s32 a0, s32 a1, s32 a2, s32 a3) {
    s32 v10;
    s32 v14;
    v10 = *(s32 *)D_01046040;
    v14 = M(s32, v10, 0x118);
    if (a1 == 32) {
        M(s32, v10, 0x54)++;
    } else if (a1 == 121) {
        M(s32, v10, 0x54)++;
    } else if (a1 == 183) {
        M(s32, v10, 0x54)++;
    } else if (a1 == 250) {
        BtlCamShakeStart(160, 0.0f, 5.0f, 0.0f, 5.0f, 1);
        BtlCamShakeSetMoviePos(-13.333313f, -1e+01f);
    }
    switch (a1) {
    case 2:
        SePlayHeld(0x233, 0);
        break;
    case 38:
        SePlayHeld(0x934, 0);
        break;
    case 76:
        SePlayHeld(0x935, 0);
        break;
    case 113:
        SePlayHeld(0x936, 0);
        break;
    case 151:
        SePlayHeld(0x937, 0);
        break;
    case 188:
        SePlayHeld(0x938, 0);
        break;
    case 226:
        SePlayHeld(0x939, 0);
        break;
    case 0x107:
        SePlayHeld(0x93a, 0);
        break;
    }
}
