#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)


void FxMod163MovieFrame(s32 a0, s32 a1, s32 a2, s32 a3) {
    s32 v10;
    s32 v14;
    v10 = a0;
    v14 = M(s32, v10, 0x14);
    M(s32, v14, 0x18) = a1;
    switch (a1) {
    case 7:
        SePlayHeld(0x64e, 0);
        break;
    case 52:
        SePlayHeld(0x64f, 0);
        break;
    case 97:
        SePlayHeld(0x650, 0);
        break;
    case 142:
        SePlayHeld(0x651, 0);
        break;
    case 180:
        if (M(s32, v14, 0x34) != -1) {
            sdStop(M(s32, v14, 0x34));
        }
        if (M(s32, v14, 0x38) != -1) {
            sdStop(M(s32, v14, 0x38));
        }
        if (M(s32, v14, 0x3c) != -1) {
            sdStop(M(s32, v14, 0x3c));
        }
        if (M(s32, v14, 0x40) != -1) {
            sdStop(M(s32, v14, 0x40));
        }
        break;
    }
}
